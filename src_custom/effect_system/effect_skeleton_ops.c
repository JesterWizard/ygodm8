#include "global.h"
#include "effect.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "embodiment_of_apophis.h"
#include "effect_mark_target.h"
#include "effect_zone_lock.h"
#include "effect_no_effect_damage.h"
#include "duel_status.h"
#include "dynamic_equip.h"
#include "effect_atk_scale.h"
#include "effect_stat_delta.h"
#include "effect_events.h"
#include "effect_timed_watch.h"
#include "effect_name_lock.h"
#include "effect_skip_draw.h"
#include "effect_unique.h"
#include "effect_battle_phase.h"
#include "effect_countdown.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "effect_normal_summon.h"
#include "effect_cell_gb.h"
#include "effect_copy_spell.h"
#include "custom_field_spell.h"
#include "summon_tribute.h"

void SetDuelFieldGfx(u8 field);
#include "effect_atk_def_swap.h"
#include "effect_synchro_record.h"
#include "effect_hand_level_delta.h"
#include "field_barrier.h"
#include "expanded_card_hand.h"
#include "aroma_jar.h"
#include "instant_neo_space.h"
#include "xyz_duel.h"
#include "archlord_kristya.h"
#include "ai_sim.h"
#include "el_shaddoll_anoyatyllis.h"
#include "expanded_graveyard.h"
#include "god_card.h"
#include "spell_effects.h"
#include "ameba.h"
#include "removed_from_play.h"
#include "duel_prompt.h"

/* code_803F02C_hooks.c: the Double Summon extra Normal Summon for this turn (SK_EXTRA_NORMAL_SUMMON). */
void EnableDoubleSummonForTurn(void);
#include "card_passives.h"
#include "synchro_duel.h"

void UpdateDuelGfxExceptField(void);

/* Skeleton step ops (EFFECT_SCRIPT_SK_*). Every target is found relative to the controller of
 * the owning card: run->controller is turn-relative, so rows are read through the
 * ACTIVE_* / INACTIVE_* TurnRow values and hands through gTurnHands. Fixed rows are never used
 * here; the only fixed duelist is the one GraveyardExpand_* asks for (FixedOf).
 *
 * Targeting for a count below EFFECT_COUNT_ALL: monsters by final ATK (highest first, lowest
 * column on ties), then spell/trap by lowest column; FIELD lists monsters, then spell/trap.
 * Gods are skipped by destroy / return / banish. A count applies to each duelist of `who`.
 *
 * "pick" (EFFECT_STEP_PICK in a1): when the effect's controller is the human, on either turn, one
 * zone is chosen with the duel cursor from every candidate of `who` (see effect_skeleton_pick.c).
 * The AI and AI simulation (gHideEffectText) keep the automatic choice above.
 */

#define SK_MAX_PICKS (MAX_ZONES_IN_ROW * 2)
#define SK_LIMIT_ALL 0xFFFF

#define SK_FLAG_FACE_UP 0x01
#define SK_FLAG_SKIP_GODS 0x02
/* Special Summon candidates: monsters that Duel_CardCannotBeSpecialSummoned allows. */
#define SK_FLAG_SUMMONABLE 0x04
/* Equip targets (SK_EQUIP): the monster must also pass Duel_SpellMayTargetMonsterZone (the legacy Equip Spells' check). */
#define SK_FLAG_SPELL_TARGETABLE 0x08
/* SK_EQUIP picks: face-up, not a god, spell-targetable (the same monsters the legacy Equip Spells pick). */
#define SK_EQUIP_FLAGS (SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS | SK_FLAG_SPELL_TARGETABLE)
/* Control change (SK_TAKE_CONTROL, SK_SWAP_CONTROL): a monster that IsImmuneToControlSwitch does not block (Lyrilusc). */
#define SK_FLAG_CONTROL_SWITCHABLE 0x10
/* SK_TAKE_CONTROL targets: face-up, not a god, switchable. SK_SWAP_CONTROL targets: not a god, switchable (the printed
 * Invader of the Throne and Creature Swap do not ask for face-up). */
#define SK_TAKE_FLAGS (SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS | SK_FLAG_CONTROL_SWITCHABLE)
#define SK_SWAP_FLAGS (SK_FLAG_SKIP_GODS | SK_FLAG_CONTROL_SWITCHABLE)

enum SkZoneAct {
  SK_ACT_DESTROY = 0,
  SK_ACT_RETURN_TO_HAND,
  SK_ACT_BANISH,
  SK_ACT_BIND, /* SK_BIND: records a target binding from run->source (effect_bind.c) */
  SK_ACT_TRIBUTE, /* SK_TRIBUTE: sends the monster to its controller's graveyard (SendZoneToGraveyard) */
  SK_ACT_EQUIP, /* SK_EQUIP: the monster is equipped by run->source (effect_skeleton_equip.c) */
  SK_ACT_RETURN_TO_DECK, /* PG26 SK_RETURN_TO_DECK zone MONSTERS: the monster goes to the top of its owner's Deck */
  SK_ACT_MARK, /* PG32 SK_MARK_TARGET: the chosen Spell is marked by run->source (effect_mark_target.c) */
  SK_ACT_SWAP_ATK_DEF, /* PG29 SK_SWAP_ATK_DEF: the monster's ATK and DEF are switched (effect_atk_def_swap.c) */
  SK_ACT_RETURN_TO_EXTRA_DECK /* PG40 SK_RETURN_TO_EXTRA_DECK: the monster goes to its owner's Extra Deck (effect_skeleton_fusion_return.c) */
};

struct SkPick {
  struct DuelCard *zone;
  u16 atk;
};

typedef enum DuelActionResult (*SkDuelistFn)(u8 duelist, const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run);

static u16 CountZonesFor(u8 turnDuelist, u8 zoneKind, u16 filter, const struct EffectRunCtx *run, u8 flags);
static u16 CountDistinctNamesInGraveyard(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run); /* INF17, after CountZonesFor */
static enum DuelActionResult ForEachWho(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                        SkDuelistFn fn);
static struct DuelCard *AttackerZone(const struct EffectRunCtx *run);
static enum DuelActionResult SpecialSummonPickHand(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
static enum DuelActionResult SpecialSummonPickGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
static enum DuelActionResult SpecialSummonPickDeck(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
static u8 LevelRelSummonGateHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
static enum DuelActionResult ExcavateUntilOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
static u8 ExcavateStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 monsterZoneFreed);

/* ---- duelist helpers ---------------------------------------------------------------- */

static u8 FixedOf(u8 turnDuelist)
{
  if (gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;
  return DUEL_OPPONENT;
}

static u8 OtherDuelist(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? INACTIVE_DUELIST : ACTIVE_DUELIST;
}

static u8 IsValidTurnDuelist(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST || turnDuelist == INACTIVE_DUELIST;
}

static u8 MonsterRowOf(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? ACTIVE_DUELIST_MONSTER_ROW : INACTIVE_DUELIST_MONSTER_ROW;
}

static u8 BackrowOf(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? ACTIVE_DUELIST_BACKROW : INACTIVE_DUELIST_BACKROW;
}

static u8 WhoCount(u8 who)
{
  return who == EFFECT_WHO_BOTH ? 2 : 1;
}

/* PG21: the turn-ending duelist and its opponent (EFFECT_WHO_TURN_PLAYER / OPP_OF_TURN_PLAYER, ON_END_PHASE "turn": "BOTH" rows
 * only, see the generator). At the turn boundary the new turn player is ACTIVE_DUELIST, so the duelist whose turn just ended is
 * INACTIVE_DUELIST. Both are single duelists. */
static u8 IsTurnPlayerWho(u8 who)
{
  return who == EFFECT_WHO_TURN_PLAYER || who == EFFECT_WHO_OPP_OF_TURN_PLAYER;
}

/* A who value a step may hold: the three duelist values, or the two turn-player values. */
static u8 WhoInRange(u8 who)
{
  return who <= EFFECT_WHO_BOTH || IsTurnPlayerWho(who);
}

/* who SELF = controller, OPP = other duelist, BOTH = controller (index 0), then other. */
static u8 WhoDuelistAt(u8 who, u8 index, u8 controller)
{
  if (who == EFFECT_WHO_SELF)
    return controller;
  if (who == EFFECT_WHO_OPP)
    return OtherDuelist(controller);
  if (who == EFFECT_WHO_TURN_PLAYER)
    return INACTIVE_DUELIST;
  if (who == EFFECT_WHO_OPP_OF_TURN_PLAYER)
    return ACTIVE_DUELIST;
  return index == 0 ? controller : OtherDuelist(controller);
}

/* Maps a2 to a limit. EFFECT_COUNT_ALL is unlimited; 0 is invalid. */
static u8 CountLimit(u8 count, u16 *limit)
{
  if (count == EFFECT_COUNT_ALL) {
    *limit = SK_LIMIT_ALL;
    return TRUE;
  }
  if (count == 0)
    return FALSE;
  *limit = count;
  return TRUE;
}

/* ---- LAST CARD (EffectRunCtx.last) -------------------------------------------------- */

extern const CardData gCardData_NEW[];

void EffectLastCard_Clear(struct EffectLastCard *last)
{
  if (last == NULL)
    return;
  last->zone = NULL;
  last->cardId = CARD_NONE;
  last->owner = 0xFF;
  last->isMonster = FALSE;
  last->atk = 0;
  last->def = 0;
  last->level = 0;
  last->stepRecorded = FALSE;
  last->finalAtk = 0;
  last->finalDef = 0;
  last->materialCount = 0;
  last->materialOwner = 0xFF;
}

/* Base stats come from card data (gCardData_NEW), not the zone, so they are the same before and after the card moves. */
void EffectLastCard_Set(struct EffectLastCard *last, u16 cardId, u8 fixedOwner)
{
  const CardData *card;

  EffectLastCard_Clear(last);
  if (last == NULL || cardId == CARD_NONE || cardId >= NUM_TOTAL_CARDS)
    return;

  card = &gCardData_NEW[cardId];
  last->cardId = cardId;
  last->owner = fixedOwner;
  last->isMonster = GetTypeGroup(cardId) == TYPE_GROUP_MONSTER;
  last->atk = card->atk;
  last->def = card->def;
  last->level = card->level;
}

/* PRIOR COUNT (EffectRunCtx.prior): clears both counters. */
void EffectPriorCount_Clear(struct EffectPriorCount *prior)
{
  if (prior == NULL)
    return;
  prior->count = 0;
  prior->stepMoved = 0;
  prior->countFor[ACTIVE_DUELIST] = 0;
  prior->countFor[INACTIVE_DUELIST] = 0;
  prior->stepMovedFor[ACTIVE_DUELIST] = 0;
  prior->stepMovedFor[INACTIVE_DUELIST] = 0;
}

/* One card moved by the current step (a card-acting op) from turnDuelist's side. Counted only when the run keeps PRIOR COUNT
 * storage. The per-duelist count (PG20) is what "count": "PRIOR" with who BOTH draws. */
static void NotePriorMoved(const struct EffectRunCtx *run, u8 turnDuelist)
{
  if (run == NULL || run->prior == NULL)
    return;
  run->prior->stepMoved++;
  if (turnDuelist <= INACTIVE_DUELIST)
    run->prior->stepMovedFor[turnDuelist]++;
}

/* Card-acting ops: the ones whose moved count becomes PRIOR COUNT after the step (see EffectSkeleton_RunStep). */
static u8 IsCardActingOp(u8 op)
{
  return op == EFFECT_SCRIPT_SK_DESTROY || op == EFFECT_SCRIPT_SK_RETURN_TO_HAND || op == EFFECT_SCRIPT_SK_BANISH
      || op == EFFECT_SCRIPT_SK_DISCARD || op == EFFECT_SCRIPT_SK_TRIBUTE || op == EFFECT_SCRIPT_SK_SEND_SELF_TO_GY
      || op == EFFECT_SCRIPT_SK_RETURN_TO_DECK || op == EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY
      || op == EFFECT_SCRIPT_SK_DISCARD_SELF || op == EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY
      || op == EFFECT_SCRIPT_SK_SEND_ALL_TO_GY || op == EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY;
}

/* A step records its first card it acts on (run->last->stepRecorded keeps the later ones out). A step that acts on
 * nothing, or that fails, records nothing, so the previous LAST CARD stays. */
static void NoteLastCard(const struct EffectRunCtx *run, const struct EffectLastCard *snap)
{
  if (run == NULL || run->last == NULL || run->last->stepRecorded || snap->cardId == CARD_NONE)
    return;
  *run->last = *snap;
  run->last->stepRecorded = TRUE;
}

/* ---- matching ----------------------------------------------------------------------- */

/* A Spell effect (the running card is a Spell Card, any row kind) does not affect a monster that is unaffected by Spells:
 * the Spell's fixed owner is the run's controller. Every skeleton op that picks, counts or stages a monster reads it
 * through SlotMatches, so the check is in one place. Zones that are not monsters on the field are never skipped. */
u8 EffectSkeleton_SpellSkipsZone(const struct DuelCard *zone, const struct EffectRunCtx *run)
{
  if (zone == NULL || zone->id == CARD_NONE || run == NULL || run->cardId == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(run->cardId) != TYPE_GROUP_SPELL)
    return FALSE;
  return Duel_ZoneIsImmuneToSpellFrom((struct DuelCard *)zone, FixedOf(run->controller));
}

/* PG9: a Spell's activation cost ("cost": true) is not paid when the run's controller has NO_SPELL_LP_COST (Spell Economics,
 * its own face-up card; effect_global_rules.c). The run's card must be a Spell; a Trap or a monster cost is always paid. */
static u8 SpellLpCostWaived(const struct EffectRunCtx *run)
{
  if (run == NULL || run->cardId == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(run->cardId) != TYPE_GROUP_SPELL)
    return FALSE;
  return Effect_GlobalRuleOfDuelist(EFFECT_RULE_NO_SPELL_LP_COST, FixedOf(run->controller));
}

/* PG25: the until of SK_TAKE_CONTROL (s0 low byte; EFFECT_TAKE_DIRECT_ATTACK is the bit above it). */
static u8 TakeUntil(const struct EffectScriptStep *step)
{
  return (u8)(step->s0 & 0xFF);
}

/* One card slot (zone may be NULL for deck / graveyard entries) against a filter. */
static u8 AtkLeLastHolds(u16 cardId, const struct EffectRunCtx *run); /* PG37, defined with the LAST CARD filters */
static u8 AtkLeLastGateHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
static u8 AtkBelowSourceHolds(u16 cardId, const struct EffectRunCtx *run); /* INF17, defined with the LAST CARD filters */
static u8 SlotMatches(u16 cardId, const struct DuelCard *zone, u16 filter,
                      const struct EffectRunCtx *run, u8 flags)
{
  if (cardId == CARD_NONE)
    return FALSE;
  if ((flags & SK_FLAG_FACE_UP) && !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  if (EffectSkeleton_SpellSkipsZone(zone, run))
    return FALSE;
  if ((flags & SK_FLAG_SKIP_GODS) && IsGodCard(cardId))
    return FALSE;
  if ((flags & SK_FLAG_CONTROL_SWITCHABLE)
      && (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER || IsImmuneToControlSwitch(cardId)
          || IsZoneImmuneToControlSwitch((struct DuelCard *)zone)))
    return FALSE;
  if ((flags & SK_FLAG_SPELL_TARGETABLE) && zone != NULL
      && !Duel_SpellMayTargetMonsterZone((struct DuelCard *)zone))
    return FALSE;
  /* INF23 (Elemental HERO Wildheart): a Trap run does not pick or count a monster unaffected by Trap effects. */
  if (Duel_TrapEffectBlockedOnZone(zone))
    return FALSE;
  if (flags & SK_FLAG_SUMMONABLE) {
    if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
      return FALSE;
    if (Duel_CardCannotBeSpecialSummoned(cardId))
      return FALSE;
    /* Archlord Kristya's Special Summon lock (non-Fairy monsters): a candidate it blocks is no target, so the
     * gate and the pick both skip it (the runtime summon refuses it too, duel_helpers.c). */
    if (ArchlordKristya_BlocksSpecialSummon(cardId))
      return FALSE;
  }
  return EffectFilter_MatchCard(filter, cardId, zone, run);
}

/* ---- field zone targeting ----------------------------------------------------------- */

static void SortMonsterPicks(struct SkPick *picks, u8 n)
{
  u8 i;
  u8 j;

  /* Insertion sort: ATK descending; equal ATK keeps column order (lowest column first). */
  for (i = 1; i < n; i++) {
    struct SkPick key = picks[i];

    j = i;
    while (j > 0 && picks[j - 1].atk < key.atk) {
      picks[j] = picks[j - 1];
      j--;
    }
    picks[j] = key;
  }
}

/* Non-empty zones of one duelist for zoneKind (MONSTERS / SPELL_TRAP / FIELD), in target order. */
static u8 BuildPicks(u8 turnDuelist, u8 zoneKind, struct SkPick *picks)
{
  u8 n = 0;
  u8 col;
  struct DuelCard *zone;

  if (zoneKind == EFFECT_ZONE_MONSTERS || zoneKind == EFFECT_ZONE_FIELD) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      zone = gTurnZones[MonsterRowOf(turnDuelist)][col];
      if (zone->id == CARD_NONE)
        continue;
      picks[n].zone = zone;
      picks[n].atk = Duel_GetZoneFinalAtk(zone);
      n++;
    }
    SortMonsterPicks(picks, n);
  }

  if (zoneKind == EFFECT_ZONE_SPELL_TRAP || zoneKind == EFFECT_ZONE_FIELD) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      zone = gTurnZones[BackrowOf(turnDuelist)][col];
      if (zone->id == CARD_NONE)
        continue;
      picks[n].zone = zone;
      picks[n].atk = 0;
      n++;
    }
  }

  return n;
}

/* ---- send to the graveyard (costs) ------------------------------------------------------- */

/* Sends a field or hand zone to turnDuelist's graveyard with the engine's send helper, which does not emit
 * ON_DESTROY (Duel_DestroyZone does, and this is not a destroy). A monster leaving the field emits ON_FIELD_CHANGE, as
 * Duel_DestroyZone does (a hand card does not change the field). The helper can refuse a send (ShouldBlockEffectOnZone):
 * the zone then still holds its card, and the step is BLOCKED, which stops the script. Used by SK_TRIBUTE,
 * SK_SEND_SELF_TO_GY and the SK_DISCARD pick. */
static enum DuelActionResult SendZoneToGraveyardCaused(struct DuelCard *zone, u8 turnDuelist, u8 updateGfx, u8 causeFlags)
{
  u16 cardId;
  u8 leavesField;

  if (zone == NULL || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  cardId = zone->id;
  leavesField = GetTypeGroup(cardId) == TYPE_GROUP_MONSTER && !ExpandedHand_IsHandZone(zone);
  EffectEvent_SetSentToGyCause(causeFlags);
  ClearZoneAndSendMonToGraveyard(zone, turnDuelist);
  EffectEvent_SetSentToGyCause(0);
  if (zone->id == cardId)
    return DUEL_ACTION_BLOCKED;

  if (leavesField)
    EffectEvent_EmitSimple(EFFECT_EVENT_ON_FIELD_CHANGE, CARD_NONE, NULL);
  /* No gfx in the AI simulation: the tile refresh uses gSharedMem, which holds the sim's saved gDuel. updateGfx FALSE: the
   * caller shows its own screen (the revealed opponent hand, PG8 Confiscation), as the legacy destroy with its gfx flag
   * FALSE did; a board redraw here would cover that screen. */
  if (updateGfx && !gAiSimInBatch)
    UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

static enum DuelActionResult SendZoneToGraveyard(struct DuelCard *zone, u8 turnDuelist, u8 updateGfx)
{
  return SendZoneToGraveyardCaused(zone, turnDuelist, updateGfx, EFFECT_EVENT_SENT_BY_EFFECT);
}

/* DT3: the cause of a send an effect makes from a duelist's zone. BY_OPPONENT is set when the run's controller is not the
 * duelist whose zone is sent (Despair from the Dark). Its own sends keep the cause they always had. */
static u8 OpponentSendCause(u8 zoneDuelist, const struct EffectRunCtx *run)
{
  return FixedOf(run->controller) != FixedOf(zoneDuelist) ? EFFECT_EVENT_SENT_BY_OPPONENT : 0;
}

static enum DuelActionResult ReturnFieldZoneToDeck(struct DuelCard *zone, u8 turnDuelist);

static enum DuelActionResult ActOnFieldZone(u8 act, u8 turnDuelist, struct DuelCard *zone)
{
  switch (act) {
  case SK_ACT_DESTROY:
    return Duel_DestroyZone(zone, turnDuelist, TRUE);
  case SK_ACT_RETURN_TO_HAND:
    return Duel_ReturnMonsterZoneToOwnerHand(zone, TRUE);
  case SK_ACT_TRIBUTE:
    return SendZoneToGraveyard(zone, turnDuelist, TRUE);
  case SK_ACT_RETURN_TO_DECK:
    return ReturnFieldZoneToDeck(zone, turnDuelist);
  case SK_ACT_RETURN_TO_EXTRA_DECK:
    return EffectSkeleton_ReturnMonsterToExtraDeck(zone);
  default:
    return Duel_BanishZone(zone, TRUE);
  }
}

/* ActOnFieldZone that notes the card as LAST CARD when it succeeds. A tribute is a cost, not a destroy, return or banish,
 * so it does not note. */
static enum DuelActionResult ActOnFieldZoneNoting(u8 act, u8 turnDuelist, struct DuelCard *zone,
                                                  const struct EffectRunCtx *run)
{
  struct EffectLastCard snap;
  enum DuelActionResult result;

  if (act == SK_ACT_TRIBUTE) {
    result = ActOnFieldZone(act, turnDuelist, zone);
    if (result == DUEL_ACTION_OK)
      NotePriorMoved(run, turnDuelist);
    return result;
  }

  /* INF23 (Elemental HERO Wildheart): a Trap cannot destroy, return or banish (or send) the monster unaffected by Trap effects. */
  if (Duel_TrapEffectBlockedOnZone(zone))
    return DUEL_ACTION_NO_TARGET;

  EffectLastCard_Set(&snap, zone->id, FixedOf(turnDuelist));
  EffectSynchroRecord_NoteInLastCard(zone, &snap); /* DT8b: before the zone clears */
  result = ActOnFieldZone(act, turnDuelist, zone);
  if (result == DUEL_ACTION_OK) {
    NoteLastCard(run, &snap);
    NotePriorMoved(run, turnDuelist);
  }
  return result;
}

static enum DuelActionResult FinishPicks(u16 done, enum DuelActionResult lastErr)
{
  if (done > 0)
    return DUEL_ACTION_OK;
  if (lastErr == DUEL_ACTION_NO_ZONE)
    return DUEL_ACTION_NO_ZONE;
  return DUEL_ACTION_NO_TARGET;
}

/* Destroy / return / banish up to `count` matching field zones of one duelist. */
static enum DuelActionResult PickFieldAndAct(u8 turnDuelist, u8 zoneKind, u8 act,
                                             const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  struct DuelCard *zone;
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u16 limit;
  u16 done = 0;
  u8 n;
  u8 i;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  n = BuildPicks(turnDuelist, zoneKind, picks);
  for (i = 0; i < n && done < limit; i++) {
    zone = picks[i].zone;
    if (!SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
      continue;

    result = ActOnFieldZoneNoting(act, turnDuelist, zone, run);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result == DUEL_ACTION_OK)
      done++;
    else
      lastErr = result;

    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
  }

  return FinishPicks(done, lastErr);
}

/* "highest_atk" (SK_DESTROY, zone MONSTERS; the generator allows no pick with it): the monsters of who that match the rest of
 * the filter are the candidates, and only those with the highest final ATK among all of them are destroyed, ties included.
 * The highest ATK is read before any destroy, so destroying one duelist's monsters does not change the other's set. count
 * applies to each duelist, as for SK_DESTROY. */
static u8 FilterHighestAtk(u16 filterIndex)
{
  const struct EffectFilter *filter = EffectFilter_Get(filterIndex);

  return filter != NULL && (filter->flags & EFFECT_FILTER_HIGHEST_ATK) != 0;
}

static enum DuelActionResult DestroyHighestAtk(const struct EffectScriptStep *step,
                                               const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  struct DuelCard *zone;
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u16 highest = 0;
  u16 limit;
  u16 done;
  u16 total = 0;
  u8 found = FALSE;
  u8 duelist;
  u8 n;
  u8 i;
  u8 j;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  for (i = 0; i < WhoCount(step->a0); i++) {
    n = BuildPicks(WhoDuelistAt(step->a0, i, run->controller), EFFECT_ZONE_MONSTERS, picks);
    for (j = 0; j < n; j++) {
      zone = picks[j].zone;
      if (!SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
        continue;
      if (!found || picks[j].atk > highest) {
        highest = picks[j].atk;
        found = TRUE;
      }
    }
  }
  if (!found)
    return DUEL_ACTION_NO_TARGET;

  for (i = 0; i < WhoCount(step->a0); i++) {
    duelist = WhoDuelistAt(step->a0, i, run->controller);
    n = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
    done = 0;
    for (j = 0; j < n && done < limit; j++) {
      zone = picks[j].zone;
      if (picks[j].atk != highest || !SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
        continue;

      result = ActOnFieldZoneNoting(SK_ACT_DESTROY, duelist, zone, run);
      if (result == DUEL_ACTION_DUEL_OVER)
        return result;
      if (result == DUEL_ACTION_OK) {
        done++;
        total++;
      } else {
        lastErr = result;
      }
      if (IsDuelOver() == TRUE)
        return DUEL_ACTION_DUEL_OVER;
    }
  }

  return FinishPicks(total, lastErr);
}

/* ---- graveyard (turn duelist) ------------------------------------------------------- */

/* Top-most graveyard entry (highest index) that matches, or -1. */
static s16 FindGraveyardIndex(u8 fixedDuelist, u16 filter, const struct EffectRunCtx *run, u8 flags)
{
  u8 count = GraveyardExpand_GetCount(fixedDuelist);
  u8 i;

  for (i = count; i > 0; i--) {
    if (SlotMatches(GraveyardExpand_GetCardAt(fixedDuelist, i - 1), NULL, filter, run, flags))
      return (s16)(i - 1);
  }
  return -1;
}

static enum DuelActionResult BanishGraveyardFor(u8 turnDuelist, const struct EffectScriptStep *step,
                                                const struct EffectRunCtx *run)
{
  u8 fixedDuelist = FixedOf(turnDuelist);
  u16 limit;
  u16 done = 0;
  u8 count;
  u8 i;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;
  if (Necrovalley_BlocksGraveyardMove())
    return DUEL_ACTION_BLOCKED;

  count = GraveyardExpand_GetCount(fixedDuelist);
  /* Scan from the top: banishing index i leaves the entries below it in place. */
  for (i = count; i > 0 && done < limit; i--) {
    u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, i - 1);

    if (!SlotMatches(cardId, NULL, step->filter, run, SK_FLAG_SKIP_GODS))
      continue;
    if (Duel_BanishGraveyardAtTurn(turnDuelist, i - 1) != CARD_NONE) {
      done++;
      NotePriorMoved(run, turnDuelist);
    }
  }

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

/* ---- deck / hand (turn duelist) ----------------------------------------------------- */

/* First deck entry from the top (cardsDrawn) that matches, as an index into cards[], or -1. */
static s16 FindDeckIndex(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run, u8 flags)
{
  u8 fixedDuelist = FixedOf(turnDuelist);
  u8 size = NumCardsInDeck(fixedDuelist);
  u8 i;

  for (i = gDuelDecks[fixedDuelist].cardsDrawn; i < size; i++) {
    if (SlotMatches(gDuelDecks[fixedDuelist].cards[i], NULL, filter, run, flags))
      return (s16)i;
  }
  return -1;
}

/* First hand slot (column) that matches, or -1. */
static s8 FindHandZone(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run, u8 flags)
{
  u8 col;
  struct DuelCard *zone;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone != NULL && SlotMatches(zone->id, zone, filter, run, flags))
      return (s8)col;
  }
  return -1;
}

/* B3 (Snake Rain, SK_SEND_FROM_DECK): the undrawn Deck cards of fixedDuelist that match the filter and are not already chosen
 * (deck indices into cards[]). Returns the count written to out (at most maxOut). */
static u8 SendFromDeckMatches(u8 fixedDuelist, const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                              const u8 *taken, u8 takenCount, u8 *out, u8 maxOut)
{
  u8 size = NumCardsInDeck(fixedDuelist);
  u8 n = 0;
  u8 i;
  u8 t;

  for (i = gDuelDecks[fixedDuelist].cardsDrawn; i < size && n < maxOut; i++) {
    u8 used = FALSE;

    for (t = 0; t < takenCount; t++) {
      if (taken[t] == i)
        used = TRUE;
    }
    if (!used && SlotMatches(gDuelDecks[fixedDuelist].cards[i], NULL, step->filter, run, 0))
      out[n++] = i;
  }
  return n;
}

static u8 SendFromDeckGateHolds(u8 controller, const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];
  u8 fixedDuelist = FixedOf(controller);
  u16 want = step->a2;

  if (want == 0)
    return FALSE;
  return SendFromDeckMatches(fixedDuelist, step, run, NULL, 0, cands, EXPANDED_GRAVEYARD_CAPACITY) >= want;
}

/* SK_SEND_FROM_DECK (B3, Snake Rain): the controller chooses count matching undrawn Deck cards (the Deck menu for the human, the
 * first matches for the AI; a cancel takes the first matches for the rest, as the legacy card did). All choices are made before
 * anything moves, so a short Deck moves nothing (exact). Each chosen card is taken out of the Deck by its card id, the undrawn part
 * is shuffled, and the card goes to the controller's Graveyard. */
static enum DuelActionResult SendFromDeck(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 askPlayer)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  u16 want = step->a2;
  u16 chosenIds[5];
  u8 taken[EXPANDED_GRAVEYARD_CAPACITY];
  u8 takenCount = 0;
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];
  u8 n;
  u8 i;
  u16 done = 0;

  if (want == 0 || want > 5)
    return DUEL_ACTION_INVALID;
  for (i = 0; i < want; i++) {
    s16 pick;

    n = SendFromDeckMatches(fixedDuelist, step, run, taken, takenCount, cands, EXPANDED_GRAVEYARD_CAPACITY);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    pick = askPlayer ? EffectSkeleton_PlayerPickDeckIndex(fixedDuelist, cands, n) : -1;
    if (pick < 0) {
      askPlayer = FALSE;
      pick = cands[0];
    }
    taken[takenCount++] = (u8)pick;
    chosenIds[i] = gDuelDecks[fixedDuelist].cards[(u8)pick];
  }

  for (i = 0; i < want; i++) {
    u8 size = NumCardsInDeck(fixedDuelist);
    u8 idx;
    u8 found = FALSE;

    for (idx = gDuelDecks[fixedDuelist].cardsDrawn; idx < size; idx++) {
      if (gDuelDecks[fixedDuelist].cards[idx] == chosenIds[i]) {
        found = TRUE;
        break;
      }
    }
    if (!found || Duel_RemoveDeckCardAt(controller, idx, FALSE) != DUEL_ACTION_OK)
      break;
    Duel_ShuffleDeckFromDrawn(controller);
    GraveyardExpand_PushTurn(controller, chosenIds[i]);
    NotePriorMoved(run, controller);
    done++;
  }

  UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return done == want ? DUEL_ACTION_OK : DUEL_ACTION_NO_TARGET;
}

/* INF5 (SK_SET_FROM_DECK): the undrawn Deck cards of fixedDuelist that are a Spell or a Trap and match the filter (the candidates
 * of SetFromDeck). Returns the count written to out (at most maxOut). */
static u8 SetFromDeckMatches(u8 fixedDuelist, const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                             u8 *out, u8 maxOut)
{
  u8 size = NumCardsInDeck(fixedDuelist);
  u8 n = 0;
  u8 i;

  for (i = gDuelDecks[fixedDuelist].cardsDrawn; i < size && n < maxOut; i++) {
    u16 cardId = gDuelDecks[fixedDuelist].cards[i];

    if (GetTypeGroup(cardId) != TYPE_GROUP_SPELL && GetTypeGroup(cardId) != TYPE_GROUP_TRAP)
      continue;
    /* DT6 ("You can only control 1"): a unique card the duelist already controls is not a candidate. */
    if (EffectUnique_BlocksPlacement(fixedDuelist, cardId))
      continue;
    if (SlotMatches(cardId, NULL, step->filter, run, 0))
      out[n++] = i;
  }
  return n;
}

static u8 SetFromDeckBackrowRow(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? ACTIVE_DUELIST_BACKROW : INACTIVE_DUELIST_BACKROW;
}

static u8 SetFromDeckGateHolds(u8 controller, const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];

  if (FirstEmptyZoneInRow(gTurnZones[SetFromDeckBackrowRow(controller)]) < 0)
    return FALSE;
  return SetFromDeckMatches(FixedOf(controller), step, run, cands, EXPANDED_GRAVEYARD_CAPACITY) >= 1;
}

/* SK_SET_FROM_DECK (INF5, Arcana Force XIX / Bond Between Teacher and Student shape): the controller chooses one Spell or Trap of
 * its undrawn Deck that matches the filter and Sets it face-down in its first empty backrow zone. The human gets the Deck menu and
 * a cancel sets nothing (as SK_SET_FROM_HAND); the AI takes the first match. The card leaves the Deck by its index, the undrawn part
 * is shuffled (as SK_SEND_FROM_DECK), and the zone gets the same fields a hand card placed by Set starts with (Duel_AddCardIdToHand). */
static enum DuelActionResult SetFromDeck(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];
  struct DuelCard *zone;
  s8 backCol;
  u8 n;
  s16 pick;
  u16 cardId;

  backCol = FirstEmptyZoneInRow(gTurnZones[SetFromDeckBackrowRow(controller)]);
  if (backCol < 0)
    return DUEL_ACTION_NO_TARGET;
  n = SetFromDeckMatches(fixedDuelist, step, run, cands, EXPANDED_GRAVEYARD_CAPACITY);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  if (fixedDuelist == DUEL_PLAYER && !gHideEffectText) {
    pick = EffectSkeleton_PlayerPickDeckIndex(fixedDuelist, cands, n);
    if (pick < 0)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_NO_TARGET;
  } else {
    pick = cands[0];
  }

  cardId = gDuelDecks[fixedDuelist].cards[(u8)pick];
  if (Duel_RemoveDeckCardAt(controller, (u8)pick, FALSE) != DUEL_ACTION_OK)
    return DUEL_ACTION_NO_TARGET;
  Duel_ShuffleDeckFromDrawn(controller);

  zone = gTurnZones[SetFromDeckBackrowRow(controller)][(u8)backCol];
  zone->id = cardId;
  zone->isFaceUp = FALSE;
  zone->isLocked = FALSE;
  zone->isDefending = FALSE;
  zone->unkTwo = 0;
  zone->unkThree = 0;
  zone->unk4 = 0;
  zone->willChangeSides = FALSE;
  ResetPermStage(zone);
  ResetTempStage(zone);
  NotePriorMoved(run, controller);

  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

static enum DuelActionResult SearchFromDeck(const struct EffectScriptStep *step,
                                            const struct EffectRunCtx *run)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u16 limit;
  u16 done = 0;
  u16 cardId;
  u16 previousLock = CARD_NONE;
  s16 index;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  while (done < limit) {
    index = FindDeckIndex(controller, step->filter, run, 0);
    if (index < 0)
      break;

    cardId = gDuelDecks[fixedDuelist].cards[index];
    /* "lock_name" (a1 EFFECT_STEP_LOCK_NAME): the added card's name is locked for the controller this turn. The lock is set before
     * the card moves (PG18), so the card's own trigger on being added (Watapon, ON_ADDED_FROM_DECK) sees it and does not run. A
     * search that fails puts the earlier lock back. One card id per duelist, so a later lock overwrites an earlier one. */
    if (step->a1 & EFFECT_STEP_LOCK_NAME)
      previousLock = NameLock_LockedCardId(fixedDuelist);
    if (step->a1 & EFFECT_STEP_LOCK_NAME)
      NameLock_Set(fixedDuelist, cardId);
    result = Duel_AddDeckCardToHand(controller, cardId, TRUE);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result != DUEL_ACTION_OK) {
      if (step->a1 & EFFECT_STEP_LOCK_NAME)
        NameLock_Set(fixedDuelist, previousLock);
      lastErr = result;
      break;
    }
    done++;
  }

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return FinishPicks(done, lastErr);
}

/* Empty hand slots of a duelist, over the expanded hand (the slots FindHandZone reads). */
static u8 CountEmptyHandZones(u8 turnDuelist)
{
  u8 col;
  u8 count = 0;
  struct DuelCard *zone;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone != NULL && zone->id == CARD_NONE)
      count++;
  }
  return count;
}

/* The Graveyard index (0 = bottom) that a "pick" / "exact" Graveyard step takes next: the player's choice among the matches that
 * are not already chosen (the menu lists them, newest first), or the first such match for the AI. -1 when nothing matches or the
 * player cancels. The chosen indices are only read here: nothing moves until every pick is made (AddChosenFromGraveyard). */
/* INF14: TRUE when the Graveyard card at gyIndex shares a name with a card already taken (distinct_names, Oil). */
static u8 SharesNameWithTaken(u8 fixedDuelist, u8 gyIndex, const s16 *taken, u8 takenCount)
{
  u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, gyIndex);
  u8 t;

  for (t = 0; t < takenCount; t++) {
    if (Duel_CardsShareName(cardId, GraveyardExpand_GetCardAt(fixedDuelist, taken[t])))
      return TRUE;
  }
  return FALSE;
}

static s16 PickGraveyardIndexEx(u8 fixedDuelist, u16 filter, const struct EffectRunCtx *run, u8 askPlayer,
                                const s16 *taken, u8 takenCount, u8 distinctNames)
{
  u8 count = GraveyardExpand_GetCount(fixedDuelist);
  u8 indices[EXPANDED_GRAVEYARD_CAPACITY];
  u8 n = 0;
  u8 i;
  u8 t;

  for (i = count; i > 0; i--) {
    u8 gyIndex = i - 1;
    u8 used = FALSE;

    for (t = 0; t < takenCount; t++) {
      if (taken[t] == gyIndex)
        used = TRUE;
    }
    if (used)
      continue;
    /* INF14 (distinct_names, Oil): a later pick skips a card whose name an earlier pick already has (the menu lists neither). */
    if (distinctNames && SharesNameWithTaken(fixedDuelist, gyIndex, taken, takenCount))
      continue;
    if (SlotMatches(GraveyardExpand_GetCardAt(fixedDuelist, gyIndex), NULL, filter, run, 0))
      indices[n++] = gyIndex;
  }

  if (n == 0)
    return -1;
  if (!askPlayer)
    return (s16)indices[0];
  return EffectSkeleton_PlayerPickGraveyardIndex(fixedDuelist, indices, n);
}

static s16 PickGraveyardIndex(u8 fixedDuelist, u16 filter, const struct EffectRunCtx *run, u8 askPlayer,
                              const s16 *taken, u8 takenCount)
{
  return PickGraveyardIndexEx(fixedDuelist, filter, run, askPlayer, taken, takenCount, 0);
}

/* SK_ADD_FROM_GY with "pick" and/or "exact" (PG18, Salvage). Every card is chosen first (the player's Graveyard menu, or the
 * AI's first matches), then moved, so an exact step that cannot take them all moves nothing. The moves go from the top index
 * down, so the indices still to move stay valid. A pick that is cancelled ends the choice: an exact step then does nothing. */
#define SK_ADD_FROM_GY_CHOICE_MAX 5

static enum DuelActionResult AddChosenFromGraveyard(const struct EffectScriptStep *step,
                                                    const struct EffectRunCtx *run, u8 askPlayer)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  u8 exact = step->s0 == EFFECT_STEP_EXACT;
  s16 chosen[SK_ADD_FROM_GY_CHOICE_MAX];
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u16 limit;
  u16 want;
  u16 done = 0;
  u8 n = 0;
  u8 i;
  u8 j;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;
  if (limit > SK_ADD_FROM_GY_CHOICE_MAX)
    return DUEL_ACTION_INVALID;
  /* INF14 (Oil, legacy AddGraveyardCardToHand): a non-exact add takes no more cards than there are empty hand slots (the legacy
   * Oil asked for a second card only with two slots free). The picks stop at the room, so no card is chosen that cannot move. */
  if (!exact && limit > CountEmptyHandZones(controller))
    limit = CountEmptyHandZones(controller);
  if (limit == 0)
    return DUEL_ACTION_NO_TARGET;
  /* INF14 (ignore_necrovalley, Gravekeeper's Stele): the add is not stopped by Necrovalley. */
  if (!(step->a1 & EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY) && Necrovalley_BlocksGraveyardMove())
    return DUEL_ACTION_BLOCKED;

  want = exact ? limit : 1;
  if (exact && (CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, step->filter, run, 0) < limit
                || CountEmptyHandZones(controller) < limit))
    return DUEL_ACTION_NO_TARGET;

  while (n < limit) {
    s16 index = PickGraveyardIndexEx(fixedDuelist, step->filter, run, askPlayer, chosen, n,
                                     (step->a1 & EFFECT_ADD_FROM_GY_DISTINCT_NAMES) != 0);

    if (index < 0)
      break;
    chosen[n++] = index;
  }
  if (n == 0 || (exact && n < want))
    return DUEL_ACTION_NO_TARGET;

  /* Sort the chosen indices from the top down (insertion sort; at most SK_ADD_FROM_GY_CHOICE_MAX). */
  for (i = 1; i < n; i++) {
    s16 v = chosen[i];

    for (j = i; j > 0 && chosen[j - 1] < v; j--)
      chosen[j] = chosen[j - 1];
    chosen[j] = v;
  }

  for (i = 0; i < n; i++) {
    u16 cardId = GraveyardExpand_RemoveAtTurn(controller, (u8)chosen[i]);

    if (cardId == CARD_NONE)
      continue;
    result = Duel_AddCardIdToHand(controller, cardId, TRUE);
    if (result != DUEL_ACTION_OK) {
      GraveyardExpand_PushTurn(controller, cardId);
      lastErr = result;
      break;
    }
    done++;
  }

  return FinishPicks(done, lastErr);
}

static enum DuelActionResult AddFromGraveyard(const struct EffectScriptStep *step,
                                              const struct EffectRunCtx *run)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u16 limit;
  u16 done = 0;
  u16 cardId;
  s16 index;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;
  if (Necrovalley_BlocksGraveyardMove())
    return DUEL_ACTION_BLOCKED;

  while (done < limit) {
    index = FindGraveyardIndex(fixedDuelist, step->filter, run, 0);
    if (index < 0)
      break;

    /* Check for a hand slot before removing, so a full hand never pushes the card back. */
    if (Duel_FirstEmptyHandSlot(controller) < 0) {
      lastErr = DUEL_ACTION_NO_ZONE;
      break;
    }

    cardId = GraveyardExpand_RemoveAtTurn(controller, (u8)index);
    if (cardId == CARD_NONE)
      break;

    result = Duel_AddCardIdToHand(controller, cardId, TRUE);
    if (result != DUEL_ACTION_OK) {
      GraveyardExpand_PushTurn(controller, cardId);
      lastErr = result;
      break;
    }
    done++;
  }

  return FinishPicks(done, lastErr);
}

/* SK_SPECIAL_SUMMON s0: the LOW byte is from_who (whose Deck, GY or hand the monster comes from), the HIGH byte is the
 * summon position (enum EffectSummonPosition). a0 = to_who (the field the monster goes to). Both who are SELF or OPP;
 * SELF / SELF in Attack Position is the plain summon. */
static u8 SummonFromWhoOf(const struct EffectScriptStep *step)
{
  return (u8)((u16)step->s0 & 0xFF);
}

static u8 SummonPositionOf(const struct EffectScriptStep *step)
{
  return (u8)(((u16)step->s0 >> EFFECT_SUMMON_POS_SHIFT) & 0xFF);
}

/* The summon mode an SK_SPECIAL_SUMMON position places the monster in. */
static enum DuelSummonMode SummonModeOf(const struct EffectScriptStep *step)
{
  switch (SummonPositionOf(step)) {
  case EFFECT_SUMMON_POS_DEFENSE:
    return DUEL_SUMMON_SPECIAL_FACE_UP_DEF;
  case EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE:
    return DUEL_SUMMON_SPECIAL_SET;
  default:
    return DUEL_SUMMON_SPECIAL_FACE_UP_ATK;
  }
}

/* INF24 (Colossal Fighter): from_who BOTH is one pick of one card from either duelist's Graveyard (from GRAVEYARD, count 1). The
 * PICK bit is not read here: the target gate copies the step with the PICK bit cleared (SkelTargetGate). SpecialSummonFrom refuses
 * a BOTH step without the pick, and the generator only emits BOTH with a pick. */
static u8 SummonBothGyPickOf(const struct EffectScriptStep *step)
{
  return SummonFromWhoOf(step) == EFFECT_WHO_BOTH && (step->a1 & EFFECT_STEP_A1_MASK) == EFFECT_ZONE_GRAVEYARD
      && step->a2 == 1;
}

static u8 SummonWhoOk(const struct EffectScriptStep *step)
{
  u8 fromWho = SummonFromWhoOf(step);

  if (fromWho == EFFECT_WHO_BOTH)
    return SummonBothGyPickOf(step) && step->a0 <= EFFECT_WHO_OPP
        && SummonPositionOf(step) <= EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE;
  return step->a0 <= EFFECT_WHO_OPP && (fromWho == EFFECT_WHO_SELF || fromWho == EFFECT_WHO_OPP)
      && SummonPositionOf(step) <= EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE;
}

/* SK_SPECIAL_SUMMON a1: one zone (EFFECT_ZONE_HAND / DECK / GRAVEYARD) or EFFECT_ZONE_MULTI_FLAG | the mask of the listed
 * zones (effect_skeleton.h). Returns the mask of the zones the step names, or 0 for a1 that names none. */
static u8 SummonZoneMaskOf(u8 a1)
{
  a1 &= EFFECT_STEP_A1_MASK; /* PG25: EFFECT_STEP_PICK (0x80) may be set for a hand pick */
  if (a1 == EFFECT_ZONE_HAND)
    return EFFECT_ZONE_MULTI_HAND;
  if (a1 == EFFECT_ZONE_DECK)
    return EFFECT_ZONE_MULTI_DECK;
  if (a1 == EFFECT_ZONE_GRAVEYARD)
    return EFFECT_ZONE_MULTI_GRAVEYARD;
  if ((a1 & EFFECT_ZONE_MULTI_FLAG) && (a1 & ~(EFFECT_ZONE_MULTI_FLAG | EFFECT_ZONE_MULTI_MASK)) == 0)
    return (u8)(a1 & EFFECT_ZONE_MULTI_MASK);
  return 0;
}

/* The summon zones (mask bits) that their own gate blocks now: El Shaddoll Anoyatyllis blocks the hand and GY, Necrovalley and
 * Gravekeeper's Inscription the GY. */
static u8 SummonBlockedMask(void)
{
  u8 blocked = 0;

  if (ElShaddollAnoyatyllis_BlocksHandOrGySpecialSummon())
    blocked |= EFFECT_ZONE_MULTI_HAND | EFFECT_ZONE_MULTI_GRAVEYARD;
  if (Necrovalley_BlocksGraveyardMove() || GravekeepersInscription_BlocksSpecialSummonFromGraveyard())
    blocked |= EFFECT_ZONE_MULTI_GRAVEYARD;
  return blocked;
}

/* The zone bit tried at step i of one summon pass: HAND, then DECK, then GRAVEYARD (a list takes the first zone with a match).
 * A switch, not a const table: the link discards .rodata. */
static u8 SummonZoneOrderAt(u8 i)
{
  switch (i) {
  case 0:
    return EFFECT_ZONE_MULTI_HAND;
  case 1:
    return EFFECT_ZONE_MULTI_DECK;
  default:
    return EFFECT_ZONE_MULTI_GRAVEYARD;
  }
}

/* One summon pass from the zone bit: finds the first matching card there and summons it. *found is TRUE when the zone had one
 * (a GY match is removed from the GY even when the summon then fails, and is put back). */
static enum DuelActionResult SummonPassFromZone(u8 bit, const struct EffectScriptStep *step,
                                                const struct EffectRunCtx *run, u8 fromTurn, u8 summonTurn,
                                                u8 fixedDuelist, struct DuelSummonOpts opts, u8 *found)
{
  s16 index;
  u16 cardId;
  enum DuelActionResult result;

  *found = FALSE;
  if (bit == EFFECT_ZONE_MULTI_HAND) {
    index = FindHandZone(fromTurn, step->filter, run, SK_FLAG_SUMMONABLE);
    if (index < 0)
      return DUEL_ACTION_NO_TARGET;
    *found = TRUE;
    return Duel_SpecialSummonFromHandZoneFor(fromTurn, summonTurn, (s8)index, opts);
  }
  if (bit == EFFECT_ZONE_MULTI_DECK) {
    index = FindDeckIndex(fromTurn, step->filter, run, SK_FLAG_SUMMONABLE);
    if (index < 0)
      return DUEL_ACTION_NO_TARGET;
    *found = TRUE;
    return Duel_SpecialSummonFromDeckFor(fromTurn, summonTurn, gDuelDecks[fixedDuelist].cards[index], opts);
  }
  index = FindGraveyardIndex(fixedDuelist, step->filter, run, SK_FLAG_SUMMONABLE);
  if (index < 0)
    return DUEL_ACTION_NO_TARGET;
  *found = TRUE;
  cardId = GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index);
  if (cardId == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;
  result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);
  if (result != DUEL_ACTION_OK)
    GraveyardExpand_PushTurn(fromTurn, cardId);
  return result;
}

/* SK_SPECIAL_SUMMON event_card (PG7): the event's card is the ON_BATTLE_DESTROYS loser (run->eventParam, owned by the
 * loser's Graveyard). It is taken only when it is the top Graveyard entry of that duelist, the entry the send just pushed
 * (ON_BATTLE_DESTROYS is emitted after the send, battle_damage_hooks.c). A card that did not reach the Graveyard is not on
 * top, and an older copy lower down is never taken. Returns its index, or -1. */
static s16 EventCardGraveyardIndex(u8 fixedDuelist, u16 filter, const struct EffectRunCtx *run)
{
  u8 count;
  u16 cardId = run->eventParam;

  if (fixedDuelist > DUEL_OPPONENT || cardId == CARD_NONE)
    return -1;
  count = GraveyardExpand_GetCount(fixedDuelist);
  if (count == 0 || GraveyardExpand_GetCardAt(fixedDuelist, count - 1) != cardId)
    return -1;
  if (!SlotMatches(cardId, NULL, filter, run, SK_FLAG_SUMMONABLE))
    return -1;
  return (s16)(count - 1);
}

/* SK_SPECIAL_SUMMON event_card: one summon of the event's card from the top of fromTurn's Graveyard to summonTurn's field.
 * The Graveyard entry leaves only when the summon goes through (a failed summon puts it back). */
static enum DuelActionResult SpecialSummonEventCard(const struct EffectScriptStep *step,
                                                    const struct EffectRunCtx *run, u8 summonTurn, u8 fromTurn)
{
  u8 fixedDuelist = FixedOf(fromTurn);
  s16 index;
  u16 cardId;
  enum DuelActionResult result;
  struct DuelSummonOpts opts;

  if (SummonBlockedMask() & EFFECT_ZONE_MULTI_GRAVEYARD)
    return DUEL_ACTION_BLOCKED;
  index = EventCardGraveyardIndex(fixedDuelist, step->filter, run);
  if (index < 0)
    return DUEL_ACTION_NO_TARGET;
  if (FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]) < 0)
    return DUEL_ACTION_NO_ZONE;

  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  cardId = GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index);
  if (cardId == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;
  result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);
  if (result != DUEL_ACTION_OK)
    GraveyardExpand_PushTurn(fromTurn, cardId);
  return result;
}

/* PG28 (Vampire Baby, SK_SPECIAL_SUMMON "remembered"): the index of the card the run's controller's Vampire Baby remembered
 * (EffectBattlePhase_RememberedKill) in fromTurn's Graveyard: the last entry with that card id, or -1. */
static s16 RememberedKillGraveyardIndex(const struct EffectRunCtx *run, u8 fromTurn)
{
  u8 controllerFixed = FixedOf(WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller));
  u16 cardId = EffectBattlePhase_RememberedKill(controllerFixed);
  u8 fixedDuelist = FixedOf(fromTurn);
  u16 count;
  u16 i;

  if (cardId == CARD_NONE || fixedDuelist > DUEL_OPPONENT)
    return -1;
  count = GraveyardExpand_GetCount(fixedDuelist);
  for (i = count; i > 0; i--) {
    if (GraveyardExpand_GetCardAt(fixedDuelist, i - 1) == cardId)
      return (s16)(i - 1);
  }
  return -1;
}

/* PG28 (Vampire Baby): one summon of the remembered card from fromTurn's Graveyard to summonTurn's field. The memory is forgotten
 * when the summon goes through (a failed summon puts the card back and keeps the memory). */
static enum DuelActionResult SpecialSummonRemembered(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                     u8 summonTurn, u8 fromTurn)
{
  u8 controllerFixed = FixedOf(WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller));
  s16 index;
  u16 cardId;
  enum DuelActionResult result;
  struct DuelSummonOpts opts;

  if (SummonBlockedMask() & EFFECT_ZONE_MULTI_GRAVEYARD)
    return DUEL_ACTION_BLOCKED;
  index = RememberedKillGraveyardIndex(run, fromTurn);
  if (index < 0)
    return DUEL_ACTION_NO_TARGET;
  if (FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]) < 0)
    return DUEL_ACTION_NO_ZONE;

  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  cardId = GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index);
  if (cardId == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;
  result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);
  if (result != DUEL_ACTION_OK)
    GraveyardExpand_PushTurn(fromTurn, cardId);
  else
    EffectBattlePhase_ForgetKill(controllerFixed);
  return result;
}

/* PG25: LAST CARD for a Special Summon: the monster that now stands in cell (the first empty monster zone before the summon, where
 * PlaceMonsterFromId puts it). The zone is kept, so SK_BIND "target": "LAST_CARD" binds this monster. */
void EffectSkeleton_NoteSummonedLast(const struct EffectRunCtx *run, u8 summonTurn, s8 cell)
{
  struct DuelCard *zone;
  struct EffectLastCard snap;

  if (cell < 0)
    return;
  zone = gTurnZones[MonsterRowOf(summonTurn)][cell];
  if (zone == NULL || zone->id == CARD_NONE)
    return;
  EffectLastCard_Set(&snap, zone->id, FixedOf(summonTurn));
  snap.zone = zone;
  NoteLastCard(run, &snap);
}


static enum DuelActionResult SpecialSummonFrom(const struct EffectScriptStep *step,
                                               const struct EffectRunCtx *run)
{
  u8 controller = run->controller;
  u8 summonTurn;
  u8 fromTurn;
  u8 fixedDuelist;
  u8 mask = SummonZoneMaskOf(step->a1);
  u8 open;
  u8 found;
  u8 i;
  struct DuelSummonOpts opts;
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u16 limit;
  u16 done = 0;

  /* PG39: the BANISHED and EXTRA_DECK sources (effect_skeleton_extra.c) have their own who and zone rules. */
  if (EffectSkeleton_SummonIsBanishedOrExtra(step))
    return EffectSkeleton_SummonBanishedOrExtra(step, run);
  if (mask == 0)
    return DUEL_ACTION_INVALID;
  if (!SummonWhoOk(step))
    return DUEL_ACTION_INVALID;
  if (SummonFromWhoOf(step) == EFFECT_WHO_BOTH && (step->a1 & EFFECT_STEP_PICK) == 0)
    return DUEL_ACTION_INVALID;
  if (step->a2 == EFFECT_COUNT_EVENT_CARD) {
    summonTurn = WhoDuelistAt(step->a0, 0, controller);
    fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, controller);
    result = SpecialSummonEventCard(step, run, summonTurn, fromTurn);
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    return result;
  }
  if (step->a2 == EFFECT_COUNT_REMEMBERED_KILL) {
    /* PG28 (Vampire Baby): the remembered card, from the other duelist's Graveyard. */
    summonTurn = WhoDuelistAt(step->a0, 0, controller);
    fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, controller);
    result = SpecialSummonRemembered(step, run, summonTurn, fromTurn);
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    return result;
  }
  if (step->a2 == EFFECT_COUNT_PRIOR) {
    /* INF16 (Amazoness Shamanism): "up to the number destroyed by this effect". The count is the cards the run's latest
     * card-acting step moved (EffectPriorCount.count); none moved is NO_TARGET, as SK_DRAW PRIOR. */
    limit = (run->prior != NULL) ? run->prior->count : 0;
    if (limit == 0)
      return DUEL_ACTION_NO_TARGET;
  } else if (step->a2 == EFFECT_COUNT_DISTINCT_GY) {
    /* INF17 (Cocoon Party): one summon per distinct name of the matching cards (perFilter) in the controller's Graveyard. None is
     * NO_TARGET. The count is read now, before any summon moves a card. */
    limit = CountDistinctNamesInGraveyard(controller, step->perFilter, run);
    if (limit == 0)
      return DUEL_ACTION_NO_TARGET;
  } else if (!CountLimit(step->a2, &limit)) {
    return DUEL_ACTION_INVALID;
  }
  summonTurn = WhoDuelistAt(step->a0, 0, controller);
  fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, controller);
  fixedDuelist = FixedOf(fromTurn);
  if ((step->a1 & EFFECT_STEP_PICK) != 0) {
    /* INF3: the pick takes one card from the hand, the Graveyard (its menu) or the Deck (its menu). BANISHED has no picker. */
    switch (step->a1 & EFFECT_STEP_A1_MASK) {
    case EFFECT_ZONE_HAND:
      return SpecialSummonPickHand(step, run);
    case EFFECT_ZONE_GRAVEYARD:
      return SpecialSummonPickGraveyard(step, run);
    case EFFECT_ZONE_DECK:
      return SpecialSummonPickDeck(step, run);
    default:
      return DUEL_ACTION_INVALID;
    }
  }

  /* Same gates as Duel_SpecialSummonFromHand / FromDeck / FromGrave, checked before any removal. A listed zone whose gate
   * blocks is skipped; BLOCKED only when every listed zone is blocked. */
  open = mask & (u8)~SummonBlockedMask();
  if (open == 0)
    return DUEL_ACTION_BLOCKED;

  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  /* GB1: "summon_tag": "GB" (EFFECT_SUMMON_TAG_GB in s0, from DECK only): a Gladiator Beast effect summon. */
  opts.summonByGb = (step->s0 & EFFECT_SUMMON_TAG_GB) != 0;
  while (done < limit) {
    s16 cell;

    if (FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]) < 0) {
      lastErr = DUEL_ACTION_NO_ZONE;
      break;
    }

    found = FALSE;
    result = DUEL_ACTION_NO_TARGET;
    cell = FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]);
    for (i = 0; i < 3 && !found; i++) {
      if ((open & SummonZoneOrderAt(i)) != 0)
        result = SummonPassFromZone(SummonZoneOrderAt(i), step, run, fromTurn, summonTurn, fixedDuelist, opts, &found);
    }
    if (!found)
      break;

    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result != DUEL_ACTION_OK) {
      lastErr = result;
      break;
    }
    EffectSkeleton_NoteSummonedLast(run, summonTurn, cell);
    done++;
  }

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return FinishPicks(done, lastErr);
}

/* ---- draw / LP / mill / discard (per duelist of who) -------------------------------- */

/* SK_DRAW: a2 = count cards, or s0 = to_hand_size (a2 0): draw until the hand holds s0 cards (none when it holds that many
 * or more). Duel_DrawCardsUntilHandSize stops at a full hand, as the draw does. */
static enum DuelActionResult DrawFor(u8 duelist, const struct EffectScriptStep *step,
                                     const struct EffectRunCtx *run)
{
  if (step->s0 > 0)
    return Duel_DrawCardsUntilHandSize(duelist, (u8)step->s0, TRUE);
  /* "count": "PRIOR" (PG13 Reload): draws the cards the run's latest card-acting step moved (ctx->prior). Nothing moved, nothing
   * drawn (NO_TARGET). The run keeps no prior storage in a gate context, so the gate never reaches this. */
  if (step->a2 == EFFECT_COUNT_PRIOR) {
    u16 moved = 0;

    if (run != NULL && run->prior != NULL) {
      /* who BOTH (PG20, Card Destruction): each duelist draws the number of its own cards the prior step moved. */
      if (step->a0 == EFFECT_WHO_BOTH)
        moved = run->prior->countFor[duelist <= INACTIVE_DUELIST ? duelist : ACTIVE_DUELIST];
      else
        moved = run->prior->count;
    }

    if (moved == 0)
      return DUEL_ACTION_NO_TARGET;
    return Duel_DrawCards(duelist, (u8)moved, TRUE);
  }
  if (step->a2 == EFFECT_COUNT_ALL || step->a2 == 0)
    return DUEL_ACTION_INVALID;
  return Duel_DrawCards(duelist, step->a2, TRUE);
}

/* a1 = EFFECT_LP_LAST_CARD: amount = s0 * stat * (mul) / div of the run's LAST CARD, read now. s0 is sign * mul (the generator
 * never sets EFFECT_LAST_MUL_100; the flag is read for the old encoding). The halving is applied to the product, so it rounds
 * toward zero as the sign-times-magnitude form does. No last card, or a stat that is not a monster's, gives 0 and nothing
 * changes (NO_TARGET). */
/* Writes a decimal number at out and returns the position after it. */
static u8 *WriteDecimal(u8 *out, u16 value)
{
  u8 digits[5];
  u8 n = 0;

  do {
    digits[n++] = (u8)('0' + value % 10);
    value /= 10;
  } while (value != 0);
  while (n > 0)
    *out++ = digits[--n];
  return out;
}

/* PG26 Mystik Wok: the prompt text, the question and the two options with their values ("#0" ends a line). */
static void MysticWokPromptText(u8 *text, u16 atk, u16 def)
{
  static const u8 sQuestion[] APPEND_RODATA = "Gain LP equal to ATK or DEF?#0  ATK ";
  static const u8 sDef[] APPEND_RODATA = "#0  DEF ";
  u8 *out = text;
  const u8 *in;

  for (in = sQuestion; *in != 0; in++)
    *out++ = *in;
  out = WriteDecimal(out, atk);
  for (in = sDef; *in != 0; in++)
    *out++ = *in;
  out = WriteDecimal(out, def);
  *out = 0;
}

/* PG26 Mystik Wok (LAST CARD stat EFFECT_LAST_CHOOSE_ATK_DEF): the duelist gains the final ATK or the final DEF of the tributed
 * monster (TributeNotingLastCard). The player is asked (the prompt shows both values, with the text hidden flag cleared as the
 * optional-effect prompt does); the AI takes the higher. */
static enum DuelActionResult ChangeLpChosenAtkDef(u8 duelist, const struct EffectLastCard *last)
{
  u8 text[72];
  u8 chooseDef;
  u8 hideEffectText;
  s32 gain;

  if (Duel_IsRealPlayerDecision(FixedOf(duelist))) {
    MysticWokPromptText(text, last->finalAtk, last->finalDef);
    hideEffectText = gHideEffectText;
    gHideEffectText = FALSE;
    chooseDef = Duel_PromptTwoOption(text, CARD_NONE, FALSE);
    gHideEffectText = hideEffectText;
  } else {
    chooseDef = last->finalDef > last->finalAtk;
  }

  gain = chooseDef ? (s32)last->finalDef : (s32)last->finalAtk;
  if (gain == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, gain, TRUE);
}

static enum DuelActionResult ChangeLpLastCard(u8 duelist, const struct EffectScriptStep *step,
                                              const struct EffectRunCtx *run)
{
  const struct EffectLastCard *last = run->last;
  u32 value;
  s32 amount;

  if (last == NULL || last->cardId == CARD_NONE || !last->isMonster)
    return DUEL_ACTION_NO_TARGET;
  if ((step->a2 & EFFECT_LAST_STAT_MASK) == EFFECT_LAST_CHOOSE_ATK_DEF)
    return ChangeLpChosenAtkDef(duelist, last);

  if ((step->a2 & EFFECT_LAST_MAX_ATK_DEF) != 0) {
    /* INF20 (Evil HERO Inferno Wing): the higher of the LAST CARD's printed ATK and DEF. */
    value = last->atk > last->def ? last->atk : last->def;
  } else {
    switch (step->a2 & EFFECT_LAST_STAT_MASK) {
    case EFFECT_LAST_ATK:
      /* INF17 (Ace of Sword): "final": the LAST CARD's final ATK, noted when it was selected (SK_SELECT) or tributed. */
      value = (step->a2 & EFFECT_LAST_FINAL_ATK) != 0 ? last->finalAtk : last->atk;
      break;
    case EFFECT_LAST_DEF:
      value = last->def;
      break;
    case EFFECT_LAST_LEVEL:
      value = last->level;
      break;
    default:
      return DUEL_ACTION_INVALID;
    }
  }
  if (step->a2 & EFFECT_LAST_MUL_100)
    value *= 100;

  amount = (s32)value * (s32)step->s0;
  if (step->a2 & EFFECT_LAST_DIV_2)
    amount /= 2;
  if (amount == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, amount, TRUE);
}

/* a1 = EFFECT_LP_ATTACKER (SK_CHANGE_LP, TRAP_ON_ATTACK): amount = s0 (sign) * the attacker's current final ATK. The attacker
 * is read from the attack window (AttackerZone); no attacker, or a zero ATK, is NO_TARGET. */
static enum DuelActionResult ChangeLpAttacker(u8 duelist, const struct EffectScriptStep *step,
                                              const struct EffectRunCtx *run)
{
  struct DuelCard *zone = AttackerZone(run);
  s32 amount;

  if (zone == NULL || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  amount = (s32)Duel_GetZoneFinalAtk(zone) * (s32)step->s0;
  if (amount == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, amount, TRUE);
}

static enum DuelActionResult ChangeLpPriorOpp(u8 duelist, const struct EffectScriptStep *step,
                                              const struct EffectRunCtx *run);

/* a1 = EFFECT_LP_THIS_COUNTER (PG31, Wave-Motion Cannon): amount = s0 (sign * mul) * the owning card's counter (permStage). A zero
 * counter, no owning card or a zero amount is NO_TARGET. */
static enum DuelActionResult ChangeLpThisCounter(u8 duelist, const struct EffectScriptStep *step,
                                                 const struct EffectRunCtx *run)
{
  s32 amount;

  if (run->source == NULL || run->source->permStage <= 0)
    return DUEL_ACTION_NO_TARGET;
  amount = (s32)step->s0 * (s32)run->source->permStage;
  if (amount == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, amount, TRUE);
}

/* a1 = EFFECT_LP_DIE (PG21): amount = s0 (sign * mul) * the run's die result (SK_ROLL_DIE). No roll is NO_TARGET. */
static enum DuelActionResult ChangeLpDie(u8 duelist, const struct EffectScriptStep *step,
                                         const struct EffectRunCtx *run)
{
  s32 amount;

  if (run->die == NULL || *run->die == 0)
    return DUEL_ACTION_NO_TARGET;
  amount = (s32)step->s0 * (s32)*run->die;
  if (amount == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, amount, TRUE);
}

/* a1 = EFFECT_LP_EVENT (SK_CHANGE_LP, ON_LP_GAIN / ON_EFFECT_DAMAGE): amount = s0 (sign * mul) * the event's LP change. No
 * event amount (eventParam 0) or a zero amount is NO_TARGET. */
static enum DuelActionResult ChangeLpEvent(u8 duelist, const struct EffectScriptStep *step,
                                           const struct EffectRunCtx *run)
{
  s32 amount;

  if (run->eventParam == 0)
    return DUEL_ACTION_NO_TARGET;
  amount = (s32)run->eventParam * (s32)step->s0;
  if (amount == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, amount, TRUE);
}

/* a1 = EFFECT_LP_HALF (a cost, who SELF): lose half the current LP, rounded down. Paying 0 is not a failure. */
static enum DuelActionResult ChangeLpForBody(u8 duelist, const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run);

/* DT9: an SK_CHANGE_LP cost ("cost": true, EFFECT_LP_COST_FLAG) is marked as a cost for the whole payment (Duel_BeginLpCost), so
 * Duel_ChangeLp does not take it as effect damage. Every other LP step is effect damage or a gain, and is not marked. */
static enum DuelActionResult ChangeLpFor(u8 duelist, const struct EffectScriptStep *step,
                                         const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  if (!(step->a2 & EFFECT_LP_COST_FLAG))
    return ChangeLpForBody(duelist, step, run);
  Duel_BeginLpCost();
  result = ChangeLpForBody(duelist, step, run);
  Duel_EndLpCost();
  return result;
}

static enum DuelActionResult ChangeLpForBody(u8 duelist, const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run)
{
  s32 pay;

  /* A Spell's LP cost (EFFECT_LP_COST_FLAG) is waived under NO_SPELL_LP_COST: nothing is paid, and nothing is an LP event. */
  if ((step->a2 & EFFECT_LP_COST_FLAG) && SpellLpCostWaived(run))
    return DUEL_ACTION_OK;
  if (step->a1 == EFFECT_LP_HALF) {
    pay = (s32)(gDuelLifePoints[FixedOf(duelist)] / 2);
    if (pay == 0)
      return DUEL_ACTION_OK;
    return Duel_ChangeLp(duelist, -pay, TRUE);
  }
  if (step->a1 == EFFECT_LP_LAST_CARD)
    return ChangeLpLastCard(duelist, step, run);
  if (step->a1 == EFFECT_LP_ATTACKER)
    return ChangeLpAttacker(duelist, step, run);
  if (step->a1 == EFFECT_LP_EVENT)
    return ChangeLpEvent(duelist, step, run);
  if (step->a1 == EFFECT_LP_DIE)
    return ChangeLpDie(duelist, step, run);
  if (step->a1 == EFFECT_LP_THIS_COUNTER)
    return ChangeLpThisCounter(duelist, step, run);
  if (step->a1 == EFFECT_LP_PRIOR_OPP)
    return ChangeLpPriorOpp(duelist, step, run);
  return Duel_ChangeLp(duelist, step->s0, TRUE);
}

static enum DuelActionResult MillFor(u8 duelist, const struct EffectScriptStep *step,
                                     const struct EffectRunCtx *run)
{
  if (step->a2 == EFFECT_COUNT_ALL || step->a2 == 0)
    return DUEL_ACTION_INVALID;
  /* DT3: the milled cards carry the opponent cause when the run's controller is not the milled duelist. */
  return Duel_MillTopDeckCardsCaused(duelist, step->a2, TRUE, OpponentSendCause(duelist, run));
}

/* Duel_DiscardRandomFromHand (same random picks, same graphics update), but each card sent notes LAST CARD first. */
static enum DuelActionResult DiscardRandomNoting(u8 duelist, u8 count, const struct EffectRunCtx *run)
{
  struct DuelCard **handRow = gTurnHands[duelist];
  struct EffectLastCard snap;
  u8 i;

  for (i = 0; i < count; i++) {
    struct DuelCard *slot;
    s8 zone;

    if (Duel_CountCardsInHand(handRow) == 0)
      return DUEL_ACTION_NO_TARGET;

    zone = Duel_PickRandomHandZone(duelist);
    if (zone < 0)
      return DUEL_ACTION_NO_TARGET;

    slot = ExpandedHand_ZoneAtHandRow(handRow, (u8)zone);
    EffectLastCard_Set(&snap, slot->id, FixedOf(duelist));
    EffectEvent_SetSentToGyCause(OpponentSendCause(duelist, run));
    ClearZoneAndSendMonToGraveyard(slot, duelist);
    EffectEvent_SetSentToGyCause(0);
    NoteLastCard(run, &snap);
    NotePriorMoved(run, duelist);

    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
  }

  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

/* SK_DISCARD "all" (PG20, Card Destruction, Royal Tribute): every card of duelist's hand that matches the filter. Slots are read in
 * order and a sent slot stays where it was (ClearZone leaves a hole), so the walk is safe. Nothing matching is NO_TARGET. */
static enum DuelActionResult DiscardAllFor(u8 duelist, const struct EffectScriptStep *step,
                                           const struct EffectRunCtx *run)
{
  struct EffectLastCard snap;
  struct DuelCard *slot;
  u8 any = FALSE;
  u8 i;

  for (i = 0; i < ExpandedHand_MaxSlots(); i++) {
    slot = ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], i);
    if (slot == NULL || slot->id == CARD_NONE)
      continue;
    if (!EffectFilter_MatchCard(step->filter, slot->id, slot, run))
      continue;

    EffectLastCard_Set(&snap, slot->id, FixedOf(duelist));
    EffectEvent_SetSentToGyCause(OpponentSendCause(duelist, run));
    ClearZoneAndSendMonToGraveyard(slot, duelist);
    EffectEvent_SetSentToGyCause(0);
    NoteLastCard(run, &snap);
    NotePriorMoved(run, duelist);
    any = TRUE;
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
  }

  if (!any)
    return DUEL_ACTION_NO_TARGET;
  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

static enum DuelActionResult DiscardFor(u8 duelist, const struct EffectScriptStep *step,
                                        const struct EffectRunCtx *run)
{
  if (step->a2 == EFFECT_DISCARD_ALL)
    return DiscardAllFor(duelist, step, run);
  if (step->a2 == EFFECT_COUNT_ALL || step->a2 == 0)
    return DUEL_ACTION_INVALID;
  /* exact (a cost): all or nothing, so a short hand is no discard at all. */
  if (step->s0 == EFFECT_STEP_EXACT && CountZonesFor(duelist, EFFECT_ZONE_HAND, 0, run, 0) < step->a2)
    return DUEL_ACTION_NO_TARGET;
  return DiscardRandomNoting(duelist, step->a2, run);
}

/* ---- SK_DISCARD "pick" (who SELF): the controller's hand --------------------------------- */

/* Every card in turnDuelist's hand, in column order. Returns the count (at most EFFECT_SKEL_PICK_MAX). */
static u8 HandCandidates(u8 turnDuelist, struct DuelCard **out)
{
  struct DuelCard *zone;
  u8 n = 0;
  u8 col;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone != NULL && zone->id != CARD_NONE)
      out[n++] = zone;
  }
  return n;
}

/* PG37: the hand candidates that match a picked discard's filter (in place; returns the new count). */
static u8 FilterHandCandidates(struct DuelCard **candidates, u8 n, const struct EffectScriptStep *step,
                              const struct EffectRunCtx *run)
{
  u8 kept = 0;
  u8 i;

  for (i = 0; i < n; i++) {
    if (SlotMatches(candidates[i]->id, candidates[i], step->filter, run, 0))
      candidates[kept++] = candidates[i];
  }
  return kept;
}

/* PG37: the automatic pick of a filtered discard: the monster of highest base ATK, else the first candidate (the legacy AI
 * discarded the highest-ATK monster of the matches for Armed Dragon LV5). */
static struct DuelCard *HighestAtkMonsterCandidate(struct DuelCard **candidates, u8 n)
{
  struct DuelCard *best = NULL;
  u16 bestAtk = 0;
  u8 i;

  for (i = 0; i < n; i++) {
    if (GetTypeGroup(candidates[i]->id) != TYPE_GROUP_MONSTER)
      continue;
    if (best == NULL || gCardData_NEW[candidates[i]->id].atk > bestAtk) {
      best = candidates[i];
      bestAtk = gCardData_NEW[candidates[i]->id].atk;
    }
  }
  return best != NULL ? best : (n > 0 ? candidates[0] : NULL);
}

/* The automatic discard (AI, opponent's turn, AI simulation): the first non-monster by column. With only monsters in
 * hand, the one of lowest base ATK (card data), the lowest column on a tie. NULL for an empty hand. */
static struct DuelCard *AutoDiscardZone(u8 turnDuelist)
{
  struct DuelCard *monster = NULL;
  struct DuelCard *zone;
  u16 lowest = 0;
  u8 col;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone == NULL || zone->id == CARD_NONE)
      continue;
    if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
      return zone;
    SetCardInfo(zone->id);
    if (monster == NULL || gCardInfo.atk < lowest) {
      monster = zone;
      lowest = gCardInfo.atk;
    }
  }
  return monster;
}

/* SendZoneToGraveyard for a discard: notes the card as LAST CARD when it is sent. */
static enum DuelActionResult SendZoneToGraveyardNoting(struct DuelCard *zone, u8 turnDuelist,
                                                       const struct EffectRunCtx *run, u8 updateGfx)
{
  struct EffectLastCard snap;
  enum DuelActionResult result;

  EffectLastCard_Set(&snap, zone != NULL ? zone->id : CARD_NONE, FixedOf(turnDuelist));
  result = SendZoneToGraveyardCaused(zone, turnDuelist, updateGfx,
                                     EFFECT_EVENT_SENT_BY_EFFECT | OpponentSendCause(turnDuelist, run));
  if (result == DUEL_ACTION_OK) {
    NoteLastCard(run, &snap);
    NotePriorMoved(run, turnDuelist);
  }
  return result;
}

/* picker SELF on who OPP (PG8): the AI controller's choice of the opponent's card, with no hand-value heuristic to lean on
 * (the legacy AI took a random card). The highest base ATK monster of the candidates, else the first card by column. */
struct DuelCard *AiPickFromCandidates(struct DuelCard **candidates, u8 n)
{
  struct DuelCard *best = NULL;
  u16 bestAtk = 0;
  u8 i;

  for (i = 0; i < n; i++) {
    if (GetTypeGroup(candidates[i]->id) != TYPE_GROUP_MONSTER)
      continue;
    SetCardInfo(candidates[i]->id);
    if (best == NULL || gCardInfo.atk > bestAtk) {
      best = candidates[i];
      bestAtk = gCardInfo.atk;
    }
  }
  return best != NULL ? best : candidates[0];
}

/* The card a who OPP pick takes from the candidates (the cards of the opponent's hand, n >= 1). Picker SELF: the controller
 * chooses, the human with the revealed-hand selection (EffectSkeleton_PlayerPickOppHand, when askPlayer), the AI by
 * AiPickFromCandidates. Picker OPP: the opponent chooses from its own hand. A human opponent gets the hand cursor and is asked
 * again after a cancel (the discard is mandatory); an AI opponent takes AutoDiscardZone (its least valuable card). NULL only
 * when the duel ends. */
static struct DuelCard *ChooseOppHandCard(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                          u8 target, u8 askPlayer, struct DuelCard **candidates, u8 n)
{
  struct DuelCard *zone = NULL;

  (void)run;
  if (!(step->a1 & EFFECT_STEP_PICKER_OPP)) {
    if (askPlayer)
      return EffectSkeleton_PlayerPickOppHand(gTurnHands[target]);
    return AiPickFromCandidates(candidates, n);
  }
  if (FixedOf(target) != DUEL_PLAYER || gHideEffectText)
    return AutoDiscardZone(target);
  while (zone == NULL && IsDuelOver() != TRUE)
    zone = EffectSkeleton_PlayerPickHandCard(candidates, n);
  return zone;
}

/* After a picker SELF pick by the human from the opponent's hand: the result screen (the legacy Confiscation's). */
static void ShowAfterOppPick(const struct EffectScriptStep *step, u8 askPlayer)
{
  if (askPlayer && !(step->a1 & EFFECT_STEP_PICKER_OPP))
    EffectSkeleton_ShowOppHandResult();
}

/* ---- SK_DISCARD "event_card" (PG28, Drop Off): the card the event names, from the drawing duelist's hand ----------------- */

/* The event's hand zone and card (EffectRunCtx eventZone / eventCardId, set by the Draw Phase ON_DRAW event). The zone must still
 * hold that card. The drawing duelist is the event's (run->eventDuelist). */
static enum DuelActionResult DiscardEventCard(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->eventZone;

  if (step->a0 != EFFECT_WHO_OPP || step->a2 != 1 || !IsValidTurnDuelist(run->eventDuelist))
    return DUEL_ACTION_INVALID;
  if (zone == NULL || run->eventCardId == CARD_NONE || zone->id != run->eventCardId)
    return DUEL_ACTION_NO_TARGET;
  return SendZoneToGraveyardNoting(zone, run->eventDuelist, run, TRUE);
}

/* A cost: the controller discards one hand card. With the cursor the human picks it (a cancel on an IGNITION aborts,
 * as other picks do); otherwise AutoDiscardZone. Sent to the graveyard (SendZoneToGraveyard). who OPP (PG8): the card comes
 * from the opponent's hand, picked as ChooseOppHandCard says (picker SELF or OPP). */
static enum DuelActionResult DiscardPick(const struct EffectScriptStep *step,
                                         const struct EffectRunCtx *run, u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  enum DuelActionResult result;
  struct DuelCard *zone;
  u8 target;
  u8 n;

  if (step->a2 != 1 || (step->a0 != EFFECT_WHO_SELF && step->a0 != EFFECT_WHO_OPP))
    return DUEL_ACTION_INVALID;

  target = WhoDuelistAt(step->a0, 0, run->controller);
  n = HandCandidates(target, candidates);
  /* PG37 (Armed Dragon LV5): a picked SELF discard may take a filter; only the matching hand cards are candidates. */
  if (step->filter != 0 && step->a0 == EFFECT_WHO_SELF)
    n = FilterHandCandidates(candidates, n, step, run);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  if (step->a0 == EFFECT_WHO_OPP) {
    zone = ChooseOppHandCard(step, run, target, askPlayer, candidates, n);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_NO_TARGET;
    /* The revealed-hand pick (picker SELF, human) keeps its own screen: no board redraw (see SendZoneToGraveyard). */
    result = SendZoneToGraveyardNoting(zone, target, run, !(askPlayer && !(step->a1 & EFFECT_STEP_PICKER_OPP)));
    if (result == DUEL_ACTION_OK)
      ShowAfterOppPick(step, askPlayer);
    return result;
  }

  if (askPlayer) {
    zone = EffectSkeleton_PlayerPickHandCard(candidates, n);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else if ((step->a1 & EFFECT_DISCARD_AI_FIRST_COLUMN) != 0) {
    /* INF14 (Destiny Draw, Destiny HERO - Dunker): the AI discards the first match by column, as the legacy card. */
    zone = candidates[0];
  } else if (step->filter != 0 && step->a0 == EFFECT_WHO_SELF) {
    zone = HighestAtkMonsterCandidate(candidates, n);
  } else {
    zone = AutoDiscardZone(run->controller);
  }
  return SendZoneToGraveyardNoting(zone, run->controller, run, TRUE);
}

static u8 SourceOnField(const struct EffectRunCtx *run);

/* ---- PG42 (Guardian Eatos): SK_SEND_LINKED_EQUIP_TO_GY and the Graveyard pick of SK_BANISH ------------------------------ */

/* The Equip Spell of the controller that is equipped to the source monster (dynamic_equip.c reads the link table). NULL when there is
 * none. */
static struct DuelCard *LinkedEquipSpellOfSource(const struct EffectRunCtx *run)
{
  if (!SourceOnField(run) || !IsValidTurnDuelist(run->controller))
    return NULL;
  return DynamicEquip_SpellOfTargetFor(run->source, FixedOf(run->controller));
}

/* SK_SEND_LINKED_EQUIP_TO_GY (an IGNITION cost): the linked Equip Spell goes to its owner's Graveyard (a cost, noted as LAST CARD),
 * and the Equip's stages leave with it (ClearZone). */
static enum DuelActionResult SendLinkedEquipToGraveyard(const struct EffectRunCtx *run)
{
  struct DuelCard *spellZone = LinkedEquipSpellOfSource(run);

  if (spellZone == NULL)
    return DUEL_ACTION_NO_TARGET;
  if (SendZoneToGraveyardNoting(spellZone, run->controller, run, TRUE) != DUEL_ACTION_OK)
    return DUEL_ACTION_NO_TARGET;
  NotifyDynamicEquipFieldChanged();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

/* SK_BANISH with "pick" from a Graveyard (PG42, Guardian Eatos "target up to N"): the controller picks up to count matches of who's
 * Graveyard, one after another (the menu of PickGraveyardIndex, as SK_ADD_FROM_GY's pick; the AI takes the top matches). A cancel
 * ends the choice. The chosen cards are banished from the top down, so the indices stay valid. Zero chosen is NO_TARGET. */
static enum DuelActionResult BanishGraveyardPicked(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                   u8 askPlayer)
{
  s16 chosen[SK_ADD_FROM_GY_CHOICE_MAX];
  u8 turnDuelist;
  u8 fixedDuelist;
  u16 limit;
  u16 done = 0;
  u8 n = 0;
  u8 i;
  u8 j;

  if (step->a0 != EFFECT_WHO_SELF && step->a0 != EFFECT_WHO_OPP)
    return DUEL_ACTION_INVALID;
  if (!CountLimit(step->a2, &limit) || limit > SK_ADD_FROM_GY_CHOICE_MAX)
    return DUEL_ACTION_INVALID;
  if (Necrovalley_BlocksGraveyardMove())
    return DUEL_ACTION_BLOCKED;

  turnDuelist = WhoDuelistAt(step->a0, 0, run->controller);
  fixedDuelist = FixedOf(turnDuelist);
  while (n < limit) {
    s16 index = PickGraveyardIndex(fixedDuelist, step->filter, run, askPlayer, chosen, n);

    if (index < 0)
      break;
    chosen[n++] = index;
  }
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  /* Sort the chosen indices from the top down (insertion sort; at most SK_ADD_FROM_GY_CHOICE_MAX). */
  for (i = 1; i < n; i++) {
    s16 v = chosen[i];

    for (j = i; j > 0 && chosen[j - 1] < v; j--)
      chosen[j] = chosen[j - 1];
    chosen[j] = v;
  }

  for (i = 0; i < n; i++) {
    if (Duel_BanishGraveyardAtTurn(turnDuelist, (u8)chosen[i]) != CARD_NONE) {
      done++;
      NotePriorMoved(run, turnDuelist);
    }
  }

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

/* PG42 (Deck Destruction Virus): SK_TIMED_WATCH. who OPP only: the watched duelist's draws of monsters with ATK at or below s0 go
 * to its Graveyard for a turns (a2) End Phases of its own (effect_timed_watch.c). The card that starts it is the run's card. */
static enum DuelActionResult TimedWatchOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixed;

  if (step->a0 != EFFECT_WHO_OPP || step->a2 == 0 || step->s0 <= 0 || step->s0 > 0xFFFF)
    return DUEL_ACTION_INVALID;
  fixed = FixedOf(WhoDuelistAt(step->a0, 0, run->controller));
  EffectTimedWatch_Start(fixed, step->a2, (u16)step->s0, run->cardId);
  return DUEL_ACTION_OK;
}

/* PG42 (Forced Requisition): SK_DISCARD with pick and count EVENT: the opponent discards the event's count, one pick after another
 * (DiscardPick, with a count of 1 each). Stops early when the hand runs out (the discard takes as many as it can); a cancelled
 * pick ends it too. Fails only when nothing was discarded. */
static enum DuelActionResult DiscardPickEventCount(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                   u8 askPlayer)
{
  struct EffectScriptStep one = *step;
  enum DuelActionResult result = DUEL_ACTION_NO_TARGET;
  u16 want = run->eventParam;
  u16 done = 0;

  if (step->a2 != EFFECT_COUNT_EVENT || want == 0)
    return DUEL_ACTION_NO_TARGET;
  one.a2 = 1;
  while (done < want) {
    result = DiscardPick(&one, run, askPlayer);
    if (result != DUEL_ACTION_OK)
      break;
    done++;
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
  }
  if (done > 0)
    return DUEL_ACTION_OK;
  return result;
}

/* ---- costs: SK_TRIBUTE and SK_SEND_SELF_TO_GY -------------------------------------------- */

/* The automatic tribute: the controller's monster of lowest final ATK that matches the filter (gods never). Ties go to
 * the lowest column. BuildPicks sorts by ATK, highest first, so the lowest is the last of its value. */
static struct DuelCard *AutoTributeZone(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  struct DuelCard *best = NULL;
  struct DuelCard *zone;
  u16 bestAtk = 0;
  u8 m;
  u8 j;

  m = BuildPicks(WhoDuelistAt(step->a0, 0, run->controller), EFFECT_ZONE_MONSTERS, picks);
  for (j = 0; j < m; j++) {
    zone = picks[j].zone;
    if (!SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
      continue;
    if (best == NULL || picks[j].atk < bestAtk) {
      best = zone;
      bestAtk = picks[j].atk;
    }
  }
  return best;
}

static enum DuelActionResult PickFieldAndActOne(u8 act, u8 zoneKind,
                                                const struct EffectScriptStep *step,
                                                const struct EffectRunCtx *run);

/* PG21: a tribute by a turn-player who (Ectoplasmer) notes the tributed monster as LAST CARD (its base ATK is the original ATK), so
 * a later SK_CHANGE_LP "amount" LAST_CARD can use it. The other tributes note nothing (a tribute is a cost, see ActOnFieldZoneNoting). */
static enum DuelActionResult TributeNotingLastCard(u8 duelist, struct DuelCard *zone, const struct EffectRunCtx *run)
{
  struct EffectLastCard snap;
  enum DuelActionResult result;

  EffectLastCard_Set(&snap, zone->id, FixedOf(duelist));
  /* PG26: the final stats of the monster before it leaves (Mystik Wok's choice reads them). */
  snap.finalAtk = Duel_GetZoneFinalAtk(zone);
  snap.finalDef = Duel_GetZoneFinalDef(zone);
  result = ActOnFieldZone(SK_ACT_TRIBUTE, duelist, zone);
  if (result == DUEL_ACTION_OK) {
    NoteLastCard(run, &snap);
    NotePriorMoved(run, duelist);
  }
  return result;
}

static u8 SourceOnField(const struct EffectRunCtx *run);

/* DT8a (Turbo Booster, "Tribute this card"): SK_TRIBUTE with a0 EFFECT_STEP_THIS_CARD sends the owning monster itself, the source
 * zone and no other copy of its card. The source must still be on the controller's monster row. Not a pick. */
static enum DuelActionResult TributeThisCard(const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->source;
  u8 col;
  u8 onRow = FALSE;

  if (Effect_GlobalRuleActive(EFFECT_RULE_NO_TRIBUTES))
    return DUEL_ACTION_BLOCKED;
  if (!SourceOnField(run))
    return DUEL_ACTION_NO_TARGET;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gTurnZones[MonsterRowOf(run->controller)][col] == zone)
      onRow = TRUE;
  }
  if (!onRow)
    return DUEL_ACTION_NO_TARGET;
  return ActOnFieldZone(SK_ACT_TRIBUTE, run->controller, zone);
}

/* SK_TRIBUTE: one monster of the controller is sent to the graveyard. Pick: the cursor (PickFieldAndActOne), else the
 * automatic choice. A cancelled pick returns DUEL_ACTION_CANCELLED through PickFieldAndActOne. */
static enum DuelActionResult TributeOne(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                        u8 askPlayer)
{
  struct DuelCard *zone;
  enum DuelActionResult result;
  u8 duelist;

  if (Effect_GlobalRuleActive(EFFECT_RULE_NO_TRIBUTES))
    return DUEL_ACTION_BLOCKED;
  /* DT8a: "this_card" (a0 EFFECT_STEP_THIS_CARD): the owning monster is the tribute, whatever the filter or the pick. */
  if (step->a0 & EFFECT_STEP_THIS_CARD)
    return TributeThisCard(run);
  if (askPlayer) {
    result = PickFieldAndActOne(SK_ACT_TRIBUTE, EFFECT_ZONE_MONSTERS, step, run);
    /* PG21: the turn-player tribute is mandatory ("the turn player must Tribute 1 face-up monster"), so a cancelled cursor
     * re-opens the pick, as the picker OPP discard does (ba0f53d). Only a duel end stops it. */
    while (result == DUEL_ACTION_CANCELLED && IsTurnPlayerWho(step->a0) && IsDuelOver() != TRUE)
      result = PickFieldAndActOne(SK_ACT_TRIBUTE, EFFECT_ZONE_MONSTERS, step, run);
    return result;
  }

  duelist = WhoDuelistAt(step->a0, 0, run->controller);
  zone = AutoTributeZone(step, run);
  if (zone == NULL)
    return DUEL_ACTION_NO_TARGET;
  /* A tribute notes LAST CARD for the turn player (PG21) or when the generator set EFFECT_TRIBUTE_NOTE_LAST (PG25: a level_rel_last
   * Special Summon reads its Level). Any other tribute notes nothing, as before. */
  if (IsTurnPlayerWho(step->a0) || (step->a1 & EFFECT_TRIBUTE_NOTE_LAST) != 0)
    return TributeNotingLastCard(duelist, zone, run);
  result = ActOnFieldZone(SK_ACT_TRIBUTE, duelist, zone);
  if (result == DUEL_ACTION_OK)
    NotePriorMoved(run, duelist);
  return result;
}

/* SK_TRIBUTE count: a2 monsters, one after another (a2 0 reads as 1). Each one is a TributeOne, so with pick the cursor asks
 * for every monster. Returns OK when all were sent; otherwise the result of the step that stopped it (the ones already sent
 * stay sent). */
static enum DuelActionResult TributeCount(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                          u8 askPlayer)
{
  u16 want = step->a2 == 0 ? 1 : step->a2;
  u16 done = 0;
  enum DuelActionResult result = DUEL_ACTION_NO_TARGET;

  while (done < want) {
    result = TributeOne(step, run, askPlayer);
    if (result != DUEL_ACTION_OK)
      break;
    done++;
  }
  return done == want ? DUEL_ACTION_OK : result;
}

/* The owning card (run->source) is on a field zone of either duelist and still holds its card. Read through the turn
 * rows (the same rows CardOnFieldFor reads), as the other skeleton ops do. */
static u8 SourceOnField(const struct EffectRunCtx *run)
{
  struct DuelCard *source = run->source;
  u8 duelist;
  u8 col;

  if (source == NULL || source->id == CARD_NONE || source->id != run->cardId)
    return FALSE;
  for (duelist = ACTIVE_DUELIST; duelist <= INACTIVE_DUELIST; duelist++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gTurnZones[MonsterRowOf(duelist)][col] == source
          || gTurnZones[BackrowOf(duelist)][col] == source)
        return TRUE;
    }
  }
  return FALSE;
}

/* SK_SEND_SELF_TO_GY: the owning card goes to its controller's graveyard. Not a destroy (no ON_DESTROY). */
static enum DuelActionResult SendSelfToGraveyard(const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  if (!SourceOnField(run))
    return DUEL_ACTION_NO_TARGET;
  result = SendZoneToGraveyard(run->source, run->controller, TRUE);
  if (result == DUEL_ACTION_OK)
    NotePriorMoved(run, run->controller);
  return result;
}

/* ---- PG37 SK_SEND_FIELD_CARD_TO_GY (Levia-Dragon - Daedalus, an IGNITION cost) ------------------------------------------ */

/* The first face-up card the controller controls (a monster or Spell & Trap zone) that matches the step's filter. */
static struct DuelCard *FaceUpFieldCardMatching(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u8 n;
  u8 i;

  n = BuildPicks(run->controller, EFFECT_ZONE_FIELD, picks);
  for (i = 0; i < n; i++) {
    if (SlotMatches(picks[i].zone->id, picks[i].zone, step->filter, run, SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS))
      return picks[i].zone;
  }
  return NULL;
}

/* or_field (EFFECT_STEP_OR_FIELD): the field is the one the step may stand in for (s0). */
static u8 OrFieldPays(const struct EffectScriptStep *step)
{
  return (step->a1 & EFFECT_STEP_OR_FIELD) != 0 && gDuel.field == (u8)step->s0;
}

/* The legacy Umi cost revert (levia_dragon_daedalus.c ResetFieldToArenaAfterUmiCost): the Umi field goes back to the Arena. */
static void RevertFieldToArenaForCost(void)
{
  RevertCustomFieldToArena();

  if (gDuel.field == FIELD_ARENA)
    return;

  gDuel.field = FIELD_ARENA;

  if (!gHideEffectText)
    SetDuelFieldGfx(gDuel.field);

  EffectEvent_EmitSimple(EFFECT_EVENT_ON_FIELD_CHANGE, CARD_NONE, NULL);
}

/* The cost gate: a matching face-up card, or (or_field) the Umi field itself. */
static u8 SendFieldCardGateHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  if (!IsValidTurnDuelist(run->controller))
    return FALSE;
  if (FaceUpFieldCardMatching(step, run) != NULL)
    return TRUE;
  return OrFieldPays(step);
}

/* ---- PG44 SK_REVERT_FIELD (Pandemonium, ACTIVATE) ----------------------------------------------------------------------
 * The legacy ResetActiveFieldTerrain: after the other Field Spells are destroyed, the field goes back to the Arena (a custom field
 * is reverted, a vanilla terrain is cleared). Unlike the Umi cost revert, no ON_FIELD_CHANGE is emitted, as the legacy did not. */
static enum DuelActionResult RevertFieldOp(void)
{
  RevertCustomFieldToArena();

  if (gDuel.field == FIELD_ARENA)
    return DUEL_ACTION_OK;

  gDuel.field = FIELD_ARENA;

  if (!gHideEffectText)
    SetDuelFieldGfx(gDuel.field);
  return DUEL_ACTION_OK;
}

/* ---- PG38 SK_SEND_ALL_TO_GY (Chaos Emperor Dragon - Envoy of the End, an IGNITION cost) ----------------------------------
 * The legacy board wipe: every card in both duelists' hands and monster / Spell & Trap zones goes to its owner's Graveyard. The
 * turn player's hand first, then the other duelist's; then the turn player's monster and Spell & Trap zones, then the other's. The
 * owning card and God cards stay on the field, as the legacy wipe kept them. Each send is Duel_DestroyZone with no gfx, as the
 * legacy wipe did, and one update follows. Each card notes PRIOR for its owner (turn duelist), so SK_CHANGE_LP "PRIOR_OPP" reads
 * the opponent-owned count (countFor). Turn-relative rows only (the skeleton ops read no fixed rows). */
static enum DuelActionResult SendAllToGraveyard(const struct EffectRunCtx *run)
{
  u8 any = FALSE;
  u8 duelist;
  u8 i;
  u8 col;

  for (duelist = ACTIVE_DUELIST; duelist <= INACTIVE_DUELIST; duelist++) {
    for (i = 0; i < ExpandedHand_MaxSlots(); i++) {
      struct DuelCard *slot = ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], i);

      if (slot == NULL || slot->id == CARD_NONE)
        continue;
      Duel_DestroyZone(slot, duelist, FALSE);
      if (slot->id == CARD_NONE) {
        any = TRUE;
        NotePriorMoved(run, duelist);
      }
      if (IsDuelOver() == TRUE)
        return DUEL_ACTION_DUEL_OVER;
    }
  }

  for (duelist = ACTIVE_DUELIST; duelist <= INACTIVE_DUELIST; duelist++) {
    u8 rows[2];

    rows[0] = MonsterRowOf(duelist);
    rows[1] = BackrowOf(duelist);
    for (i = 0; i < 2; i++) {
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        struct DuelCard *zone = gTurnZones[rows[i]][col];

        if (zone == NULL || zone == run->source || zone->id == CARD_NONE || IsGodCard(zone->id))
          continue;
        Duel_DestroyZone(zone, duelist, FALSE);
        if (zone->id == CARD_NONE) {
          any = TRUE;
          NotePriorMoved(run, duelist);
        }
        if (IsDuelOver() == TRUE)
          return DUEL_ACTION_DUEL_OVER;
      }
    }
  }

  if (!any)
    return DUEL_ACTION_NO_TARGET;
  NotifyDynamicEquipFieldChanged();
  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

/* a1 = EFFECT_LP_PRIOR_OPP (PG38): amount = s0 (sign * mul) * the cards the latest card-acting step moved that the duelist (the
 * opponent, who must be OPP) owned. No such card, or a zero amount, is NO_TARGET. */
static enum DuelActionResult ChangeLpPriorOpp(u8 duelist, const struct EffectScriptStep *step,
                                              const struct EffectRunCtx *run)
{
  s32 amount;

  if (run->prior == NULL || duelist > INACTIVE_DUELIST)
    return DUEL_ACTION_NO_TARGET;
  amount = (s32)step->s0 * (s32)run->prior->countFor[duelist];
  if (amount == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(duelist, amount, TRUE);
}

/* SK_SEND_FIELD_CARD_TO_GY: sends the first matching face-up card the controller controls to its Graveyard (a cost; the card is
 * noted as LAST CARD). An or_field Umi with no matching card is paid by reverting the Umi field instead. A send of the card with
 * the Umi field up reverts the field too (the legacy Umi cost did both). */
static enum DuelActionResult SendFieldCardToGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = FaceUpFieldCardMatching(step, run);
  u8 umiField = OrFieldPays(step);

  if (zone != NULL) {
    if (SendZoneToGraveyardNoting(zone, run->controller, run, TRUE) != DUEL_ACTION_OK)
      return DUEL_ACTION_NO_TARGET;
    if (umiField)
      RevertFieldToArenaForCost();
    return DUEL_ACTION_OK;
  }
  if (umiField) {
    RevertFieldToArenaForCost();
    return DUEL_ACTION_OK;
  }
  return DUEL_ACTION_NO_TARGET;
}

/* SK_BANISH_SELF_FROM_GY (GY_IGNITION cost): the owning card is still at the Graveyard index the guard found (run->gyFixed /
 * gyIndex, 0 = bottom), and no Graveyard banish is blocked (Necrovalley, Gravekeeper's Inscription). */
static u8 OwnerAtGraveyardIndex(const struct EffectRunCtx *run)
{
  if (run->gyFixed > DUEL_OPPONENT)
    return FALSE;
  if (run->gyIndex >= GraveyardExpand_GetCount(run->gyFixed))
    return FALSE;
  return GraveyardExpand_GetCardAt(run->gyFixed, run->gyIndex) == run->cardId;
}

static u8 GraveyardBanishBlocked(void)
{
  return Necrovalley_BlocksGraveyardBanish() || GravekeepersInscription_BlocksGraveyardBanish();
}

/* The cost moves the card out of the Graveyard, so the later steps of the entry must not read run->gyIndex. In the AI batch
 * simulation a Graveyard removal does nothing (AiSimSuppressesGraveyardMutations), so the cost is paid there without a move. */
static enum DuelActionResult BanishSelfFromGraveyard(const struct EffectRunCtx *run)
{
  if (!OwnerAtGraveyardIndex(run) || GraveyardBanishBlocked())
    return DUEL_ACTION_NO_TARGET;
  if (gAiSimInBatch)
    return DUEL_ACTION_OK;
  if (Duel_BanishGraveyardAtFixed(run->gyFixed, run->gyIndex) == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  NotePriorMoved(run, run->controller);
  return DUEL_ACTION_OK;
}

/* SK_DISCARD_SELF (HAND_IGNITION cost): the owning card is in the controller's hand (run->source is that hand zone, holding
 * the card). The active duelist's hand is the one row the guard reads (a hand card activates from its own hand). */
static u8 SourceInHand(const struct EffectRunCtx *run)
{
  struct DuelCard **handRow = gTurnHands[run->controller];
  u8 count = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;
  u8 i;

  if (run->source == NULL || run->source->id != run->cardId)
    return FALSE;
  for (i = 0; i < count; i++) {
    if (SixCardHand_ZoneAtHandRow(handRow, i) == run->source)
      return TRUE;
  }
  return FALSE;
}

/* The cost sends the card from the hand to the Graveyard through the discard path (as Duel_DiscardFromHand: the send is caused by
 * an effect), and notes it as LAST CARD. In the AI batch simulation the hand is not moved (as BanishSelfFromGraveyard). */
static enum DuelActionResult DiscardSelfFromHand(const struct EffectRunCtx *run)
{
  struct EffectLastCard snap;

  if (!SourceInHand(run))
    return DUEL_ACTION_NO_TARGET;
  if (gAiSimInBatch)
    return DUEL_ACTION_OK;
  EffectLastCard_Set(&snap, run->source->id, FixedOf(run->controller));
  EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_EFFECT);
  ClearZoneAndSendMonToGraveyard(run->source, run->controller);
  EffectEvent_SetSentToGyCause(0);
  NoteLastCard(run, &snap);
  NotePriorMoved(run, run->controller);
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

/* ---- destroy / return / banish (per duelist of who) --------------------------------- */

static enum DuelActionResult DestroyFor(u8 duelist, const struct EffectScriptStep *step,
                                        const struct EffectRunCtx *run)
{
  /* PG42 (Deck Destruction Virus): a hand destroy is the send of the matching hand cards to the Graveyard (count ALL). */
  if (step->a1 == EFFECT_ZONE_HAND) {
    if (step->a2 != EFFECT_COUNT_ALL)
      return DUEL_ACTION_INVALID;
    return DiscardAllFor(duelist, step, run);
  }
  if (step->a1 > EFFECT_ZONE_FIELD)
    return DUEL_ACTION_INVALID;
  return PickFieldAndAct(duelist, step->a1, SK_ACT_DESTROY, step, run);
}

/* SK_RETURN_TO_HAND: a1 = the zone, MONSTERS (the default) or SPELL_TRAP. The act is the same copy-to-hand for both
 * (Duel_ReturnMonsterZoneToOwnerHand takes any field zone). */
static enum DuelActionResult ReturnFor(u8 duelist, const struct EffectScriptStep *step,
                                       const struct EffectRunCtx *run)
{
  if (step->a1 > EFFECT_ZONE_SPELL_TRAP)
    return DUEL_ACTION_INVALID;
  return PickFieldAndAct(duelist, step->a1, SK_ACT_RETURN_TO_HAND, step, run);
}

/* Puts a card from turnDuelist's hand on top of its undrawn Deck, then shuffles the undrawn part. The Deck keeps its size: the
 * card takes the last drawn slot (cardsDrawn - 1), as the Trap Dustshoot return did. With no drawn slot to reuse, the card goes
 * in front of the undrawn cards. */
static void PutCardOnTopOfDeck(u8 turnDuelist, u16 cardId)
{
  u8 fixedDuelist = FixedOf(turnDuelist);
  struct DuelDeck *deck = &gDuelDecks[fixedDuelist];
  u8 size;
  u8 k;

  if (deck->cardsDrawn > 0) {
    deck->cardsDrawn--;
    deck->cards[deck->cardsDrawn] = cardId;
  } else {
    size = NumCardsInDeck(fixedDuelist);
    if (size >= 40)
      return;
    for (k = size; k > 0; k--)
      deck->cards[k] = deck->cards[k - 1];
    deck->cards[0] = cardId;
  }
  Duel_ShuffleDeckFromDrawn(turnDuelist);
}

/* PG26 (Monster Recovery): a monster of turnDuelist's field goes to the top of its Deck, as a hand card does (PutCardOnTopOfDeck
 * shuffles the undrawn part). The zone is cleared without a send, as a banish is. */
static enum DuelActionResult ReturnFieldZoneToDeck(struct DuelCard *zone, u8 turnDuelist)
{
  u16 cardId = zone->id;

  EffectEvent_ClearZoneNoSend(zone);
  PutCardOnTopOfDeck(turnDuelist, cardId);
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

/* PG26 SK_RETURN_TO_DECK zone MONSTERS (no pick here: the pick is PickOneField): the matching monsters of duelist, up to count. */
static enum DuelActionResult ReturnMonsterToDeckFor(u8 duelist, const struct EffectScriptStep *step,
                                                    const struct EffectRunCtx *run)
{
  return PickFieldAndAct(duelist, EFFECT_ZONE_MONSTERS, SK_ACT_RETURN_TO_DECK, step, run);
}

/* GB1 SK_RETURN_SELF_TO_DECK (the Gladiator Beast tag-out, a cost-free shuffle of the owning monster): the owning card goes to the top
 * of its controller's Deck and the undrawn part is shuffled (ReturnFieldZoneToDeck, the same path as the PG26 monster return). Not a send:
 * no Graveyard event. The same shuffle the legacy ShuffleSelfToDeck made, without its overwrite of the top card when no card is drawn. */
static enum DuelActionResult ReturnSelfToDeckOp(const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  if (!SourceOnField(run))
    return DUEL_ACTION_NO_TARGET;
  result = ReturnFieldZoneToDeck(run->source, run->controller);
  if (result == DUEL_ACTION_OK)
    NotePriorMoved(run, run->controller);
  return result;
}

/* SK_RETURN_TO_DECK (hand only): up to count matching cards of who's hand go to that duelist's Deck. Automatic choice: the
 * first matching card by column (no pick, no reveal). Gods are skipped. */
static enum DuelActionResult ReturnHandToDeckFor(u8 duelist, const struct EffectScriptStep *step,
                                                 const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  u16 cardId;
  u16 limit;
  u16 done = 0;
  u8 col;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;
  /* INF9 (Moray of Greed, exact): a cost-like return needs count matches in the hand, else nothing moves (as BanishFor). */
  if (step->s0 == EFFECT_STEP_EXACT && CountZonesFor(duelist, EFFECT_ZONE_HAND, step->filter, run, SK_FLAG_SKIP_GODS) < limit)
    return DUEL_ACTION_NO_TARGET;

  for (col = 0; col < ExpandedHand_MaxSlots() && done < limit; col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], col);
    if (zone == NULL || !SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
      continue;
    cardId = zone->id;
    EffectEvent_ClearZoneNoSend(zone);
    PutCardOnTopOfDeck(duelist, cardId);
    NotePriorMoved(run, duelist);
    done++;
  }
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

/* PG26 SK_BANISH zone HAND (Card of Sanctity): up to count matching cards of duelist's hand are banished (ALL for every match).
 * The banished card is recorded for the duelist here (RemovedFromPlay_PushFixed): a hand slot past the five row slots does not
 * map to a fixed duelist through the zone pointer. */
static enum DuelActionResult BanishHandFor(u8 duelist, const struct EffectScriptStep *step,
                                           const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  u16 limit;
  u16 done = 0;
  u8 col;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  for (col = 0; col < ExpandedHand_MaxSlots() && done < limit; col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], col);
    if (zone == NULL || zone->id == CARD_NONE || !SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
      continue;
    RemovedFromPlay_PushFixed(FixedOf(duelist), zone->id);
    EffectEvent_ClearZoneNoSend(zone);
    done++;
  }
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

/* DT3 (Trishula): SK_BANISH zone HAND with "random": one card of duelist's hand, chosen at random (Duel_PickRandomHandZone),
 * is banished. No card is picked, so the controller never sees the choice. An empty hand is NO_TARGET. */
static enum DuelActionResult BanishRandomHandFor(u8 duelist)
{
  struct DuelCard *zone;
  s8 col;

  col = Duel_PickRandomHandZone(duelist);
  if (col < 0)
    return DUEL_ACTION_NO_TARGET;
  zone = ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], (u8)col);
  if (zone == NULL || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  RemovedFromPlay_PushFixed(FixedOf(duelist), zone->id);
  EffectEvent_ClearZoneNoSend(zone);
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

static enum DuelActionResult BanishFor(u8 duelist, const struct EffectScriptStep *step,
                                       const struct EffectRunCtx *run)
{
  if (step->a1 == EFFECT_ZONE_HAND && (step->s0 & EFFECT_STEP_RANDOM))
    return BanishRandomHandFor(duelist);
  if (step->a1 == EFFECT_ZONE_HAND)
    return BanishHandFor(duelist, step, run);
  if (step->a1 != EFFECT_ZONE_GRAVEYARD && step->a1 > EFFECT_ZONE_FIELD)
    return DUEL_ACTION_INVALID;
  /* exact (a cost): all or nothing, so a short zone banishes none of them. */
  if (step->s0 == EFFECT_STEP_EXACT
      && CountZonesFor(duelist, step->a1, step->filter, run, SK_FLAG_SKIP_GODS) < step->a2)
    return DUEL_ACTION_NO_TARGET;
  if (step->a1 == EFFECT_ZONE_GRAVEYARD)
    return BanishGraveyardFor(duelist, step, run);
  return PickFieldAndAct(duelist, step->a1, SK_ACT_BANISH, step, run);
}

/* PG43 SK_PAY_OR_DESTROY_SELF (Imperial Order, ON_STANDBY): the controller pays s0 LP when its LP covers it (the payment shows
 * the LP change, as the legacy upkeep did); otherwise the owning card is destroyed and nothing is paid. Not optional. */
static enum DuelActionResult PayOrDestroySelfOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  enum DuelActionResult result;
  u8 duelist;

  if (step->a0 != EFFECT_WHO_SELF || step->s0 <= 0)
    return DUEL_ACTION_INVALID;

  duelist = WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller);
  if (gDuelLifePoints[FixedOf(duelist)] >= step->s0) {
    result = Duel_PayLpCost(duelist, -step->s0, TRUE);
    return result == DUEL_ACTION_DUEL_OVER ? result : DUEL_ACTION_OK;
  }
  if (run->source == NULL || run->source->id == CARD_NONE)
    return DUEL_ACTION_OK;
  result = Duel_DestroyZone(run->source, run->controller, FALSE);
  return result == DUEL_ACTION_DUEL_OVER ? result : DUEL_ACTION_OK;
}

/* DT9 SK_NO_EFFECT_DAMAGE_THIS_TURN (Cyber Kirin, IGNITION after SK_TRIBUTE this_card): the controller's effect damage is 0 for the
 * rest of the turn (effect_no_effect_damage.c, read by Duel_ChangeLp). Costs and battle damage are not effect damage (DT9). */
static enum DuelActionResult NoEffectDamageThisTurnOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 duelist;

  if (step->a0 != EFFECT_WHO_SELF)
    return DUEL_ACTION_INVALID;
  duelist = WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller);
  EffectNoEffectDamage_Set(FixedOf(duelist));
  return DUEL_ACTION_OK;
}

/* PG26 SK_SET_LP (Self-Destruct Button): every duelist of who loses all its LP (amount 0; who BOTH: the controller first). Both
 * are changed even when the first change ends the Duel, so neither keeps its LP. */
static enum DuelActionResult SetLpOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  enum DuelActionResult result;
  u8 n;
  u8 i;
  u8 over = FALSE;

  if (step->a0 > EFFECT_WHO_BOTH || step->s0 != 0)
    return DUEL_ACTION_INVALID;

  n = WhoCount(step->a0);
  for (i = 0; i < n; i++) {
    u8 duelist = WhoDuelistAt(step->a0, i, run->controller);
    s32 lp = (s32)gDuelLifePoints[FixedOf(duelist)];

    if (lp == 0)
      continue;
    result = Duel_ChangeLp(duelist, -lp, TRUE);
    if (result == DUEL_ACTION_DUEL_OVER)
      over = TRUE;
  }
  return over ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_OK;
}

/* PG33 SK_LEVEL_DELTA_HAND_TURN (Cost Down): the controller's hand Levels drop by a2 until the turn boundary. The state is per fixed
 * duelist (effect_hand_level_delta.c); the same reduction applies to the Tribute count, the hand Level and Necroshade. */
static enum DuelActionResult LevelDeltaHandTurnOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 duelist;

  if (step->a0 != EFFECT_WHO_SELF || step->a2 == 0 || step->s0 != 0)
    return DUEL_ACTION_INVALID;

  duelist = WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller);
  HandLevelDelta_SetForDuelist(FixedOf(duelist), step->a2);
  return DUEL_ACTION_OK;
}

/* ---- stages ------------------------------------------------------------------------- */

/* TRUE for a TEMP-like mode (the permanent scan clears it): TEMP, SELF_TEMP, and the TURN modes, which are TEMP stages
 * that the scan re-applies (effect_turn_stages.c). */
static u8 StageModeIsTemp(u8 mode)
{
  return mode == EFFECT_STAGE_TEMP || mode == EFFECT_STAGE_SELF_TEMP || mode == EFFECT_STAGE_TURN
      || mode == EFFECT_STAGE_SELF_TURN;
}

/* TRUE for the two TURN modes (until the End Phase). */
static u8 StageModeIsTurn(u8 mode)
{
  return mode == EFFECT_STAGE_TURN || mode == EFFECT_STAGE_SELF_TURN;
}

/* TRUE for the modes that change the owning card only (SELF_PERM, SELF_TEMP, SELF_TURN). */
static u8 StageModeIsSelf(u8 mode)
{
  return mode == EFFECT_STAGE_SELF_PERM || mode == EFFECT_STAGE_SELF_TEMP || mode == EFFECT_STAGE_SELF_TURN;
}

/* Changes zone's stages by delta in an EFFECT_STAGE_* mode. A TURN mode also records the change in the turn table. */
static void ApplyStages(struct DuelCard *zone, u8 mode, s32 delta)
{
  u8 temp = StageModeIsTemp(mode);

  if (StageModeIsTurn(mode) && delta != 0)
    EffectTurnStages_Add(zone, delta);
  for (; delta > 0; delta--) {
    if (temp)
      IncrementTempStage(zone);
    else
      IncrementPermStage(zone);
  }
  for (; delta < 0; delta++) {
    if (temp)
      DecrementTempStage(zone);
    else
      DecrementPermStage(zone);
  }
}

/* a1 = 0 perm / 1 temp on each monster of the duelist, up to count. flags: SK_FLAG_FACE_UP for the
 * default; 0 when the step carries EFFECT_STEP_FACE_DOWN (see StageFor / StageAnyFor). */
static enum DuelActionResult StageDuelist(u8 duelist, const struct EffectScriptStep *step,
                                          const struct EffectRunCtx *run, u8 flags)
{
  struct SkPick picks[SK_MAX_PICKS];
  struct DuelCard *zone;
  u16 limit;
  u16 done = 0;
  u8 n;
  u8 i;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  n = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
  for (i = 0; i < n && done < limit; i++) {
    zone = picks[i].zone;
    if (!SlotMatches(zone->id, zone, step->filter, run, flags))
      continue;
    ApplyStages(zone, step->a1, step->s0);
    done++;
  }

  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

static enum DuelActionResult StageFor(u8 duelist, const struct EffectScriptStep *step,
                                      const struct EffectRunCtx *run)
{
  return StageDuelist(duelist, step, run, SK_FLAG_FACE_UP);
}

static enum DuelActionResult StageAnyFor(u8 duelist, const struct EffectScriptStep *step,
                                         const struct EffectRunCtx *run)
{
  return StageDuelist(duelist, step, run, 0);
}

/* a1 = 2 perm / 3 temp on the owning card only. */
static enum DuelActionResult StageSelf(const struct EffectScriptStep *step,
                                       const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->source;

  if (zone == NULL)
    return DUEL_ACTION_NO_TARGET;
  /* PG31 (Wave-Motion Cannon, ON_STANDBY): a charged SPELL_IGNITION Spell's own permanent stages are its counter (one per own
   * Standby Phase, read by SK_CHANGE_LP "THIS_COUNTER"). A face-up copy that is not charged yet (placed from the hand) does not
   * count, as the legacy. Other Spell and Trap stages do nothing. */
  if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER) {
    if (step->a1 != EFFECT_STAGE_SELF_PERM || GetTypeGroup(zone->id) != TYPE_GROUP_SPELL
        || !Effect_SpellIgnitionCharged(zone))
      return DUEL_ACTION_NO_TARGET;
    ApplyStages(zone, step->a1, step->s0);
    return DUEL_ACTION_OK;
  }
  if (!SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_FACE_UP))
    return DUEL_ACTION_NO_TARGET;

  ApplyStages(zone, step->a1, step->s0);
  return DUEL_ACTION_OK;
}

/* SK_RETURN_TO_DECK "pick" (who OPP only, count 1, PG8): one matching card of the opponent's hand is chosen as in
 * ChooseOppHandCard (picker SELF or OPP) and goes to the top of its owner's Deck, which is then shuffled (PutCardOnTopOfDeck).
 * The generator refuses a filter with pick, so every card in the hand is a candidate (gods are skipped). */
/* INF9 (Moray of Greed): "pick" who SELF, zone HAND, exact count N (1..RETURN_HAND_PICK_MAX). The controller chooses N matching
 * cards of its own hand (the hand menu for the human; the AI takes the first matches by column, as the legacy). All N are chosen
 * before anything moves, so a cancel moves nothing. The chosen cards go to the top of the Deck in turn (PutCardOnTopOfDeck). */
#define RETURN_HAND_PICK_MAX 2

static enum DuelActionResult ReturnHandToDeckPickSelf(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                      u8 askPlayer)
{
  struct DuelCard *hand[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *chosen[RETURN_HAND_PICK_MAX];
  struct DuelCard *zone;
  u16 want = step->a2;
  u8 target = WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller);
  u8 done = 0;
  u8 handCount;
  u8 n;
  u8 i;
  u8 k;

  if (want == 0 || want > RETURN_HAND_PICK_MAX || step->s0 != EFFECT_STEP_EXACT)
    return DUEL_ACTION_INVALID;
  if (CountZonesFor(target, EFFECT_ZONE_HAND, step->filter, run, SK_FLAG_SKIP_GODS) < want)
    return DUEL_ACTION_NO_TARGET;

  while (done < want) {
    handCount = HandCandidates(target, hand);
    n = 0;
    for (i = 0; i < handCount; i++) {
      zone = hand[i];
      if (!SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
        continue;
      for (k = 0; k < done; k++) {
        if (chosen[k] == zone)
          break;
      }
      if (k == done)
        candidates[n++] = zone;
    }
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    if (askPlayer) {
      zone = EffectSkeleton_PlayerPickHandCard(candidates, n);
      if (zone == NULL)
        return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
    } else {
      zone = candidates[0];
    }
    chosen[done++] = zone;
  }

  for (i = 0; i < done; i++) {
    u16 cardId = chosen[i]->id;

    EffectEvent_ClearZoneNoSend(chosen[i]);
    PutCardOnTopOfDeck(target, cardId);
    NotePriorMoved(run, target);
  }
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

static enum DuelActionResult ReturnHandToDeckPick(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                  u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  u16 cardId;
  u8 target;
  u8 n = 0;
  u8 col;

  if (step->a0 == EFFECT_WHO_SELF && step->a1 == EFFECT_ZONE_HAND)
    return ReturnHandToDeckPickSelf(step, run, askPlayer);
  if (step->a0 != EFFECT_WHO_OPP)
    return DUEL_ACTION_INVALID;

  target = WhoDuelistAt(step->a0, 0, run->controller);
  for (col = 0; col < ExpandedHand_MaxSlots() && n < EFFECT_SKEL_PICK_MAX; col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[target], col);
    if (zone == NULL || zone->id == CARD_NONE || !SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS))
      continue;
    candidates[n++] = zone;
  }
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  zone = ChooseOppHandCard(step, run, target, askPlayer, candidates, n);
  if (zone == NULL)
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_NO_TARGET;

  cardId = zone->id;
  EffectEvent_ClearZoneNoSend(zone);
  PutCardOnTopOfDeck(target, cardId);
  NotePriorMoved(run, target);
  /* No result screen: the legacy The Forceful Sentry ends on UpdateAllDuelGfx, with no ShowExchangeOpponentHandResult. */
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

/* INF5 (SK_RETURN_TO_DECK zone GRAVEYARD, Pot of Avarice and Rinyan): the controller's own Graveyard. The pick takes exactly
 * count matches (1..RETURN_GY_PICK_MAX), each one a choice from the Graveyard menu for the human. The AI takes the least valuable
 * matches: the lowest ATK monster first, non-monsters after every monster (newest first on a tie). All choices are made before
 * anything moves, so a short pick (a cancel, or fewer matches) moves nothing. The chosen cards then go to the top of the Deck,
 * which is shuffled, from the top of the Graveyard down so the indices stay valid. */
#define RETURN_GY_PICK_MAX 5

static s16 AiLeastValuableGraveyardIndex(u8 fixedDuelist, u16 filter, const struct EffectRunCtx *run, const s16 *taken,
                                         u8 takenCount)
{
  u8 count = GraveyardExpand_GetCount(fixedDuelist);
  s16 best = -1;
  u16 bestKey = 0;
  u8 i;

  for (i = count; i > 0; i--) {
    u8 gyIndex = i - 1;
    u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, gyIndex);
    u16 key = 0xFFFF;
    u8 used = FALSE;
    u8 t;

    for (t = 0; t < takenCount; t++) {
      if (taken[t] == gyIndex)
        used = TRUE;
    }
    if (used || !SlotMatches(cardId, NULL, filter, run, 0))
      continue;
    if (GetTypeGroup(cardId) == TYPE_GROUP_MONSTER) {
      SetCardInfo(cardId);
      key = gCardInfo.atk;
    }
    if (best < 0 || key < bestKey) {
      best = gyIndex;
      bestKey = key;
    }
  }
  return best;
}

static enum DuelActionResult ReturnGraveyardToDeckPicked(const struct EffectScriptStep *step,
                                                         const struct EffectRunCtx *run, u8 askPlayer)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  u16 want = step->a2;
  s16 chosen[RETURN_GY_PICK_MAX];
  u16 done = 0;
  u8 n = 0;
  u8 i;
  u8 j;

  if (want == 0 || want > RETURN_GY_PICK_MAX)
    return DUEL_ACTION_INVALID;
  if (Necrovalley_BlocksGraveyardMove())
    return DUEL_ACTION_BLOCKED;
  if (CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, step->filter, run, 0) < want)
    return DUEL_ACTION_NO_TARGET;

  while (n < want) {
    s16 index = askPlayer ? PickGraveyardIndex(fixedDuelist, step->filter, run, TRUE, chosen, n)
                          : AiLeastValuableGraveyardIndex(fixedDuelist, step->filter, run, chosen, n);

    if (index < 0)
      break;
    chosen[n++] = index;
  }
  if (n < want)
    return DUEL_ACTION_NO_TARGET;

  /* Sort the chosen indices from the top down (insertion sort; at most RETURN_GY_PICK_MAX). */
  for (i = 1; i < n; i++) {
    s16 v = chosen[i];

    for (j = i; j > 0 && chosen[j - 1] < v; j--)
      chosen[j] = chosen[j - 1];
    chosen[j] = v;
  }

  for (i = 0; i < n; i++) {
    u16 cardId = GraveyardExpand_RemoveAtTurn(controller, (u8)chosen[i]);

    if (cardId == CARD_NONE)
      continue;
    PutCardOnTopOfDeck(controller, cardId);
    NotePriorMoved(run, controller);
    done++;
  }

  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return done == want ? DUEL_ACTION_OK : DUEL_ACTION_NO_TARGET;
}

/* ---- opt-in player pick ("pick": true) --------------------------------------------- */

/* Only a human controller, outside AI simulation. The turn does not matter: a Trap the human controls
 * that resolves on the AI's turn still asks the human. The pick helpers take fixed rows and the
 * controller's hand, so they read the same zones on either turn. */
static u8 ShouldAskPlayer(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 duelist = run->controller;

  if (!(step->a1 & EFFECT_STEP_PICK))
    return FALSE;
  /* PG21: a turn-player pick (Ectoplasmer's tribute) asks the player when the turn-ending duelist is the human, as the legacy
   * End Phase did; the AI's own turn-player tribute is automatic. */
  if (IsTurnPlayerWho(step->a0))
    duelist = WhoDuelistAt(step->a0, 0, run->controller);
  if (FixedOf(duelist) != DUEL_PLAYER)
    return FALSE;
  return !gHideEffectText;
}

/* INF10 (SK_SEARCH with "pick"; Evil HERO Adusted Gold): the controller chooses one matching card of its undrawn Deck. The human gets
 * the Deck menu (EffectSkeleton_PlayerPickDeckIndex); a cancel takes the first candidate, as SK_SEND_FROM_DECK. The AI takes the
 * first candidate. The prefer card (step->s0, a card id) is moved to the front of the candidates first, so the AI takes it when it
 * is in the Deck and the menu's cursor starts on it. The card then goes to the controller's hand (Duel_AddDeckCardToHand). */
static enum DuelActionResult SearchPickedFromDeck(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                  u8 askPlayer)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];
  u8 n;
  u8 i;
  s16 pick;
  u16 cardId;

  n = SendFromDeckMatches(fixedDuelist, step, run, NULL, 0, cands, EXPANDED_GRAVEYARD_CAPACITY);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;
  if (step->s0 != CARD_NONE) {
    for (i = 0; i < n; i++) {
      if (gDuelDecks[fixedDuelist].cards[cands[i]] == (u16)step->s0) {
        u8 first = cands[i];

        for (; i > 0; i--)
          cands[i] = cands[i - 1];
        cands[0] = first;
        break;
      }
    }
  }

  pick = askPlayer ? EffectSkeleton_PlayerPickDeckIndex(fixedDuelist, cands, n) : -1;
  if (pick < 0) {
    if (askPlayer && IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    pick = cands[0];
  }

  cardId = gDuelDecks[fixedDuelist].cards[(u8)pick];
  return Duel_AddDeckCardToHand(controller, cardId, TRUE);
}


/* PG25 (Tribute Doll): SK_SPECIAL_SUMMON "pick" from the controller's hand, count 1. The candidates are the hand cards that match
 * (SK_FLAG_SUMMONABLE). The human picks on the hand row (the summon is mandatory, so a cancel asks again); the AI takes the first
 * match by column. The summon is a Special Summon, face-up Attack Position. */
static enum DuelActionResult SpecialSummonPickHand(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone = NULL;
  struct DuelSummonOpts opts;
  enum DuelActionResult result;
  u8 askPlayer = ShouldAskPlayer(step, run);
  u8 summonTurn = WhoDuelistAt(step->a0, 0, run->controller);
  u8 fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, run->controller);
  u8 n = 0;
  s8 col;
  s8 pickedCol = -1;
  s8 cell;

  if (step->a2 != 1)
    return DUEL_ACTION_INVALID;
  for (col = 0; col < ExpandedHand_MaxSlots() && n < EFFECT_SKEL_PICK_MAX; col++) {
    struct DuelCard *handZone = ExpandedHand_ZoneAtHandRow(gTurnHands[fromTurn], col);

    if (handZone != NULL && handZone->id != CARD_NONE
        && SlotMatches(handZone->id, handZone, step->filter, run, SK_FLAG_SUMMONABLE))
      candidates[n++] = handZone;
  }
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  if (askPlayer) {
    while (zone == NULL && IsDuelOver() != TRUE)
      zone = EffectSkeleton_PlayerPickHandCard(candidates, n);
    if (zone == NULL)
      return DUEL_ACTION_DUEL_OVER;
  } else {
    zone = AiPickFromCandidates(candidates, n);
  }
  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    if (ExpandedHand_ZoneAtHandRow(gTurnHands[fromTurn], col) == zone) {
      pickedCol = col;
      break;
    }
  }
  if (pickedCol < 0)
    return DUEL_ACTION_NO_TARGET;

  cell = FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]);
  if (cell < 0)
    return DUEL_ACTION_NO_ZONE;
  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  result = Duel_SpecialSummonFromHandZoneFor(fromTurn, summonTurn, pickedCol, opts);
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  if (result != DUEL_ACTION_OK)
    return result;
  EffectSkeleton_NoteSummonedLast(run, summonTurn, cell);
  return DUEL_ACTION_OK;
}

/* INF3 (SK_SPECIAL_SUMMON "pick" from GRAVEYARD, count 1): the controller picks one matching monster of its Graveyard on the
 * Graveyard menu (PickGraveyardIndex); the AI takes the highest-ATK match. The card leaves the Graveyard and is summoned from it
 * (the automatic path's Graveyard branch). A failed summon puts it back on top. */
static s16 PickBestGraveyardMatch(u8 fixedDuelist, u16 filter, const struct EffectRunCtx *run)
{
  u8 count = GraveyardExpand_GetCount(fixedDuelist);
  s16 best = -1;
  u16 bestAtk = 0;
  u8 i;

  for (i = 0; i < count; i++) {
    u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, i);

    if (SlotMatches(cardId, NULL, filter, run, SK_FLAG_SUMMONABLE)
        && (best < 0 || gCardData_NEW[cardId].atk > bestAtk)) {
      best = (s16)i;
      bestAtk = gCardData_NEW[cardId].atk;
    }
  }
  return best;
}

/* INF24 (Colossal Fighter, SK_SPECIAL_SUMMON from GRAVEYARD, pick, count 1, from_who BOTH): one card from EITHER duelist's
 * Graveyard. The human gets the controller's Graveyard menu first and the opponent's second (a cancel moves on; cancelling both
 * summons nothing). The AI takes the highest-ATK match over both (the controller's own Graveyard wins a tie). */
static enum DuelActionResult SpecialSummonPickBothGraveyards(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 askPlayer = ShouldAskPlayer(step, run);
  u8 summonTurn = WhoDuelistAt(step->a0, 0, run->controller);
  u8 turnDuelist[2];
  u8 fromTurn = run->controller;
  u8 pass;
  s16 cell;
  s16 index = -1;
  u16 cardId;
  u16 bestAtk = 0;
  struct DuelSummonOpts opts;
  enum DuelActionResult result;

  if (!SummonBothGyPickOf(step))
    return DUEL_ACTION_INVALID;
  turnDuelist[0] = run->controller;
  turnDuelist[1] = OtherDuelist(run->controller);
  cell = FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]);
  if (cell < 0)
    return DUEL_ACTION_NO_ZONE;
  if (askPlayer) {
    for (pass = 0; pass < 2 && index < 0; pass++) {
      index = PickGraveyardIndex(FixedOf(turnDuelist[pass]), step->filter, run, TRUE, NULL, 0);
      if (index >= 0)
        fromTurn = turnDuelist[pass];
    }
  } else {
    for (pass = 0; pass < 2; pass++) {
      u8 fixedDuelist = FixedOf(turnDuelist[pass]);
      s16 best = PickBestGraveyardMatch(fixedDuelist, step->filter, run);
      u16 atk;

      if (best < 0)
        continue;
      atk = gCardData_NEW[GraveyardExpand_GetCardAt(fixedDuelist, (u8)best)].atk;
      if (index < 0 || atk > bestAtk) {
        index = best;
        bestAtk = atk;
        fromTurn = turnDuelist[pass];
      }
    }
  }
  if (index < 0)
    return DUEL_ACTION_NO_TARGET;
  cardId = GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index);
  if (cardId == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;
  result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);
  if (result != DUEL_ACTION_OK) {
    GraveyardExpand_PushTurn(fromTurn, cardId);
    return result;
  }
  EffectSkeleton_NoteSummonedLast(run, summonTurn, cell);
  return DUEL_ACTION_OK;
}

static enum DuelActionResult SpecialSummonPickGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 askPlayer;
  u8 summonTurn;
  u8 fromTurn;
  u8 fixedDuelist;
  s16 cell;
  s16 index;
  u16 cardId;
  struct DuelSummonOpts opts;
  enum DuelActionResult result;

  if (SummonFromWhoOf(step) == EFFECT_WHO_BOTH)
    return SpecialSummonPickBothGraveyards(step, run);
  askPlayer = ShouldAskPlayer(step, run);
  summonTurn = WhoDuelistAt(step->a0, 0, run->controller);
  fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, run->controller);
  fixedDuelist = FixedOf(fromTurn);

  if (step->a2 != 1)
    return DUEL_ACTION_INVALID;
  cell = FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]);
  if (cell < 0)
    return DUEL_ACTION_NO_ZONE;
  if (askPlayer)
    index = PickGraveyardIndex(fixedDuelist, step->filter, run, TRUE, NULL, 0);
  else
    index = PickBestGraveyardMatch(fixedDuelist, step->filter, run);
  if (index < 0)
    return DUEL_ACTION_NO_TARGET;
  cardId = GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index);
  if (cardId == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;
  result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);
  if (result != DUEL_ACTION_OK) {
    GraveyardExpand_PushTurn(fromTurn, cardId);
    return result;
  }
  EffectSkeleton_NoteSummonedLast(run, summonTurn, cell);
  return DUEL_ACTION_OK;
}

/* INF3 (SK_SPECIAL_SUMMON "pick" from DECK, count 1): the controller picks one matching undrawn Deck card on the Deck menu
 * (EffectSkeleton_PlayerPickDeckIndex; a cancel summons nothing); the AI takes the highest-ATK match. */
static enum DuelActionResult SpecialSummonPickDeck(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 askPlayer = ShouldAskPlayer(step, run);
  u8 summonTurn = WhoDuelistAt(step->a0, 0, run->controller);
  u8 fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, run->controller);
  u8 fixedDuelist = FixedOf(fromTurn);
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];
  u8 n;
  u8 i;
  s16 cell;
  s16 pick = -1;
  u16 cardId;
  struct DuelSummonOpts opts;
  enum DuelActionResult result;

  if (step->a2 != 1)
    return DUEL_ACTION_INVALID;
  cell = FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]);
  if (cell < 0)
    return DUEL_ACTION_NO_ZONE;
  n = SendFromDeckMatches(fixedDuelist, step, run, NULL, 0, cands, EXPANDED_GRAVEYARD_CAPACITY);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;
  if (askPlayer) {
    pick = EffectSkeleton_PlayerPickDeckIndex(fixedDuelist, cands, n);
    if (pick < 0)
      return DUEL_ACTION_NO_TARGET;
  } else {
    u16 bestAtk = 0;

    for (i = 0; i < n; i++) {
      u16 atk = gCardData_NEW[gDuelDecks[fixedDuelist].cards[cands[i]]].atk;

      if (pick < 0 || atk > bestAtk) {
        pick = (s16)cands[i];
        bestAtk = atk;
      }
    }
  }
  cardId = gDuelDecks[fixedDuelist].cards[(u8)pick];
  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.mode = SummonModeOf(step);
  result = Duel_SpecialSummonFromDeckFor(fromTurn, summonTurn, cardId, opts);
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  if (result != DUEL_ACTION_OK)
    return result;
  EffectSkeleton_NoteSummonedLast(run, summonTurn, cell);
  return DUEL_ACTION_OK;
}

/* Matching zones for one pick, duelist by duelist in who order, in the automatic path's order. */
static u8 CollectPickCandidates(u8 who, u8 zoneKind, u16 filter, u8 flags,
                                const struct EffectRunCtx *run, struct DuelCard **out)
{
  struct SkPick picks[SK_MAX_PICKS];
  u8 n = 0;
  u8 i;
  u8 j;
  u8 m;

  for (i = 0; i < WhoCount(who); i++) {
    m = BuildPicks(WhoDuelistAt(who, i, run->controller), zoneKind, picks);
    for (j = 0; j < m && n < EFFECT_SKEL_PICK_MAX; j++) {
      if (SlotMatches(picks[j].zone->id, picks[j].zone, filter, run, flags))
        out[n++] = picks[j].zone;
    }
  }
  return n;
}

/* Turn duelist (of who) whose field rows hold zone; falls back to the controller. */
static u8 OwnerOfZone(const struct DuelCard *zone, u8 who, u8 controller)
{
  u8 i;
  u8 col;
  u8 duelist;

  for (i = 0; i < WhoCount(who); i++) {
    duelist = WhoDuelistAt(who, i, controller);
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gTurnZones[MonsterRowOf(duelist)][col] == zone
          || gTurnZones[BackrowOf(duelist)][col] == zone)
        return duelist;
    }
  }
  return controller;
}

/* ---- pick steps without the cursor (AI, AI simulation) ------------------------------------- */

static enum DuelActionResult PickFieldAndActOne(u8 act, u8 zoneKind,
                                                const struct EffectScriptStep *step,
                                                const struct EffectRunCtx *run);

/* Binds the chosen monster to run->source. The binder is a Set spell until now: it turns face-up here
 * (Duel_ActivateContinuousZone) and stays on the field. Without a recorded binding the step has no target. */
static enum DuelActionResult BindChosenZone(const struct EffectScriptStep *step,
                                            const struct EffectRunCtx *run, struct DuelCard *target)
{
  if (run->source == NULL || !EffectBind_Record(run->source, target, EffectStep_RuleMask(step), step->a2))
    return DUEL_ACTION_NO_TARGET;
  if (!EffectZone_IsFaceUpForEffects(run->source))
    Duel_ActivateContinuousZone(run->source);
  return DUEL_ACTION_OK;
}

/* INF20 (EFFECT_BIND_NO_BINDER): the LAST CARD monster gets the rules as a monster lock until the turn boundary. No binder card is
 * needed, so a Spell that leaves the field (Instant Fusion) can bind. Noted as LAST CARD on success, as BindNotingLastCard. */
static enum DuelActionResult BindLastCardNoBinder(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                  struct DuelCard *zone)
{
  struct EffectLastCard snap;

  EffectLastCard_Set(&snap, zone->id, FixedOf(OwnerOfZone(zone, step->a0, run->controller)));
  /* The zone is kept: NoteLastCard replaces the run's LAST CARD, and a later "target": "LAST_CARD" End Phase record reads its zone. */
  snap.zone = zone;
  if (!EffectBind_RecordMonsterLock(zone, EffectStep_RuleMask(step), EFFECT_BIND_UNTIL_END_OF_TURN))
    return DUEL_ACTION_NO_TARGET;
  NoteLastCard(run, &snap);
  return DUEL_ACTION_OK;
}

/* The chosen zone gets the act: a field act on its owner (turn duelist), or the binding, or the equip. */
/* SK_BIND notes the bound monster as LAST CARD when the bind is recorded (PG18, Inferno Fire Blast: the LP loss is its original
 * ATK, read as LAST CARD ATK). Its base ATK and DEF are the card data, as for the other LAST CARD reads. */
static enum DuelActionResult BindNotingLastCard(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                struct DuelCard *zone)
{
  struct EffectLastCard snap;
  enum DuelActionResult result;

  EffectLastCard_Set(&snap, zone->id, FixedOf(OwnerOfZone(zone, step->a0, run->controller)));
  result = BindChosenZone(step, run, zone);
  if (result == DUEL_ACTION_OK)
    NoteLastCard(run, &snap);
  return result;
}

static enum DuelActionResult ActOnChosenZone(u8 act, const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run, struct DuelCard *zone)
{
  if (act == SK_ACT_SWAP_ATK_DEF) {
    /* PG29 (Weapon Change): the swap lasts until the End Phase of the controller's opponent (its next turn). */
    EffectAtkDefSwap_Mark(zone, FixedOf(run->controller) == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER);
    return DUEL_ACTION_OK;
  }
  if (act == SK_ACT_BIND)
    return BindNotingLastCard(step, run, zone);
  if (act == SK_ACT_MARK) {
    /* The Spell is a Set card until its pick is made: it turns face-up here and stays (as the binder does, BindChosenZone). */
    if (run->source == NULL)
      return DUEL_ACTION_NO_TARGET;
    EffectMarkTarget_Set(run->source, zone);
    if (!EffectZone_IsFaceUpForEffects(run->source))
      Duel_ActivateContinuousZone(run->source);
    return DUEL_ACTION_OK;
  }
  if (act == SK_ACT_EQUIP)
    return EffectSkeleton_EquipTarget(step, run, zone);
  /* PG21 / PG25: a tribute notes LAST CARD on the cursor path as well as the automatic one (the turn player, or EFFECT_TRIBUTE_NOTE_LAST). */
  if (act == SK_ACT_TRIBUTE && (IsTurnPlayerWho(step->a0) || (step->a1 & EFFECT_TRIBUTE_NOTE_LAST) != 0))
    return TributeNotingLastCard(OwnerOfZone(zone, step->a0, run->controller), zone, run);
  return ActOnFieldZoneNoting(act, OwnerOfZone(zone, step->a0, run->controller), zone, run);
}

static u8 WhoIncludesDuelist(u8 who, u8 duelist, u8 controller)
{
  if (who == EFFECT_WHO_SELF)
    return duelist == controller;
  if (who == EFFECT_WHO_OPP)
    return duelist != controller;
  return TRUE;
}

/* A pick step takes exactly one target. Without ownSideFirst the opponent of the controller is tried first,
 * then the controller (destroy, return, banish). With ownSideFirst the controller is tried first (a positive
 * stage boost). Each side is in the automatic order of BuildPicks (monsters by final ATK, spell / trap by
 * lowest column). who limits the sides. NULL when nothing matches. */
static struct DuelCard *AutoPickZone(u8 who, u8 zoneKind, u16 filter, u8 flags, u8 ownSideFirst,
                                     const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u8 pass;
  u8 duelist;
  u8 m;
  u8 j;

  for (pass = 0; pass < 2; pass++) {
    if (ownSideFirst)
      duelist = pass == 0 ? run->controller : OtherDuelist(run->controller);
    else
      duelist = pass == 0 ? OtherDuelist(run->controller) : run->controller;
    if (!WhoIncludesDuelist(who, duelist, run->controller))
      continue;
    m = BuildPicks(duelist, zoneKind, picks);
    for (j = 0; j < m; j++) {
      if (SlotMatches(picks[j].zone->id, picks[j].zone, filter, run, flags))
        return picks[j].zone;
    }
  }
  return NULL;
}

static enum DuelActionResult AutoPickFieldAndAct(u8 act, u8 zoneKind,
                                                 const struct EffectScriptStep *step,
                                                 const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  enum DuelActionResult result;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;

  /* SK_BIND may pick any monster, gods included (the legacy Nightmare Wheel target check); SK_EQUIP picks the equip
   * targets (SK_EQUIP_FLAGS); the other acts skip gods. */
  if (act == SK_ACT_BIND)
    zone = AutoPickZone(step->a0, zoneKind, step->filter, 0, FALSE, run);
  else if (act == SK_ACT_EQUIP)
    zone = AutoPickZone(step->a0, zoneKind, step->filter, SK_EQUIP_FLAGS, FALSE, run);
  else if (act == SK_ACT_MARK)
    /* PG32 (Mask of Dispel): the automatic choice takes the controller's own Spells first, as the legacy AI did. */
    zone = AutoPickZone(step->a0, zoneKind, step->filter, SK_FLAG_SKIP_GODS, TRUE, run);
  else
    zone = AutoPickZone(step->a0, zoneKind, step->filter, SK_FLAG_SKIP_GODS, FALSE, run);
  if (zone == NULL)
    return DUEL_ACTION_NO_TARGET;

  result = ActOnChosenZone(act, step, run, zone);
  if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return result;
}

static enum DuelActionResult AutoPickStage(const struct EffectScriptStep *step,
                                           const struct EffectRunCtx *run)
{
  struct DuelCard *zone;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;

  /* A positive boost goes to the controller's own monsters first; a negative one hits the opponent's first. */
  zone = AutoPickZone(step->a0, EFFECT_ZONE_MONSTERS, step->filter, SK_FLAG_FACE_UP, step->s0 > 0, run);
  if (zone == NULL)
    return DUEL_ACTION_NO_TARGET;

  ApplyStages(zone, step->a1, step->s0);
  return DUEL_ACTION_OK;
}

/* A field pick step: the cursor when the human is asked, else one automatic target. */
static enum DuelActionResult PickOneField(u8 act, u8 zoneKind, u8 askPlayer,
                                          const struct EffectScriptStep *step,
                                          const struct EffectRunCtx *run)
{
  if (askPlayer)
    return PickFieldAndActOne(act, zoneKind, step, run);
  return AutoPickFieldAndAct(act, zoneKind, step, run);
}

/* PG32 SK_LOCK_ZONES (Ground Collapse): two empty Main Monster Zones are chosen and recorded for run->source (effect_zone_lock.c).
 * The human picks the first with the cursor, then the second from the rest; the AI takes the first two (the same order). A cancelled
 * pick returns CANCELLED (the Spell then does not lock). */
static enum DuelActionResult LockZonesOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *rest[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *first;
  struct DuelCard *second;
  u8 n;
  u8 m;
  u8 i;

  (void)step;
  n = EffectZoneLock_CollectEmptyMonsterZones(candidates);
  if (n < 2)
    return DUEL_ACTION_NO_TARGET;

  if (askPlayer) {
    first = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (first == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
    m = 0;
    for (i = 0; i < n; i++) {
      if (candidates[i] != first)
        rest[m++] = candidates[i];
    }
    second = EffectSkeleton_PlayerPickZone(rest, m, run->source);
    if (second == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else {
    first = candidates[0];
    second = candidates[1];
  }
  if (run->source == NULL)
    return DUEL_ACTION_NO_TARGET;
  EffectZoneLock_Set(run->source, first, second);
  /* The Spell turns face-up here and stays: the lock holds while it is face-up (as the binder and the Mask do). */
  if (!EffectZone_IsFaceUpForEffects(run->source))
    Duel_ActivateContinuousZone(run->source);
  return DUEL_ACTION_OK;
}

/* PG32 SK_MARK_TARGET (Mask of Dispel): one face-up Spell on either side is marked for run->source (the cursor, or the automatic
 * choice). The filter excludes the Mask itself (exclude_self). */
static enum DuelActionResult MarkTargetOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 askPlayer)
{
  return PickOneField(SK_ACT_MARK, EFFECT_ZONE_SPELL_TRAP, askPlayer, step, run);
}

/* Destroy / return / banish the one field zone the player picks from the candidates of who. */
static enum DuelActionResult PickFieldAndActOne(u8 act, u8 zoneKind,
                                                const struct EffectScriptStep *step,
                                                const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  enum DuelActionResult result;
  u8 n;

  if (!WhoInRange(step->a0))
    return DUEL_ACTION_INVALID;

  if (act == SK_ACT_EQUIP)
    n = CollectPickCandidates(step->a0, zoneKind, step->filter, SK_EQUIP_FLAGS, run, candidates);
  else
    n = CollectPickCandidates(step->a0, zoneKind, step->filter,
                              act == SK_ACT_BIND ? 0 : SK_FLAG_SKIP_GODS, run, candidates);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
  if (zone == NULL)
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;

  result = ActOnChosenZone(act, step, run, zone);
  if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return result;
}

/* ---- SK_SWAP_ATK_DEF (PG29, Weapon Change) ------------------------------------------------------------------------------
 * The controller picks one of its monsters matching the filter (Warrior or Machine; any face, the legacy card's rule) and its
 * ATK and DEF are switched until the End Phase of the opponent. The pick is PickFieldAndActOne (the cursor, or the automatic
 * first candidate for the AI); the swap is ActOnChosenZone's SK_ACT_SWAP_ATK_DEF (effect_atk_def_swap.c). */
static u8 SwapAtkDefHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];

  if (step->a0 != EFFECT_WHO_SELF)
    return FALSE;
  return CollectPickCandidates(step->a0, EFFECT_ZONE_MONSTERS, step->filter, SK_FLAG_SKIP_GODS, run, candidates) > 0;
}

/* askPlayer: the human picks the monster with the cursor; otherwise the automatic target (effect_atk_def_swap.c). The step is the
 * masked copy, so the pick flag is read by the caller (RunStepBody) and passed in. */
static enum DuelActionResult SwapAtkDefOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 askPlayer)
{
  struct DuelCard *zone;
  enum DuelActionResult result;

  if (step->a0 != EFFECT_WHO_SELF)
    return DUEL_ACTION_INVALID;
  if (askPlayer)
    return PickFieldAndActOne(SK_ACT_SWAP_ATK_DEF, EFFECT_ZONE_MONSTERS, step, run);

  zone = EffectAtkDefSwap_AutoTarget(step->filter, run);
  if (zone == NULL)
    return DUEL_ACTION_NO_TARGET;
  result = ActOnChosenZone(SK_ACT_SWAP_ATK_DEF, step, run, zone);
  if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return result;
}

/* INF17 (Ace of Sword): SK_SELECT (pick, who, filter). The controller selects one face-up monster that Spells may target (the
 * legacy's Duel_SpellMayTargetMonsterZone, SK_FLAG_SPELL_TARGETABLE), and it is recorded as LAST CARD with its FINAL ATK (finalAtk),
 * with no action on it. The human uses the field cursor (a cancel is CANCELLED: the row stops, the Spell is still spent); the AI
 * takes the first candidate. */
#define SK_SELECT_FLAGS (SK_FLAG_FACE_UP | SK_FLAG_SPELL_TARGETABLE)

/* DT4 (Blowback Dragon): a1 of SK_SELECT is the zone. EFFECT_ZONE_MONSTERS (the INF17 pick) takes the face-up monsters Spells may
 * target. EFFECT_ZONE_FIELD takes any card of who, monster or Spell/Trap, face-up or not (the text's "target 1 card your opponent
 * controls"); a Trap or monster effect has no Spell-target rule, so no flags. Any other zone is refused. */
static u8 SelectZoneKind(const struct EffectScriptStep *step)
{
  return (u8)(step->a1 & EFFECT_STEP_A1_MASK);
}

static u8 SelectZoneOk(const struct EffectScriptStep *step)
{
  u8 zoneKind = SelectZoneKind(step);

  return zoneKind == EFFECT_ZONE_MONSTERS || zoneKind == EFFECT_ZONE_FIELD;
}

static u8 SelectFlags(const struct EffectScriptStep *step)
{
  return SelectZoneKind(step) == EFFECT_ZONE_FIELD ? 0 : SK_SELECT_FLAGS;
}

static u8 SelectLastHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];

  if (!WhoInRange(step->a0) || !SelectZoneOk(step))
    return FALSE;
  return CollectPickCandidates(step->a0, SelectZoneKind(step), step->filter, SelectFlags(step), run, candidates) > 0;
}

static enum DuelActionResult SelectLastOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  struct EffectLastCard snap;
  u8 n;

  if (!WhoInRange(step->a0) || !SelectZoneOk(step))
    return DUEL_ACTION_INVALID;
  n = CollectPickCandidates(step->a0, SelectZoneKind(step), step->filter, SelectFlags(step), run, candidates);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  if (askPlayer) {
    zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else {
    zone = candidates[0];
  }

  EffectLastCard_Set(&snap, zone->id, FixedOf(OwnerOfZone(zone, step->a0, run->controller)));
  snap.finalAtk = Duel_GetZoneFinalAtk(zone);
  snap.finalDef = Duel_GetZoneFinalDef(zone);
  /* DT4: the zone is kept, so SK_DESTROY "target": "LAST_CARD" can destroy the card while it stands there (DestroyLastCardTarget). */
  snap.zone = zone;
  NoteLastCard(run, &snap);
  return DUEL_ACTION_OK;
}

/* DT4 (Blowback Dragon, "destroy that target"): SK_DESTROY "target": "LAST_CARD" destroys the card the SK_SELECT pick recorded, if it
 * still stands in the zone it was picked from (the same card id). The owner's Graveyard takes it, as any destroy (ActOnFieldZoneNoting).
 * A card that has left the field, or changed zone, is NO_TARGET and the run goes on. */
static u8 LastCardZoneOwner(const struct DuelCard *zone, u8 *outDuelist)
{
  u8 i;
  u8 col;
  u8 duelist;

  for (i = 0; i < 2; i++) {
    duelist = i == 0 ? ACTIVE_DUELIST : INACTIVE_DUELIST;
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gTurnZones[MonsterRowOf(duelist)][col] == zone || gTurnZones[BackrowOf(duelist)][col] == zone) {
        *outDuelist = duelist;
        return TRUE;
      }
    }
  }
  return FALSE;
}

static enum DuelActionResult DestroyLastCardTarget(const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  enum DuelActionResult result;
  u8 duelist;

  if (run->last == NULL || run->last->cardId == CARD_NONE || run->last->zone == NULL)
    return DUEL_ACTION_NO_TARGET;
  zone = run->last->zone;
  if (zone->id != run->last->cardId || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  if (!LastCardZoneOwner(zone, &duelist))
    return DUEL_ACTION_NO_TARGET;

  result = ActOnFieldZoneNoting(SK_ACT_DESTROY, duelist, zone, run);
  if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return result;
}

/* DT4 (R - Righteous Justice): the count of SK_DESTROY "count": "FILTER_COUNT" is the controller's face-up monsters that match the
 * step's perFilter ("count_filter"), read once before the first pick. */
static u16 CountFilterMonsters(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u8 n;
  u8 i;
  u16 count = 0;

  n = BuildPicks(run->controller, EFFECT_ZONE_MONSTERS, picks);
  for (i = 0; i < n; i++) {
    if (SlotMatches(picks[i].zone->id, picks[i].zone, step->perFilter, run, SK_FLAG_FACE_UP))
      count++;
  }
  return count;
}

/* DT4 (R - Righteous Justice): one pick after another, up to the count (CountFilterMonsters). Each pick is PickOneField (the cursor for
 * the player, the AI's automatic first candidate, opponent's side first). The count is "equal to" the number of HEROs when that many
 * Spells or Traps stand; otherwise every one that stands is destroyed (the picks stop when no candidate is left). A cancel stops the
 * picks; the row is OK when at least one was destroyed. */
static enum DuelActionResult DestroyPickFilterCount(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                    u8 askPlayer)
{
  enum DuelActionResult result = DUEL_ACTION_NO_TARGET;
  u16 want;
  u16 done = 0;
  u16 i;

  want = CountFilterMonsters(step, run);
  if (want == 0)
    return DUEL_ACTION_NO_TARGET;
  for (i = 0; i < want; i++) {
    result = PickOneField(SK_ACT_DESTROY, (u8)(step->a1 & EFFECT_STEP_A1_MASK), askPlayer, step, run);
    if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    if (result != DUEL_ACTION_OK)
      break;
    done++;
  }
  if (done > 0)
    return DUEL_ACTION_OK;
  return result;
}

/* Turns one face-up monster of who, picked by the player, into the stage target. */
static enum DuelActionResult PickStageOne(const struct EffectScriptStep *step,
                                          const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  u8 n;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;

  n = CollectPickCandidates(step->a0, EFFECT_ZONE_MONSTERS, step->filter, SK_FLAG_FACE_UP,
                            run, candidates);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
  if (zone == NULL)
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;

  ApplyStages(zone, step->a1, step->s0);
  return DUEL_ACTION_OK;
}

/* Matching cards a duelist has in zoneKind (no ATK sort needed for counting). flags as SlotMatches. */
/* INF17 (Cocoon Party): the number of distinct names among the controller's Graveyard cards that match the filter. A card counts
 * when it matches and no earlier matching card in the Graveyard has the same name (Duel_CardsShareName, as Oil's distinct_names). */
static u16 CountDistinctNamesInGraveyard(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run)
{
  u8 fixedDuelist = FixedOf(turnDuelist);
  u8 n = GraveyardExpand_GetCount(fixedDuelist);
  u16 count = 0;
  u8 i;
  u8 j;

  for (i = 0; i < n; i++) {
    u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, i);
    u8 seen = FALSE;

    if (!SlotMatches(cardId, NULL, filter, run, 0))
      continue;
    for (j = 0; j < i && !seen; j++) {
      u16 earlier = GraveyardExpand_GetCardAt(fixedDuelist, j);

      if (SlotMatches(earlier, NULL, filter, run, 0) && Duel_CardsShareName(cardId, earlier))
        seen = TRUE;
    }
    if (!seen)
      count++;
  }
  return count;
}

static u16 CountZonesFor(u8 turnDuelist, u8 zoneKind, u16 filter, const struct EffectRunCtx *run,
                         u8 flags)
{
  u16 count = 0;
  u8 fixedDuelist;
  u8 n;
  u8 i;
  u8 col;
  struct DuelCard *zone;

  if (zoneKind == EFFECT_ZONE_HAND) {
    for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
      zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
      if (zone != NULL && SlotMatches(zone->id, zone, filter, run, flags))
        count++;
    }
    return count;
  }

  if (zoneKind == EFFECT_ZONE_GRAVEYARD) {
    fixedDuelist = FixedOf(turnDuelist);
    n = GraveyardExpand_GetCount(fixedDuelist);
    for (i = 0; i < n; i++) {
      if (SlotMatches(GraveyardExpand_GetCardAt(fixedDuelist, i), NULL, filter, run, flags))
        count++;
    }
    return count;
  }

  /* INF6: the controller's removed-from-play list (RemovedFromPlay_GetCount is 0 while the zone is off). */
  if (zoneKind == EFFECT_ZONE_BANISHED) {
    fixedDuelist = FixedOf(turnDuelist);
    n = RemovedFromPlay_GetCount(fixedDuelist);
    for (i = 0; i < n; i++) {
      if (SlotMatches(RemovedFromPlay_GetCardAt(fixedDuelist, i), NULL, filter, run, flags))
        count++;
    }
    return count;
  }

  /* DT7: the field zones match on the name-rule id (Duel_ZoneNameCardId), as the other field requirements do. */
  if (zoneKind == EFFECT_ZONE_MONSTERS || zoneKind == EFFECT_ZONE_FIELD) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      zone = gTurnZones[MonsterRowOf(turnDuelist)][col];
      if (SlotMatches(Duel_ZoneNameCardId(zone), zone, filter, run, flags))
        count++;
    }
  }
  if (zoneKind == EFFECT_ZONE_SPELL_TRAP || zoneKind == EFFECT_ZONE_FIELD) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      zone = gTurnZones[BackrowOf(turnDuelist)][col];
      if (SlotMatches(Duel_ZoneNameCardId(zone), zone, filter, run, flags))
        count++;
    }
  }
  return count;
}

/* Matching cards in a duelist's deck (FindDeckIndex's scan, counted). */
static u16 CountDeckFor(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run, u8 flags)
{
  u8 fixedDuelist = FixedOf(turnDuelist);
  u8 size = NumCardsInDeck(fixedDuelist);
  u16 count = 0;
  u8 i;

  for (i = gDuelDecks[fixedDuelist].cardsDrawn; i < size; i++) {
    if (SlotMatches(gDuelDecks[fixedDuelist].cards[i], NULL, filter, run, flags))
      count++;
  }
  return count;
}

/* ---- battle position (SK_CHANGE_POSITION) ------------------------------------------------ */

/* A field monster the position op may change, not a god, matching the filter:
 * ATTACK / DEFENSE / TOGGLE: face-up for effects, and (ATTACK / DEFENSE) not already in the asked position; TOGGLE takes every match.
 * FACE_DOWN_DEFENSE: face-up for effects, any position (it is set face-down in Defense).
 * FACE_UP_ATTACK / FACE_UP_DEFENSE: face-down for effects (a Set monster, not face-up for effects), flipped face-up.
 * step is RunStep's copy (a1 bare). */
static u8 PositionTargetMatches(const struct DuelCard *zone, const struct EffectScriptStep *step,
                                const struct EffectRunCtx *run)
{
  if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
    return FALSE;

  if (step->a1 == EFFECT_POS_FACE_UP_ATTACK || step->a1 == EFFECT_POS_FACE_UP_DEFENSE) {
    if (EffectZone_IsFaceUpForEffects(zone))
      return FALSE;
    return SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_SKIP_GODS);
  }
  if (!SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS))
    return FALSE;

  if (step->a1 == EFFECT_POS_TOGGLE || step->a1 == EFFECT_POS_FACE_DOWN_DEFENSE)
    return TRUE;
  if (step->a1 == EFFECT_POS_DEFENSE)
    return !zone->isDefending;
  return zone->isDefending ? TRUE : FALSE;
}

/* FACE_DOWN_DEFENSE: a face-up monster is turned into a Set (face-down Defense), the state InitMonsterZone gives a Set: isDefending
 * TRUE and FlipCardFaceDown (isFaceUp 0). The lock and the effect-used marks stay, as the legacy Book of Moon body left them. */
static void SetMonsterFaceDownDefense(struct DuelCard *zone)
{
  zone->isDefending = TRUE;
  FlipCardFaceDown(zone);
  Duel_NotifyMonsterZoneChanged(zone);
}

/* FACE_UP_ATTACK / FACE_UP_DEFENSE: a Set monster is turned face-up into that position. The order is the battle flip of a Set
 * defender (code_8043EF4_hooks.c, the attack flow): the ON_FLIP event (EffectEvent_EmitFlipped, wasSet read before the change),
 * then Aroma Jar and the flip deck search, then the field notify. A flip by an effect is an ON_FLIP like a battle flip. */
static void FlipSetMonsterFaceUp(struct DuelCard *zone, u8 defending)
{
  u8 wasSet = zone->isDefending != 0 && zone->isFaceUp == 0;

  zone->isDefending = defending ? TRUE : FALSE;
  zone->isFaceUp = TRUE;
  EffectEvent_EmitFlipped(zone, wasSet);
  TryAromaJarOnFaceUp(zone);
  Duel_NotifyMonsterZoneChanged(zone);
}

/* Sets one monster to the step's position (TOGGLE flips it) through the shared helper, Duel_SetMonsterBattlePosition, or
 * through the face-down / flip helpers above for the three new positions. */
static void SetTargetPosition(struct DuelCard *zone, u8 position)
{
  if (position == EFFECT_POS_TOGGLE)
    Duel_SetMonsterBattlePosition(zone, !zone->isDefending);
  else if (position == EFFECT_POS_FACE_DOWN_DEFENSE)
    SetMonsterFaceDownDefense(zone);
  else if (position == EFFECT_POS_FACE_UP_ATTACK || position == EFFECT_POS_FACE_UP_DEFENSE)
    FlipSetMonsterFaceUp(zone, position == EFFECT_POS_FACE_UP_DEFENSE);
  else
    Duel_SetMonsterBattlePosition(zone, position == EFFECT_POS_DEFENSE);
}

/* Matches over the duelists of who (the op's walk), for the gate. */
static u16 CountPositionTargetsForWho(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u16 total = 0;
  u8 i;
  u8 j;
  u8 m;

  for (i = 0; i < WhoCount(step->a0); i++) {
    m = BuildPicks(WhoDuelistAt(step->a0, i, run->controller), EFFECT_ZONE_MONSTERS, picks);
    for (j = 0; j < m; j++) {
      if (PositionTargetMatches(picks[j].zone, step, run))
        total++;
    }
  }
  return total;
}

/* The cursor's candidates for a pick: the matches over who, duelist by duelist (CollectPickCandidates' order). */
static u8 CollectPositionCandidates(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                    struct DuelCard **out)
{
  struct SkPick picks[SK_MAX_PICKS];
  u8 n = 0;
  u8 i;
  u8 j;
  u8 m;

  for (i = 0; i < WhoCount(step->a0); i++) {
    m = BuildPicks(WhoDuelistAt(step->a0, i, run->controller), EFFECT_ZONE_MONSTERS, picks);
    for (j = 0; j < m && n < EFFECT_SKEL_PICK_MAX; j++) {
      if (PositionTargetMatches(picks[j].zone, step, run))
        out[n++] = picks[j].zone;
    }
  }
  return n;
}

/* The automatic choice of a pick step (AI, AI simulation): the opponent's monsters first, then the controller's, each
 * by final ATK (AutoPickZone's default order). NULL when nothing matches. */
static struct DuelCard *AutoPositionZone(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u8 pass;
  u8 duelist;
  u8 m;
  u8 j;

  for (pass = 0; pass < 2; pass++) {
    duelist = pass == 0 ? OtherDuelist(run->controller) : run->controller;
    if (!WhoIncludesDuelist(step->a0, duelist, run->controller))
      continue;
    m = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
    for (j = 0; j < m; j++) {
      if (PositionTargetMatches(picks[j].zone, step, run))
        return picks[j].zone;
    }
  }
  return NULL;
}

/* One duelist of who, without a pick: the first count matches by ATK (highest first). */
static enum DuelActionResult ChangePositionFor(u8 duelist, const struct EffectScriptStep *step,
                                               const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u16 limit;
  u16 done = 0;
  u8 n;
  u8 i;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  n = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
  for (i = 0; i < n && done < limit; i++) {
    if (!PositionTargetMatches(picks[i].zone, step, run))
      continue;
    SetTargetPosition(picks[i].zone, step->a1);
    done++;
  }
  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

/* SK_CHANGE_POSITION. Changes what matches (refreshing the field once when something changed), or, with a pick, one
 * monster the cursor chooses (or the automatic choice). A step with nothing to change returns NO_TARGET and shows nothing. */
static enum DuelActionResult ChangePositionOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                              u8 askPlayer, u8 wantsPick)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  enum DuelActionResult result;
  u8 n;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;

  if (!wantsPick) {
    result = ForEachWho(step, run, ChangePositionFor);
  } else if (!askPlayer) {
    zone = AutoPositionZone(step, run);
    if (zone == NULL)
      return DUEL_ACTION_NO_TARGET;
    SetTargetPosition(zone, step->a1);
    result = DUEL_ACTION_OK;
  } else {
    n = CollectPositionCandidates(step, run, candidates);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
    SetTargetPosition(zone, step->a1);
    result = DUEL_ACTION_OK;
  }

  /* The simulation has no screen: the gfx update (a VBlank wait) is skipped there, as the permanent scan skips it. */
  if (result == DUEL_ACTION_OK) {
    Duel_RefreshMonsterStatOverlays();
    if (!gAiSimInBatch)
      UpdateDuelGfxExceptField();
  }
  return result;
}

/* ---- tokens (SK_TOKEN) ------------------------------------------------------------------- */

/* Summons up to a2 copies of the token (s0) to turn duelist's monster row in a1's position. Stops when the row has no
 * zone left. Locked, like the token summons of Scapegoat and Lekunga (lockMonster). Gfx is refreshed once. */
static enum DuelActionResult SummonTokensFor(u8 duelist, const struct EffectScriptStep *step)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(FALSE);
  enum DuelActionResult result = DUEL_ACTION_NO_ZONE;
  u16 tokenId = (u16)step->s0;
  u8 done = 0;
  u8 i;

  opts.mode = (step->a1 & ~(EFFECT_TOKEN_ALL_OR_NOTHING | EFFECT_TOKEN_READY)) == EFFECT_POS_DEFENSE
                  ? DUEL_SUMMON_SPECIAL_FACE_UP_DEF : DUEL_SUMMON_SPECIAL_FACE_UP_ATK;
  opts.lockMonster = TRUE;
  opts.markSpecialSummon = FALSE;
  if (step->a1 & EFFECT_TOKEN_READY) {
    opts.lockMonster = FALSE;
    opts.markSpecialSummon = TRUE;
  }

  /* DT6 all_or_nothing: the row must hold all a2 tokens, else none is summoned (the same test as TokenStepHasTarget). */
  if ((step->a1 & EFFECT_TOKEN_ALL_OR_NOTHING)
      && NumEmptyZonesInRow(gTurnZones[MonsterRowOf(duelist)]) < step->a2)
    return DUEL_ACTION_NO_ZONE;

  for (i = 0; i < step->a2; i++) {
    /* DT6: the later tokens of one batch are one Special Summon action (Soul Levy counts the first only). */
    EffectEvent_SetSummonBatchFollower(i > 0);
    result = Duel_SpecialSummonMonsterId(duelist, tokenId, opts);
    EffectEvent_SetSummonBatchFollower(FALSE);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result != DUEL_ACTION_OK)
      break;
    done++;
  }

  if (done == 0)
    return result;
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

/* SK_TOKEN gate: the token is not barred by Archlord Kristya, and who's monster row has a zone (a zone the step before
 * freed counts for the controller's row, monsterZoneFreed). */
static u8 TokenStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 monsterZoneFreed)
{
  u8 duelist;

  if (step->a0 > EFFECT_WHO_OPP)
    return FALSE;
  if (ArchlordKristya_BlocksSpecialSummon((u16)step->s0))
    return FALSE;

  duelist = WhoDuelistAt(step->a0, 0, run->controller);
  /* DT6 all_or_nothing: the row needs a2 empty zones (a zone the step before freed counts for SELF). */
  if (step->a1 & EFFECT_TOKEN_ALL_OR_NOTHING) {
    s32 empty = NumEmptyZonesInRow(gTurnZones[MonsterRowOf(duelist)]);

    if (monsterZoneFreed && step->a0 == EFFECT_WHO_SELF)
      empty++;
    return empty >= step->a2;
  }
  if (monsterZoneFreed && step->a0 == EFFECT_WHO_SELF)
    return TRUE;
  return FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(duelist)]) >= 0;
}

/* ---- dispatch ----------------------------------------------------------------------- */

/* Runs fn for each duelist of step->a0 (who). DUEL_OVER stops at once; OK wins over failures. */
static enum DuelActionResult ForEachWho(const struct EffectScriptStep *step,
                                        const struct EffectRunCtx *run, SkDuelistFn fn)
{
  enum DuelActionResult result;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  u8 who = step->a0;
  u8 anyOk = FALSE;
  u8 n;
  u8 i;

  if (!WhoInRange(who))
    return DUEL_ACTION_INVALID;

  n = WhoCount(who);
  for (i = 0; i < n; i++) {
    result = fn(WhoDuelistAt(who, i, run->controller), step, run);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result == DUEL_ACTION_OK)
      anyOk = TRUE;
    else
      lastErr = result;
  }

  return anyOk ? DUEL_ACTION_OK : lastErr;
}

static enum DuelActionResult StagePerCount(const struct EffectScriptStep *step,
                                           const struct EffectRunCtx *run)
{
  struct DuelCard *source = run->source;
  u16 total = 0;
  u8 n;
  u8 i;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;
  if (step->a1 == EFFECT_ZONE_DECK || step->a1 > EFFECT_ZONE_GRAVEYARD)
    return DUEL_ACTION_INVALID;
  if (source == NULL || source->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  n = WhoCount(step->a0);
  for (i = 0; i < n; i++) {
    total += CountZonesFor(WhoDuelistAt(step->a0, i, run->controller), step->a1, step->filter, run,
                           0);
  }
  if (total == 0)
    return DUEL_ACTION_NO_TARGET;

  ApplyStages(source, EFFECT_STAGE_TEMP, (s32)total * (s32)step->s0);
  return DUEL_ACTION_OK;
}

/* SK_CHANGE_LP_PER_COUNT: the matching cards in zone a1 over the duelists of count_who (a2), with the filter. Counting only. */
static u16 PerCountTotal(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 total = 0;
  u8 n = WhoCount(step->a2);
  u8 i;

  for (i = 0; i < n; i++)
    total += CountZonesFor(WhoDuelistAt(step->a2, i, run->controller), step->a1, step->filter, run, 0);
  return total;
}

/* SK_CHANGE_LP_PER_COUNT (a0 = who, SELF or OPP): the duelist of who loses (or gains) s0 LP per counted card. No counted
 * card is NO_TARGET. */
static enum DuelActionResult ChangeLpPerCount(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 total;

  if (step->a0 > EFFECT_WHO_OPP || step->a2 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;
  if (step->a1 == EFFECT_ZONE_DECK || step->a1 > EFFECT_ZONE_GRAVEYARD)
    return DUEL_ACTION_INVALID;

  total = PerCountTotal(step, run);
  if (total == 0)
    return DUEL_ACTION_NO_TARGET;
  return Duel_ChangeLp(WhoDuelistAt(step->a0, 0, run->controller), (s32)total * (s32)step->s0, TRUE);
}

/* SK_STAGE, after the mode is chosen. step is RunStep's copy (a1 bare, a0 may carry
 * EFFECT_STEP_FACE_DOWN). If any zone changed, the stat overlays are refreshed once.
 * Duel_RefreshMonsterStatOverlays is the same call the spell effects make; it returns early during
 * the AI batch simulation (gAiSimInBatch), so an AI-turn stage is safe. */
static enum DuelActionResult StageOp(struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                     u8 askPlayer, u8 wantsPick)
{
  u8 faceDown = (step->a0 & EFFECT_STEP_FACE_DOWN) != 0;
  enum DuelActionResult result;

  step->a0 &= EFFECT_STEP_A0_MASK;
  if (step->a1 > EFFECT_STAGE_SELF_TURN)
    return DUEL_ACTION_INVALID;

  if (StageModeIsSelf(step->a1)) {
    if (run->source == NULL)
      return DUEL_ACTION_NO_TARGET;
    result = StageSelf(step, run);
  } else if (askPlayer) {
    result = PickStageOne(step, run);
  } else if (wantsPick) {
    result = AutoPickStage(step, run);
  } else {
    result = ForEachWho(step, run, faceDown ? StageAnyFor : StageFor);
  }

  if (result == DUEL_ACTION_OK)
    Duel_RefreshMonsterStatOverlays();
  return result;
}

/* ---- delayed destroy (SK_DESTROY_AT_END_PHASE) ------------------------------------- */

/* The storage is by fixed row, so the record and the end-phase destroy live in
 * effect_skeleton_delayed.c. This wrapper only maps the turn duelist to its fixed side. */
static enum DuelActionResult RecordDelayedDestroyFor(u8 duelist,
                                                     const struct EffectScriptStep *step,
                                                     const struct EffectRunCtx *run)
{
  return EffectSkeleton_RecordDelayedDestroy(FixedOf(duelist), step->filter, run);
}

/* INF3 (SK_DESTROY_AT_END_PHASE "target": "LAST_CARD"): the monster LAST CARD is recorded for the End Phase, if it still stands in
 * the zone it was summoned to (the same card). No LAST CARD, or one that has left, is NO_TARGET. */
static enum DuelActionResult RecordDelayedDestroyLast(const struct EffectRunCtx *run)
{
  struct DuelCard *zone;

  if (run->last == NULL || run->last->cardId == CARD_NONE || run->last->zone == NULL)
    return DUEL_ACTION_NO_TARGET;
  zone = run->last->zone;
  if (zone->id != run->last->cardId)
    return DUEL_ACTION_NO_TARGET;
  return EffectSkeleton_RecordDelayedDestroyZone(zone) ? DUEL_ACTION_OK : DUEL_ACTION_NO_TARGET;
}

/* ---- Spell Counters (SK_ADD_COUNTER / SK_REMOVE_COUNTER) ---------------------------- */

/* Acts on the owning card only. Adding gives one perm stage per counter actually added (a max can
 * cap it); removing gives back the stages of each counter removed. Both refresh the stat overlays
 * once, as SK_STAGE does. */
static enum DuelActionResult AddCountersSelf(const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->source;
  u8 before;
  u8 added;

  if (zone == NULL || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  before = EffectCounters_Get(zone);
  EffectCounters_Add(zone, step->a2, step->a1);
  added = (u8)(EffectCounters_Get(zone) - before);
  if (added == 0)
    return DUEL_ACTION_NO_TARGET;

  ApplyStages(zone, EFFECT_STAGE_PERM, (s32)added * (s32)step->s0);
  Duel_RefreshMonsterStatOverlays();
  return DUEL_ACTION_OK;
}

static enum DuelActionResult RemoveCountersSelf(const struct EffectScriptStep *step,
                                                const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->source;

  if (zone == NULL || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  if (!EffectCounters_Remove(zone, step->a2))
    return DUEL_ACTION_NO_TARGET;

  ApplyStages(zone, EFFECT_STAGE_PERM, -((s32)step->a2 * (s32)step->s0));
  Duel_RefreshMonsterStatOverlays();
  return DUEL_ACTION_OK;
}

/* ---- "target": "ATTACKER" (TRAP_ON_ATTACK and TRAP_ON_DIRECT_DAMAGE_TAKEN entries) ------------ */

/* The monster that declared the attack, from the attack window's origin (gTrapEffectData, set by the attack call
 * sites before IsTrapTriggered). The origin row is turn-relative: the attacker is on the active duelist's monster
 * row. NULL when the origin is not that monster any more (the card id is checked too). A battle-damage trigger
 * (run->attackerFromEvent) names its monster itself, so the window origin is not read then. */
static u8 AtkScaleAttackerIsTarget(const struct DuelCard *zone, const struct EffectRunCtx *run);
static enum DuelActionResult AtkScaleAttacker(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

static struct DuelCard *AttackerZone(const struct EffectRunCtx *run)
{
  u8 row = gTrapEffectData.originRow;
  u8 col = gTrapEffectData.originCol;
  struct DuelCard *zone;

  if (run != NULL && run->attackerFromEvent) {
    zone = run->attacker;
    if (zone == NULL || zone->id == CARD_NONE)
      return NULL;
    return zone;
  }
  if (row != ACTIVE_DUELIST_MONSTER_ROW || col >= MAX_ZONES_IN_ROW)
    return NULL;
  zone = gTurnZones[row][col];
  if (zone == NULL || zone->id == CARD_NONE || zone->id != gTrapEffectData.originCardId)
    return NULL;
  return zone;
}

/* Gate for an attacker step: the attacker zone must hold a card the step can act on (gods are skipped by the
 * destroy / return / banish ops, as they are for field steps). Counts only. */
static u8 AttackerStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = AttackerZone(run);

  if (zone == NULL)
    return FALSE;
  switch (step->op) {
  case EFFECT_SCRIPT_SK_DESTROY:
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
  case EFFECT_SCRIPT_SK_BANISH:
    return SlotMatches(zone->id, zone, 0, run, SK_FLAG_SKIP_GODS);
  case EFFECT_SCRIPT_SK_STAGE:
    return TRUE;
  case EFFECT_SCRIPT_SK_ATK_SCALE:
    return AtkScaleAttackerIsTarget(zone, run);
  default:
    return FALSE;
  }
}

struct DuelCard *EffectSkeleton_AttackOriginZone(void)
{
  return AttackerZone(NULL);
}

/* Runs an attacker step (a0 has EFFECT_STEP_ATTACKER). The attacker is one monster, so there is no count and no pick.
 * Destroy, return and banish go through the same act as the field steps, owned by the active duelist (the attacker). */
static enum DuelActionResult AttackerStep(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = AttackerZone(run);
  enum DuelActionResult result;

  if (zone == NULL)
    return DUEL_ACTION_NO_TARGET;

  switch (step->op) {
  case EFFECT_SCRIPT_SK_DESTROY:
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
  case EFFECT_SCRIPT_SK_BANISH:
    if (!SlotMatches(zone->id, zone, 0, run, SK_FLAG_SKIP_GODS))
      return DUEL_ACTION_NO_TARGET;
    if (step->op == EFFECT_SCRIPT_SK_DESTROY)
      result = ActOnFieldZoneNoting(SK_ACT_DESTROY, ACTIVE_DUELIST, zone, run);
    else if (step->op == EFFECT_SCRIPT_SK_RETURN_TO_HAND)
      result = ActOnFieldZoneNoting(SK_ACT_RETURN_TO_HAND, ACTIVE_DUELIST, zone, run);
    else
      result = ActOnFieldZoneNoting(SK_ACT_BANISH, ACTIVE_DUELIST, zone, run);
    if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    return result;
  case EFFECT_SCRIPT_SK_STAGE:
    ApplyStages(zone, step->a1, step->s0);
    Duel_RefreshMonsterStatOverlays();
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_ATK_SCALE:
    return AtkScaleAttacker(step, run);
  default:
    return DUEL_ACTION_INVALID;
  }
}

/* The ATK scale helpers (defined in the ATK scale section below) that the stat delta op also uses. */
static u8 AtkScaleTargetMatches(const struct DuelCard *zone, const struct EffectScriptStep *step,
                                const struct EffectRunCtx *run);
static u16 CountAtkScaleTargetsForWho(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

/* ---- stat delta (SK_STAT_DELTA) ---------------------------------------------------------- */

/* this_card: the source, when it is a face-up monster on the field (a monster cell). NULL otherwise. Counts only. */
static struct DuelCard *StatDeltaSourceMonster(const struct EffectRunCtx *run)
{
  struct DuelCard *source = run->source;

  if (source == NULL || source->id == CARD_NONE || source->id != run->cardId)
    return NULL;
  if (GetTypeGroup(source->id) != TYPE_GROUP_MONSTER || !SourceOnField(run))
    return NULL;
  if (!EffectZone_IsFaceUpForEffects(source) || !EffectStatDelta_IsMonsterCell(source))
    return NULL;
  return source;
}

/* The amount of one change: s0, times the count of the PER zone (SCAN only, counted when the scan runs). PER_FACE_UP counts
 * face-up cards only. */
/* PG37 (Maju Garzett): the sum of the printed (original) ATK of the monsters the Tribute Summon paid (the tribute record). */
static s32 TributeSummonOriginalAtkSum(void)
{
  s32 sum = 0;
  u8 i;

  for (i = 0; i < TRIBUTE_SUMMON_RECORD_MAX; i++) {
    u16 cardId = TributeSummonRecord_CardId(i);

    if (cardId != CARD_NONE && cardId < NUM_TOTAL_CARDS)
      sum += (s32)gCardData_NEW[cardId].atk;
  }
  return sum;
}

/* B3: the source's controller's LP gap below its opponent (opponent LP minus its own), 0 when the controller is not lower. */
static s32 LpGapBelowOpponent(const struct EffectRunCtx *run)
{
  u8 controller = run->source != NULL ? GetDuelistForZone(run->source) : 0xFF;
  u8 opponent;

  if (controller > DUEL_OPPONENT)
    return 0;
  opponent = controller == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;
  if (gDuelLifePoints[controller] >= gDuelLifePoints[opponent])
    return 0;
  return (s32)gDuelLifePoints[opponent] - (s32)gDuelLifePoints[controller];
}

/* DT2 (Terra Firma): the amount is the LAST CARD's final ATK (a2 EFFECT_STAT_DELTA_AMOUNT_LAST_CARD, both bits together). */
static u8 StatDeltaIsLastCardAmount(const struct EffectScriptStep *step)
{
  return (step->a2 & EFFECT_STAT_DELTA_AMOUNT_LAST_CARD) == EFFECT_STAT_DELTA_AMOUNT_LAST_CARD;
}

/* DT2 (Great Tornado): a2 0x02 without PER and PICK is the HALF_CURRENT amount (each monster loses half its own final stat). */
static u8 StatDeltaIsHalfCurrent(const struct EffectScriptStep *step)
{
  return (step->a1 & EFFECT_STAT_DELTA_PER) == 0 && (step->a2 & EFFECT_STAT_DELTA_PICK) == 0
      && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_HALF_CURRENT) != 0 && !StatDeltaIsLastCardAmount(step);
}

static s32 StatDeltaTotal(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  s32 total = step->s0;
  u16 count = 0;
  u8 who = step->a2 & EFFECT_STAT_DELTA_PER_WHO_MASK;
  u8 zone = (step->a2 >> EFFECT_STAT_DELTA_PER_ZONE_SHIFT) & 0x07;
  u8 flags = (step->a2 & EFFECT_STAT_DELTA_PER_FACE_UP) ? SK_FLAG_FACE_UP : 0;
  u8 n;
  u8 i;

  /* PG37 (Maju Garzett): set_to the tribute ATK sum is a change of the source: the sum minus its printed ATK. */
  if ((step->a2 & EFFECT_STAT_DELTA_SET_TO) && (step->a2 & EFFECT_STAT_DELTA_TRIBUTE_SUM)) {
    if (run->source == NULL || run->source->id >= NUM_TOTAL_CARDS)
      return 0;
    return TributeSummonOriginalAtkSum() - (s32)gCardData_NEW[run->source->id].atk;
  }

  /* INF3: "per" (SCAN) counts with the step's perFilter (the per filter; 0 = any). Its a2 bits are the per who, zone and
   * face-up flag, so the amount bits below (DIE, PRIOR, LP_DIFF) are not read with PER. */
  if (step->a1 & EFFECT_STAT_DELTA_PER) {
    n = WhoCount(who);
    for (i = 0; i < n; i++)
      count += CountZonesFor(WhoDuelistAt(who, i, run->controller), zone, step->perFilter, run, flags);
    return total * (s32)count;
  }

  /* DT2 (Terra Firma): "amount": {"from": "LAST_CARD", "stat": "ATK"}: s0 times the tributed monster's final ATK (0 with no LAST CARD). */
  if (StatDeltaIsLastCardAmount(step)) {
    if (run->last == NULL || !run->last->isMonster)
      return 0;
    return total * (s32)run->last->finalAtk;
  }
  /* PG21: "amount": {"from": "DIE"} (a2 EFFECT_STAT_DELTA_AMOUNT_DIE): s0 (sign * mul) times the run's die result. */
  if (step->a2 & EFFECT_STAT_DELTA_AMOUNT_DIE)
    return (run->die == NULL) ? 0 : total * (s32)*run->die;
  /* PG42 (Guardian Eatos): "amount": {"from": "PRIOR"} (a2 EFFECT_STAT_DELTA_AMOUNT_PRIOR, not with SET_TO): s0 (sign * mul) times
   * the cards the run's latest card-acting step moved. */
  if ((step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR) && !(step->a2 & EFFECT_STAT_DELTA_SET_TO))
    return (run->prior == NULL) ? 0 : total * (s32)run->prior->count;
  /* B3 (Air Neos, "amount": {"from": "LP_DIFF"}): the LP the source's controller is short of its opponent (0 when not lower). */
  if (step->a2 & EFFECT_STAT_DELTA_AMOUNT_LP_DIFF)
    return total * (s32)LpGapBelowOpponent(run);
  /* INF13 (Overflowing Treasure, "amount": {"from": "HAND_COUNT"}): s0 (sign * mul) times the cards in the hand of both duelists. */
  if (step->a2 & EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT) {
    n = WhoCount(EFFECT_WHO_BOTH);
    for (i = 0; i < n; i++)
      count += CountZonesFor(WhoDuelistAt(EFFECT_WHO_BOTH, i, run->controller), EFFECT_ZONE_HAND, 0, run, 0);
    return total * (s32)count;
  }
  return total;
}

/* The printed Level of a monster card (card data); 0 for a card without one. */
static s32 StatDeltaLevelOf(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE || zone->id >= NUM_TOTAL_CARDS)
    return 0;
  return gCardData_NEW[zone->id].level;
}

/* Stores one change on zone: SCAN into the scan arrays, LASTING ATK into the ATK scale store and LASTING DEF into its own,
 * UNTIL_EOT into the End Phase store (effect_stat_delta.c).
 * PER_LEVEL multiplies the amount by the zone's own Level first. */
/* B2: a2 bit 0x08 is UNTIL_OPP_TURN_END unless the step counts with PER (its bits 2-4 are then the zone). */
static u8 StatDeltaUntilOppEnd(const struct EffectScriptStep *step)
{
  /* INF13: a2 bit 0x08 is PICK_ANY_FACE with PICK, so it is UNTIL_OPP_END only without PICK. */
  return (step->a1 & EFFECT_STAT_DELTA_PER) == 0 && (step->a2 & EFFECT_STAT_DELTA_PICK) == 0
      && (step->a2 & EFFECT_STAT_DELTA_UNTIL_OPP_END) != 0;
}

static void StatDeltaApplyTo(struct DuelCard *zone, const struct EffectScriptStep *step, s32 total)
{
  u8 stat = step->a1 & EFFECT_STAT_DELTA_STAT_MASK;
  s32 atk;
  s32 def;

  if (step->a1 & EFFECT_STAT_DELTA_PER_LEVEL)
    total *= StatDeltaLevelOf(zone);
  atk = (stat & EFFECT_STAT_DELTA_ATK) ? total : 0;
  def = (stat & EFFECT_STAT_DELTA_DEF) ? total : 0;
  /* DT2 (Great Tornado): each monster's own final ATK / DEF is halved (rounded down), a LASTING change (validated in StatDeltaOp). */
  if (StatDeltaIsHalfCurrent(step)) {
    atk = (stat & EFFECT_STAT_DELTA_ATK) ? -(s32)(Duel_GetZoneFinalAtk(zone) / 2) : 0;
    def = (stat & EFFECT_STAT_DELTA_DEF) ? -(s32)(Duel_GetZoneFinalDef(zone) / 2) : 0;
    EffectAtkScale_AddDelta(zone, atk);
    EffectStatDelta_AddLastingDef(zone, def);
    return;
  }

  if (StatDeltaUntilOppEnd(step)) {
    EffectStatDelta_AddOppEnd(zone, atk, def);
  } else if (step->a1 & EFFECT_STAT_DELTA_UNTIL_EOT) {
    EffectStatDelta_AddEot(zone, atk, def);
  } else if (step->a1 & EFFECT_STAT_DELTA_LASTING) {
    EffectAtkScale_AddDelta(zone, atk);
    EffectStatDelta_AddLastingDef(zone, def);
  } else {
    EffectStatDelta_AddScan(zone, atk, def);
  }
}

/* PG24 "set_to" (Arsenal Bug, SCAN, this_card): the change that makes the printed ATK / DEF (card data) become s0. The SCAN store
 * then adds it on every scan, so the monster reads s0 until other changes (stages, LASTING and UNTIL_EOT deltas) apply on top. */
static void StatDeltaSetTo(struct DuelCard *zone, const struct EffectScriptStep *step)
{
  u8 stat = step->a1 & EFFECT_STAT_DELTA_STAT_MASK;
  s32 atk = 0;
  s32 def = 0;

  if (zone == NULL || zone->id >= NUM_TOTAL_CARDS)
    return;
  /* The printed stats are the card data (gCardData_NEW, custom ids included), as StatCopyOriginalAtk reads them. */
  if (stat & EFFECT_STAT_DELTA_ATK)
    atk = (s32)step->s0 - (s32)gCardData_NEW[zone->id].atk;
  if (stat & EFFECT_STAT_DELTA_DEF)
    def = (s32)step->s0 - (s32)gCardData_NEW[zone->id].def;
  EffectStatDelta_AddScan(zone, atk, def);
}

/* The face-up monsters of one duelist that match the step's filter get the change. Returns how many matched. */
static u16 StatDeltaForDuelist(u8 duelist, const struct EffectScriptStep *step, const struct EffectRunCtx *run, s32 total)
{
  struct SkPick picks[SK_MAX_PICKS];
  u16 matched = 0;
  u8 n;
  u8 i;

  n = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
  for (i = 0; i < n; i++) {
    if (!AtkScaleTargetMatches(picks[i].zone, step, run))
      continue;
    StatDeltaApplyTo(picks[i].zone, step, total);
    matched++;
  }
  return matched;
}

/* The monster an EQUIPPED step changes: the target of the source Equip Spell's active link (dynamic_equip.c), when it is a
 * face-up monster on the field. NULL otherwise (no link, or a face-down target). */
static struct DuelCard *StatDeltaEquippedTarget(const struct EffectRunCtx *run)
{
  struct DuelCard *target;

  if (!SourceOnField(run))
    return NULL;
  target = DynamicEquip_TargetOfSpellZone(run->source);
  if (target == NULL || GetTypeGroup(target->id) != TYPE_GROUP_MONSTER)
    return NULL;
  if (!EffectZone_IsFaceUpForEffects(target) || !EffectStatDelta_IsMonsterCell(target))
    return NULL;
  return target;
}

/* B1 SK_STAT_DELTA "pick" (a2 EFFECT_STAT_DELTA_PICK; a1 bit 0x80 is UNTIL_EOT here, not a pick): the human is asked by the cursor. */
static u8 StatDeltaAskPlayer(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 duelist = run->controller;

  if (!(step->a2 & EFFECT_STAT_DELTA_PICK))
    return FALSE;
  if (IsTurnPlayerWho(step->a0))
    duelist = WhoDuelistAt(step->a0, 0, run->controller);
  if (FixedOf(duelist) != DUEL_PLAYER)
    return FALSE;
  return !gHideEffectText;
}

/* B1 pick candidates: face-up monsters, not gods; a Spell's pick also skips the monsters UNTARGETABLE_BY_SPELLS (the legacy Spell check). */
static u8 StatDeltaPickFlags(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 flags = SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS;

  /* INF13 (Overflowing Treasure): PICK_ANY_FACE drops the face-up test (a face-down monster may be the pick). */
  if (step != NULL && (step->a2 & EFFECT_STAT_DELTA_PICK) && (step->a2 & EFFECT_STAT_DELTA_PICK_ANY_FACE))
    flags &= (u8)~SK_FLAG_FACE_UP;
  if (run->cardId != CARD_NONE && GetTypeGroup(run->cardId) == TYPE_GROUP_SPELL)
    flags |= SK_FLAG_SPELL_TARGETABLE;
  return flags;
}

/* INF9 (Cybernetic Magician, SET_TO pick): the AI's choice is the highest final ATK over BOTH sides, the opponent's row first on a
 * tie, as the legacy AiPickTarget (the AutoPickZone order would take the opponent's highest even when the AI's own monster is higher).
 * The candidates are the same as the player's pick (StatDeltaPickFlags, the filter). */
static struct DuelCard *StatDeltaSetToAiPick(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  struct DuelCard *best = NULL;
  u16 bestAtk = 0;
  u8 pass;
  u8 duelist;
  u8 m;
  u8 j;

  /* The opponent's row first (pass 0), so a tie keeps the opponent's monster, as the legacy row loop did. */
  for (pass = 0; pass < 2; pass++) {
    duelist = pass == 0 ? OtherDuelist(run->controller) : run->controller;
    if (!WhoIncludesDuelist(step->a0, duelist, run->controller))
      continue;
    m = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
    for (j = 0; j < m; j++) {
      if (!SlotMatches(picks[j].zone->id, picks[j].zone, step->filter, run, StatDeltaPickFlags(step, run)))
        continue;
      if (best == NULL || picks[j].atk > bestAtk) {
        best = picks[j].zone;
        bestAtk = picks[j].atk;
      }
      break;
    }
  }
  return best;
}

/* B1 SK_STAT_DELTA "pick": one face-up monster of who that matches the filter. The human picks with the cursor (a cancel or no
 * candidate as PickFieldAndActOne); the AI takes the automatic choice (AutoPickZone). The zone goes out through outZone. */
static enum DuelActionResult StatDeltaPickOne(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                              u8 askPlayer, struct DuelCard **outZone)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  u8 n;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;
  if (askPlayer) {
    n = CollectPickCandidates(step->a0, EFFECT_ZONE_MONSTERS, step->filter, StatDeltaPickFlags(step, run), run, candidates);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else if (step->a2 & EFFECT_STAT_DELTA_SET_TO) {
    zone = StatDeltaSetToAiPick(step, run);
    if (zone == NULL)
      return DUEL_ACTION_NO_TARGET;
  } else {
    zone = AutoPickZone(step->a0, EFFECT_ZONE_MONSTERS, step->filter, StatDeltaPickFlags(step, run), FALSE, run);
    if (zone == NULL)
      return DUEL_ACTION_NO_TARGET;
  }
  *outZone = zone;
  return DUEL_ACTION_OK;
}

/* SK_STAT_DELTA (layout: effect_skeleton.h). A SCAN step always passes (it re-runs in every permanent scan, so an empty
 * target is simply a zero delta). A LASTING step with no matching monster is NO_TARGET. Refreshes the stat overlays once; the
 * gfx only for LASTING (a SCAN runs inside the permanent scan, which updates the gfx itself). */
static enum DuelActionResult StatDeltaOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 stat = step->a1 & EFFECT_STAT_DELTA_STAT_MASK;
  u8 lasting = (step->a1 & EFFECT_STAT_DELTA_LASTING) != 0;
  u8 untilEot = (step->a1 & EFFECT_STAT_DELTA_UNTIL_EOT) != 0;
  u8 untilOpp = StatDeltaUntilOppEnd(step);
  u8 oneShot = lasting || untilEot || untilOpp;
  u8 thisCard = (step->a1 & EFFECT_STAT_DELTA_THIS_CARD) != 0;
  u8 perCount = (step->a1 & EFFECT_STAT_DELTA_PER) != 0;
  u8 perLevel = (step->a1 & EFFECT_STAT_DELTA_PER_LEVEL) != 0;
  u8 equipped = (step->a1 & EFFECT_STAT_DELTA_EQUIPPED) != 0;
  /* INF3: PICK and TO_ZERO share a2 bits 0x04 and 0x02 with the PER zone and who (2-4 and 0-1). Read them only without PER,
   * or a per BOTH (who 2 = TO_ZERO bit) or a SPELL_TRAP per (zone 1 << 2 = PICK bit) is refused as a pick. */
  u8 pick = !perCount && (step->a2 & EFFECT_STAT_DELTA_PICK) != 0;
  u8 toZero = !perCount && pick && (step->a2 & EFFECT_STAT_DELTA_TO_ZERO) != 0 && !StatDeltaIsLastCardAmount(step);
  u8 perWho = step->a2 & EFFECT_STAT_DELTA_PER_WHO_MASK;
  u8 perZone = (step->a2 >> EFFECT_STAT_DELTA_PER_ZONE_SHIFT) & 0x07;
  s32 total;
  u16 matched = 0;
  u8 i;
  struct DuelCard *zone;

  if (stat == 0 || step->s0 == 0 || step->s0 < -EFFECT_STAT_DELTA_AMOUNT_MAX || step->s0 > EFFECT_STAT_DELTA_AMOUNT_MAX)
    return DUEL_ACTION_INVALID;
  /* a2 bit 0x01 is TRIBUTE_SUM with SET_TO and AMOUNT_PRIOR without it: PRIOR never takes SET_TO or DIE. INF18: with PER the bit is
   * the per who OPP (PER_WHO_MASK bit 0), so the PRIOR tests are read only without PER (as INF6 did for LP_DIFF). */
  if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR) && ((step->a2 & EFFECT_STAT_DELTA_SET_TO)
      || (step->a2 & EFFECT_STAT_DELTA_AMOUNT_DIE)))
    return DUEL_ACTION_INVALID;
  if (lasting && untilEot)
    return DUEL_ACTION_INVALID;
  /* DT2: the LAST CARD amount is a one-shot change of the source only, with no other amount form, pick, SET_TO or PER. */
  /* DT2 HALF_CURRENT: LASTING only, on the matched monsters (who and filter), no other amount form. */
  if (StatDeltaIsHalfCurrent(step)
      && (!lasting || untilEot || untilOpp || thisCard || equipped || perLevel || perCount
          || (step->a2 & (EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_AMOUNT_DIE | EFFECT_STAT_DELTA_AMOUNT_PRIOR
                          | EFFECT_STAT_DELTA_AMOUNT_LP_DIFF | EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT
                          | EFFECT_STAT_DELTA_UNTIL_OPP_END))))
    return DUEL_ACTION_INVALID;
  if (StatDeltaIsLastCardAmount(step)
      && (perCount || !oneShot || !thisCard || pick || equipped || perLevel || stat != EFFECT_STAT_DELTA_ATK
          || (step->a2 & (EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_AMOUNT_DIE | EFFECT_STAT_DELTA_AMOUNT_LP_DIFF
                          | EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT | EFFECT_STAT_DELTA_UNTIL_OPP_END))))
    return DUEL_ACTION_INVALID;
  /* UNTIL_OPP_TURN_END (B2): this_card only, a plain amount, not with the other one-shot or pick forms. */
  if (untilOpp && (!thisCard || lasting || untilEot || equipped || perLevel || (step->a2 & EFFECT_STAT_DELTA_SET_TO)
                   || (step->a2 & EFFECT_STAT_DELTA_PICK) || (step->a2 & EFFECT_STAT_DELTA_AMOUNT_DIE)
                   || (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR))))
    return DUEL_ACTION_INVALID;
  if (perCount && oneShot)
    return DUEL_ACTION_INVALID;
  /* B3 LP_DIFF: SCAN on the source only, with no other amount form, zone or pick. */
  /* INF6: a2 bit 0x10 is also the PER zone bits of GRAVEYARD (5 << 2) and BANISHED (6 << 2); only a non-PER step is an LP_DIFF amount. */
  if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_LP_DIFF) && (!thisCard || oneShot || perLevel || equipped
      || (step->a2 & (EFFECT_STAT_DELTA_PICK | EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_AMOUNT_DIE | EFFECT_STAT_DELTA_AMOUNT_PRIOR))))
    return DUEL_ACTION_INVALID;
  /* INF6: BANISHED is a per zone too (the removed-from-play lists, read by CountZonesFor). */
  if (perCount && (perWho > EFFECT_WHO_BOTH || (perZone > EFFECT_ZONE_GRAVEYARD && perZone != EFFECT_ZONE_BANISHED)
                   || perZone == EFFECT_ZONE_DECK))
    return DUEL_ACTION_INVALID;
  if (thisCard && step->a0 != EFFECT_WHO_SELF)
    return DUEL_ACTION_INVALID;
  if (!thisCard && !equipped && step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;
  /* PER_LEVEL is SCAN only and exclusive with PER and THIS_CARD; EQUIPPED is SCAN only and exclusive with THIS_CARD. */
  if (perLevel && (perCount || thisCard || oneShot))
    return DUEL_ACTION_INVALID;
  if (equipped && (oneShot || thisCard))
    return DUEL_ACTION_INVALID;
  /* INF13: a2 bit 0x20 without PER is AMOUNT_HAND_COUNT (PER_FACE_UP is read only with PER): PICK, one-shot UNTIL_EOT, ATK or DEF,
   * a plain mul amount (no other amount form, no SET_TO, TO_ZERO, PER, THIS_CARD or EQUIPPED). */
  if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT)
      && (!pick || !untilEot || lasting || thisCard || equipped || perLevel
          || (step->a2 & (EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_AMOUNT_DIE | EFFECT_STAT_DELTA_AMOUNT_PRIOR
                          | EFFECT_STAT_DELTA_AMOUNT_LP_DIFF | EFFECT_STAT_DELTA_TO_ZERO))))
    return DUEL_ACTION_INVALID;
  /* B1 pick: one-shot modes on a chosen monster; TO_ZERO is ATK only and needs the pick. */
  if (pick && (!oneShot || thisCard || equipped || perCount || perLevel))
    return DUEL_ACTION_INVALID;
  if (toZero && (!pick || stat != EFFECT_STAT_DELTA_ATK))
    return DUEL_ACTION_INVALID;
  /* INF9: set_to with pick is a one-shot UNTIL_EOT change of ATK on the chosen monster (the change is N minus its final ATK). */
  if (pick && (step->a2 & EFFECT_STAT_DELTA_SET_TO) && (!untilEot || lasting || stat != EFFECT_STAT_DELTA_ATK || thisCard))
    return DUEL_ACTION_INVALID;

  total = StatDeltaTotal(step, run);
  if ((step->a2 & EFFECT_STAT_DELTA_AMOUNT_DIE) && total == 0)
    return DUEL_ACTION_NO_TARGET;
  if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR) && !(step->a2 & EFFECT_STAT_DELTA_SET_TO) && total == 0
      && !StatDeltaIsLastCardAmount(step))
    return DUEL_ACTION_NO_TARGET;
  if (StatDeltaIsLastCardAmount(step) && total == 0)
    return DUEL_ACTION_NO_TARGET;
  if (pick) {
    /* B1: one chosen monster. TO_ZERO makes its ATK 0: the change is minus its current final ATK. The choice is kept for a later
     * "target": "PICKED" step (run->picked). A cancel or no candidate ends the step as the other picks do. */
    struct DuelCard *picked = NULL;
    enum DuelActionResult pickResult = StatDeltaPickOne(step, run, StatDeltaAskPlayer(step, run), &picked);

    if (pickResult != DUEL_ACTION_OK)
      return pickResult;
    if (toZero)
      total = -(s32)Duel_GetZoneFinalAtk(picked);
    else if (pick && (step->a2 & EFFECT_STAT_DELTA_SET_TO))
      total = (s32)step->s0 - (s32)Duel_GetZoneFinalAtk(picked);
    StatDeltaApplyTo(picked, step, total);
    if (run->picked != NULL)
      *run->picked = picked;
    matched = 1;
  } else if (equipped) {
    zone = StatDeltaEquippedTarget(run);
    if (zone != NULL) {
      StatDeltaApplyTo(zone, step, total);
      matched = 1;
    }
  } else if (thisCard) {
    zone = StatDeltaSourceMonster(run);
    if (zone != NULL) {
      if ((step->a2 & EFFECT_STAT_DELTA_SET_TO) && !(step->a2 & EFFECT_STAT_DELTA_TRIBUTE_SUM))
        StatDeltaSetTo(zone, step);
      else
        StatDeltaApplyTo(zone, step, total);
      matched = 1;
    }
  } else {
    for (i = 0; i < WhoCount(step->a0); i++)
      matched += StatDeltaForDuelist(WhoDuelistAt(step->a0, i, run->controller), step, run, total);
  }

  Duel_RefreshMonsterStatOverlays();
  if (oneShot && !gAiSimInBatch)
    UpdateDuelGfxExceptField();
  if (oneShot && matched == 0)
    return DUEL_ACTION_NO_TARGET;
  return DUEL_ACTION_OK;
}

/* Gate of SK_STAT_DELTA. SCAN always passes. LASTING and UNTIL_EOT need a face-up monster to change: the source (this_card) or a
 * match of who. */
static u8 StatDeltaStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];

  if (!(step->a1 & (EFFECT_STAT_DELTA_LASTING | EFFECT_STAT_DELTA_UNTIL_EOT)) && !StatDeltaUntilOppEnd(step))
    return TRUE;
  /* B1 pick: the same candidates the pick offers (face-up, not gods), counted without opening the cursor. */
  if ((step->a2 & EFFECT_STAT_DELTA_PICK) != 0) {
    if (step->a0 > EFFECT_WHO_BOTH)
      return FALSE;
    return CollectPickCandidates(step->a0, EFFECT_ZONE_MONSTERS, step->filter, StatDeltaPickFlags(step, run), run, candidates) > 0;
  }
  if (step->a1 & EFFECT_STAT_DELTA_THIS_CARD)
    return StatDeltaSourceMonster(run) != NULL;
  if (step->a0 > EFFECT_WHO_BOTH)
    return FALSE;
  return CountAtkScaleTargetsForWho(step, run) > 0;
}

/* ---- stat copy (SK_STAT_COPY) ------------------------------------------------------------- */

/* Pick candidates of the copy modes: face-up monsters, not gods (the targeting every skeleton pick uses). */
#define STAT_COPY_PICK_FLAGS (SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS)

/* The printed (original) ATK / DEF of a monster: the card data, not its final stats. */
static s32 StatCopyOriginalAtk(const struct DuelCard *zone)
{
  return gCardData_NEW[zone->id].atk;
}

static s32 StatCopyOriginalDef(const struct DuelCard *zone)
{
  return gCardData_NEW[zone->id].def;
}

/* Face-up monsters of who that match the filter, in the automatic order (the first is the AI's choice). */
static u8 StatCopyCandidates(u8 who, u16 filter, const struct EffectRunCtx *run, struct DuelCard **out)
{
  return CollectPickCandidates(who, EFFECT_ZONE_MONSTERS, filter, STAT_COPY_PICK_FLAGS, run, out);
}

/* Drops zone from candidates (keeps the order). Returns the new count. */
static u8 StatCopyWithout(struct DuelCard **candidates, u8 n, const struct DuelCard *zone)
{
  u8 i;
  u8 out = 0;

  for (i = 0; i < n; i++) {
    if (candidates[i] != zone)
      candidates[out++] = candidates[i];
  }
  return out;
}

/* The player picks by cursor here (the same condition as ShouldAskPlayer: a human controller, outside the AI). */
static u8 StatCopyAsksPlayer(const struct EffectRunCtx *run)
{
  if (FixedOf(run->controller) != DUEL_PLAYER)
    return FALSE;
  return !gHideEffectText;
}

/* Refreshes the stat overlays after a copy (the gfx only outside the AI batch simulation). */
static void StatCopyRefresh(void)
{
  Duel_RefreshMonsterStatOverlays();
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
}

/* A cancelled pick: the duel ended under it, or the player backed out. */
static enum DuelActionResult StatCopyCancelled(void)
{
  return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
}

/* SWAP_ORIGINAL_ATK_DEF: every face-up monster of who that matches the filter. Each gets UNTIL_EOT changes that make its ATK
 * the original DEF and its DEF the original ATK. Each change depends only on that monster's originals, so the set is taken
 * as it stands at resolution (a monster summoned later is not in it). */
static enum DuelActionResult StatCopySwapAll(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 i;
  u16 matched = 0;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;

  for (i = 0; i < WhoCount(step->a0); i++) {
    struct SkPick picks[SK_MAX_PICKS];
    u8 n = BuildPicks(WhoDuelistAt(step->a0, i, run->controller), EFFECT_ZONE_MONSTERS, picks);
    u8 j;

    for (j = 0; j < n; j++) {
      struct DuelCard *zone = picks[j].zone;
      s32 origAtk;
      s32 origDef;

      if (!AtkScaleTargetMatches(zone, step, run))
        continue;
      origAtk = StatCopyOriginalAtk(zone);
      origDef = StatCopyOriginalDef(zone);
      EffectStatDelta_AddEot(zone, origDef - origAtk, origAtk - origDef);
      matched++;
    }
  }

  if (matched == 0)
    return DUEL_ACTION_NO_TARGET;
  StatCopyRefresh();
  return DUEL_ACTION_OK;
}

/* SWAP_ORIGINAL_ATK_PICKED: pick A (one of your face-up monsters that matches the filter), then B (one face-up monster of the
 * opponent). A's ATK becomes B's original ATK and B's becomes A's, through UNTIL_EOT changes. The filter applies to A only. */
static enum DuelActionResult StatCopySwapPicked(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidatesA[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *candidatesB[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *a;
  struct DuelCard *b;
  u8 nA;
  u8 nB;
  u8 askPlayer = StatCopyAsksPlayer(run);
  s32 origA;
  s32 origB;

  nA = CollectPickCandidates(EFFECT_WHO_SELF, EFFECT_ZONE_MONSTERS, step->filter, STAT_COPY_PICK_FLAGS, run, candidatesA);
  nB = CollectPickCandidates(EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, 0, STAT_COPY_PICK_FLAGS, run, candidatesB);
  if (nA == 0 || nB == 0)
    return DUEL_ACTION_NO_TARGET;

  if (askPlayer)
    a = EffectSkeleton_PlayerPickZone(candidatesA, nA, run->source);
  else
    a = candidatesA[0];
  if (a == NULL)
    return StatCopyCancelled();

  if (askPlayer)
    b = EffectSkeleton_PlayerPickZone(candidatesB, nB, run->source);
  else
    b = candidatesB[0];
  if (b == NULL)
    return StatCopyCancelled();

  origA = StatCopyOriginalAtk(a);
  origB = StatCopyOriginalAtk(b);
  EffectStatDelta_AddEot(a, origB - origA, 0);
  EffectStatDelta_AddEot(b, origA - origB, 0);
  StatCopyRefresh();
  return DUEL_ACTION_OK;
}

/* HALVE_AND_GIVE: pick X, then Y (another face-up monster, either side). X loses floor(current ATK / 2) and Y gains that
 * amount, through UNTIL_EOT changes. The first pick is the one halved (the activator orders the picks). The AI halves the
 * opponent's first monster and gives the amount to its own first monster (or, failing that, the next one). */
static enum DuelActionResult StatCopyHalveAndGive(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *rest[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *x;
  struct DuelCard *y;
  u8 n;
  u8 nRest;
  u8 i;
  u8 askPlayer = StatCopyAsksPlayer(run);
  u16 lost;

  n = StatCopyCandidates(EFFECT_WHO_BOTH, step->filter, run, candidates);
  if (n < 2)
    return DUEL_ACTION_NO_TARGET;

  if (askPlayer) {
    /* The cursor starts on the first candidate: the controller's own monsters come first (the same set as BOTH). */
    struct DuelCard *own[EFFECT_SKEL_PICK_MAX];
    struct DuelCard *opp[EFFECT_SKEL_PICK_MAX];
    u8 nOwn = StatCopyCandidates(EFFECT_WHO_SELF, step->filter, run, own);
    u8 nOpp = StatCopyCandidates(EFFECT_WHO_OPP, step->filter, run, opp);

    for (i = 0; i < nOwn; i++)
      candidates[i] = own[i];
    for (i = 0; i < nOpp; i++)
      candidates[nOwn + i] = opp[i];
    x = EffectSkeleton_PlayerPickZoneOwnFirst(candidates, n, run->source);
    if (x == NULL)
      return StatCopyCancelled();
    for (i = 0; i < n; i++)
      rest[i] = candidates[i];
    nRest = StatCopyWithout(rest, n, x);
    y = EffectSkeleton_PlayerPickZone(rest, nRest, run->source);
    if (y == NULL)
      return StatCopyCancelled();
  } else {
    struct DuelCard *opp[EFFECT_SKEL_PICK_MAX];
    struct DuelCard *own[EFFECT_SKEL_PICK_MAX];
    u8 nOpp = StatCopyCandidates(EFFECT_WHO_OPP, step->filter, run, opp);
    u8 nOwn = StatCopyCandidates(EFFECT_WHO_SELF, step->filter, run, own);

    x = nOpp > 0 ? opp[0] : candidates[0];
    y = NULL;
    for (i = 0; i < nOwn && y == NULL; i++) {
      if (own[i] != x)
        y = own[i];
    }
    for (i = 0; i < n && y == NULL; i++) {
      if (candidates[i] != x)
        y = candidates[i];
    }
    if (y == NULL)
      return DUEL_ACTION_NO_TARGET;
  }

  lost = (u16)(Duel_GetZoneFinalAtk(x) / 2);
  if (lost > 0) {
    EffectStatDelta_AddEot(x, -(s32)lost, 0);
    EffectStatDelta_AddEot(y, (s32)lost, 0);
  }
  StatCopyRefresh();
  return DUEL_ACTION_OK;
}

/* TO_SELF: the source monster takes the original ATK and DEF of one face-up opponent monster that the player picks (the
 * AI takes the first one). LASTING, so it stays with the monster until the monster leaves its cell. The change is the
 * difference from the source's own originals, so the final stats equal the target's originals. */
static enum DuelActionResult StatCopyToSelf(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *self;
  struct DuelCard *target;
  u8 n;
  u8 askPlayer = StatCopyAsksPlayer(run);

  self = StatDeltaSourceMonster(run);
  if (self == NULL)
    return DUEL_ACTION_NO_TARGET;
  n = StatCopyCandidates(EFFECT_WHO_OPP, step->filter, run, candidates);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  if (askPlayer)
    target = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
  else
    target = candidates[0];
  if (target == NULL)
    return StatCopyCancelled();

  EffectAtkScale_AddDelta(self, StatCopyOriginalAtk(target) - StatCopyOriginalAtk(self));
  EffectStatDelta_AddLastingDef(self, StatCopyOriginalDef(target) - StatCopyOriginalDef(self));
  StatCopyRefresh();
  return DUEL_ACTION_OK;
}

/* SK_STAT_COPY (layout: effect_skeleton.h). Each mode picks its own monsters (see the functions above). */
static enum DuelActionResult StatCopyOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  switch (step->a1) {
  case EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_DEF:
    return StatCopySwapAll(step, run);
  case EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_PICKED:
    return StatCopySwapPicked(step, run);
  case EFFECT_STAT_COPY_HALVE_AND_GIVE:
    return StatCopyHalveAndGive(step, run);
  case EFFECT_STAT_COPY_TO_SELF:
    return StatCopyToSelf(step, run);
  default:
    return DUEL_ACTION_INVALID;
  }
}

/* Gate of SK_STAT_COPY: the row fires only when every pick of its mode has a candidate. */
static u8 StatCopyStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];

  switch (step->a1) {
  case EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_DEF:
    return step->a0 <= EFFECT_WHO_BOTH && CountAtkScaleTargetsForWho(step, run) > 0;
  case EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_PICKED:
    return CollectPickCandidates(EFFECT_WHO_SELF, EFFECT_ZONE_MONSTERS, step->filter, STAT_COPY_PICK_FLAGS, run,
                                 candidates) > 0
           && CollectPickCandidates(EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, 0, STAT_COPY_PICK_FLAGS, run, candidates) > 0;
  case EFFECT_STAT_COPY_HALVE_AND_GIVE:
    return StatCopyCandidates(EFFECT_WHO_BOTH, step->filter, run, candidates) >= 2;
  case EFFECT_STAT_COPY_TO_SELF:
    return StatDeltaSourceMonster(run) != NULL && StatCopyCandidates(EFFECT_WHO_OPP, step->filter, run, candidates) > 0;
  default:
    return FALSE;
  }
}

/* ---- "target": "EVENT" (ON_OPP_SUMMON entries) -------------------------------------- */

/* The monster the event names (run->eventZone), while it still holds the card the event named. NULL otherwise, so a
 * second copy of the trigger finds nothing once the first has destroyed or moved the monster. */
static struct DuelCard *EventZone(const struct EffectRunCtx *run)
{
  struct DuelCard *zone;

  if (run == NULL || run->eventZone == NULL)
    return NULL;
  zone = run->eventZone;
  if (zone->id == CARD_NONE || zone->id != run->eventCardId)
    return NULL;
  return zone;
}

/* Gate and run share this: the event monster matches the step's filter (and, for destroy / return / banish, is not a god). */
static u8 EventStepMatches(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 flags)
{
  struct DuelCard *zone = EventZone(run);

  if (zone == NULL)
    return FALSE;
  return SlotMatches(zone->id, zone, step->filter, run, flags);
}

/* ON_BATTLED (PG23): the event card left the field in the battle, so it is the top Graveyard entry of its owner (the send the
 * battle just made, as ON_BATTLE_DESTROYS). Returns its Graveyard index, or -1. Only for an ON_BATTLED run whose event zone is NULL. */
static s16 BattledEventCardGraveyardIndex(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixedDuelist;
  u8 count;

  if (run == NULL || !run->eventBattled || run->eventZone != NULL || run->eventCardId == CARD_NONE)
    return -1;
  if (!IsValidTurnDuelist(run->eventDuelist))
    return -1;
  fixedDuelist = FixedOf(run->eventDuelist);
  count = GraveyardExpand_GetCount(fixedDuelist);
  if (count == 0 || GraveyardExpand_GetCardAt(fixedDuelist, count - 1) != run->eventCardId)
    return -1;
  if (!SlotMatches(run->eventCardId, NULL, step->filter, run, SK_FLAG_SKIP_GODS))
    return -1;
  return (s16)(count - 1);
}

/* SK_BANISH "target": "EVENT" with the event card in its Graveyard (ON_BATTLED after a battle destroyed it): banished from there. */
static enum DuelActionResult BanishBattledEventCardFromGraveyard(const struct EffectScriptStep *step,
                                                                  const struct EffectRunCtx *run)
{
  s16 index = BattledEventCardGraveyardIndex(step, run);
  struct EffectLastCard snap;
  u8 fixedDuelist;

  if (index < 0 || GraveyardBanishBlocked())
    return DUEL_ACTION_NO_TARGET;
  if (gAiSimInBatch)
    return DUEL_ACTION_OK;
  fixedDuelist = FixedOf(run->eventDuelist);
  EffectLastCard_Set(&snap, run->eventCardId, fixedDuelist);
  if (Duel_BanishGraveyardAtFixed(fixedDuelist, (u8)index) == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  NoteLastCard(run, &snap);
  NotePriorMoved(run, run->eventDuelist);
  return DUEL_ACTION_OK;
}

static u8 EventStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  switch (step->op) {
  case EFFECT_SCRIPT_SK_DESTROY:
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
    return EventStepMatches(step, run, SK_FLAG_SKIP_GODS);
  case EFFECT_SCRIPT_SK_BANISH:
    if (EventStepMatches(step, run, SK_FLAG_SKIP_GODS))
      return TRUE;
    return BattledEventCardGraveyardIndex(step, run) >= 0;
  case EFFECT_SCRIPT_SK_STAGE:
  case EFFECT_SCRIPT_SK_BIND:
    return EventStepMatches(step, run, 0);
  default:
    return FALSE;
  }
}

/* "this_card": true (a0 has EFFECT_STEP_THIS_CARD): the owning monster acts on itself, when it is still the card on the field
 * (run->source, face-up for effects). SK_BANISH (PG23, D.D. Warrior, ON_BATTLED), SK_DESTROY (PG24, Berserk Gorilla, PERMANENT),
 * SK_RETURN_TO_HAND (PG24, Yata-Garasu, ON_END_PHASE) and SK_CHANGE_POSITION (PG24, Stealth Bird, IGNITION; a1 = the position).
 * Acts as the card's own zone for LAST CARD and PRIOR COUNT (the banish). The generator fixes each op's trigger. */
/* B3 (Flare / Air Neos, SK_RETURN_TO_EXTRA_DECK this_card, ON_END_PHASE): Instant Neo Space on the monster keeps it on the field (the
 * legacy End Phase return's ShouldKeepOnField, InstantNeoSpace_PreventsEndPhaseExtraDeckReturn). */
static u8 ReturnSelfToExtraBlocked(const struct DuelCard *zone)
{
  return InstantNeoSpace_PreventsEndPhaseExtraDeckReturn(zone);
}

/* B3 (Thunder End Dragon, SK_DETACH_MATERIAL): the Xyz Materials on the owning monster's cell, and that cell (fixed duelist, column).
 * 0 when the owner is not a face-up monster on the field. */
static u8 ThisCardOverlayCount(const struct EffectRunCtx *run, u8 *fixedOut, u8 *colOut)
{
  u8 row;
  u8 col;
  struct DuelCard *zone = run->source;

  if (zone == NULL || zone->id == CARD_NONE || zone->id != run->cardId || !EffectZone_IsFaceUpForEffects(zone))
    return 0;
  if (!Duel_FindFixedMonsterZone(zone, &row, &col))
    return 0;
  *fixedOut = Duel_FixedDuelistForMonsterRow(row);
  *colOut = col;
  return XyzOverlays_GetCount(*fixedOut, col);
}

static enum DuelActionResult ThisCardStep(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->source;
  u8 fixed;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || zone->id != run->cardId || !EffectZone_IsFaceUpForEffects(zone))
    return DUEL_ACTION_NO_TARGET;
  switch (step->op) {
  case EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK:
    if (ReturnSelfToExtraBlocked(zone))
      return DUEL_ACTION_NO_TARGET;
    return EffectSkeleton_ReturnMonsterToExtraDeck(zone);
  case EFFECT_SCRIPT_SK_DETACH_MATERIAL:
    /* B3 (Thunder End Dragon): one Xyz Material to the Graveyard (the gate checked there is one). */
    if (ThisCardOverlayCount(run, &fixed, &col) < DETACH_MATERIAL_STEP_COUNT)
      return DUEL_ACTION_NO_TARGET;
    XyzOverlays_DetachToGraveyard(fixed, col, ACTIVE_DUELIST);
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_BANISH:
    return ActOnFieldZoneNoting(SK_ACT_BANISH, run->controller, zone, run);
  case EFFECT_SCRIPT_SK_DESTROY:
    return ActOnFieldZoneNoting(SK_ACT_DESTROY, run->controller, zone, run);
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
    return ActOnFieldZoneNoting(SK_ACT_RETURN_TO_HAND, run->controller, zone, run);
  case EFFECT_SCRIPT_SK_CHANGE_POSITION:
    SetTargetPosition(zone, step->a1);
    Duel_NotifyMonsterZoneChanged(zone);
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_TRIBUTE:
    /* DT8a (Turbo Booster): the owning monster is tributed (TributeThisCard). */
    return TributeThisCard(run);
  default:
    return DUEL_ACTION_INVALID;
  }
}

static u8 ThisCardStepHasTarget(const struct EffectRunCtx *run)
{
  struct DuelCard *zone = run->source;

  return zone != NULL && zone->id != CARD_NONE && zone->id == run->cardId && EffectZone_IsFaceUpForEffects(zone);
}

/* The gate of a this_card step: the owner is on the field, and the op's own condition (B3: no Instant Neo Space for the return,
 * one Xyz Material for the detach). */
static u8 ThisCardStepHasTargetFor(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixed;
  u8 col;

  if (!ThisCardStepHasTarget(run))
    return FALSE;
  /* DT8a (Turbo Booster, SK_TRIBUTE this_card): the tribute is the source itself; NO_TRIBUTES refuses it. */
  if (step->op == EFFECT_SCRIPT_SK_TRIBUTE)
    return !Effect_GlobalRuleActive(EFFECT_RULE_NO_TRIBUTES);
  if (step->op == EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK)
    return !ReturnSelfToExtraBlocked(run->source);
  if (step->op == EFFECT_SCRIPT_SK_DETACH_MATERIAL)
    return ThisCardOverlayCount(run, &fixed, &col) >= DETACH_MATERIAL_STEP_COUNT;
  return TRUE;
}

/* Runs an EVENT step (a0 has EFFECT_STEP_EVENT). The acting duelist is the event's (the summoner, for ON_OPP_SUMMON), so
 * destroy sends the monster to that duelist's graveyard, as the attacker path does for its owner. */
static enum DuelActionResult EventStep(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = EventZone(run);
  enum DuelActionResult result;

  if (!IsValidTurnDuelist(run->eventDuelist))
    return DUEL_ACTION_INVALID;
  if (zone == NULL) {
    if (step->op == EFFECT_SCRIPT_SK_BANISH)
      return BanishBattledEventCardFromGraveyard(step, run);
    return DUEL_ACTION_NO_TARGET;
  }

  switch (step->op) {
  case EFFECT_SCRIPT_SK_BIND:
    /* ON_BATTLED (Harpie Lady #3): the event card cannot have the rules for its controller's next two turns. The binder is the
     * owning monster (run->source), not a backrow card, so the lock is a monster lock (EffectBind_RecordMonsterLock). */
    if (!EventStepMatches(step, run, 0))
      return DUEL_ACTION_NO_TARGET;
    if (!EffectBind_RecordMonsterLock(zone, EffectStep_RuleMask(step), step->a2))
      return DUEL_ACTION_NO_TARGET;
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_DESTROY:
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
  case EFFECT_SCRIPT_SK_BANISH:
    if (!EventStepMatches(step, run, SK_FLAG_SKIP_GODS))
      return DUEL_ACTION_NO_TARGET;
    if (step->op == EFFECT_SCRIPT_SK_DESTROY)
      result = ActOnFieldZoneNoting(SK_ACT_DESTROY, run->eventDuelist, zone, run);
    else if (step->op == EFFECT_SCRIPT_SK_RETURN_TO_HAND)
      result = ActOnFieldZoneNoting(SK_ACT_RETURN_TO_HAND, run->eventDuelist, zone, run);
    else
      result = ActOnFieldZoneNoting(SK_ACT_BANISH, run->eventDuelist, zone, run);
    if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    return result;
  case EFFECT_SCRIPT_SK_STAGE:
    if (!EventStepMatches(step, run, 0))
      return DUEL_ACTION_NO_TARGET;
    ApplyStages(zone, step->a1, step->s0);
    Duel_RefreshMonsterStatOverlays();
    return DUEL_ACTION_OK;
  default:
    return DUEL_ACTION_INVALID;
  }
}

/* PG32 who MARKED_CONTROLLER (SK_CHANGE_LP, ON_STANDBY of Mask of Dispel): the controller of the Spell the Mask marked. The mark
 * stores a fixed duelist; ChangeLpFor takes the turn-relative one. No mark (or the marked Spell left): no target. */
static enum DuelActionResult ChangeLpMarkedController(const struct EffectScriptStep *step,
                                                      const struct EffectRunCtx *run)
{
  u8 fixedDuelist;

  if (!EffectMarkTarget_ControllerOf(run->source, &fixedDuelist))
    return DUEL_ACTION_NO_TARGET;
  return ChangeLpFor(Duel_TurnDuelistMatchingWhoseTurn(fixedDuelist), step, run);
}

/* who EVENT_CONTROLLER (SK_CHANGE_LP): the duelist the event names. */
static enum DuelActionResult ChangeLpEventController(const struct EffectScriptStep *step,
                                                     const struct EffectRunCtx *run)
{
  if (!IsValidTurnDuelist(run->eventDuelist))
    return DUEL_ACTION_NO_TARGET;
  return ChangeLpFor(run->eventDuelist, step, run);
}

/* ---- ATK scale (SK_ATK_SCALE) ------------------------------------------------------------ */

/* The change a factor makes to a monster with final ATK atk: DOUBLE adds atk, HALF takes away half of it (rounded down). */
static s32 AtkScaleDelta(u8 factor, u16 atk)
{
  if (factor == EFFECT_ATK_HALF)
    return -(s32)(atk / 2);
  return (s32)atk;
}

/* The change for one monster (not the ATTACKER form): ADD_DEF adds its final DEF, the others use AtkScaleDelta on its ATK. */
static s32 AtkScaleChange(u8 factor, struct DuelCard *zone)
{
  if (factor == EFFECT_ATK_ADD_DEF)
    return (s32)Duel_GetZoneFinalDef(zone);
  return AtkScaleDelta(factor, Duel_GetZoneFinalAtk(zone));
}

/* A field monster the scale op may change: a monster, face-up for effects, matching the filter. */
static u8 AtkScaleTargetMatches(const struct DuelCard *zone, const struct EffectScriptStep *step,
                                const struct EffectRunCtx *run)
{
  if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
    return FALSE;
  return SlotMatches(zone->id, zone, step->filter, run, SK_FLAG_FACE_UP);
}

/* Applies the factor to one matching monster and refreshes nothing: the caller refreshes once. With destroy_at_end_phase the
 * monster the step changed is recorded for the End Phase destroy (the exact cell, EffectSkeleton_RecordDelayedDestroyZone). */
static void ApplyAtkScaleTo(struct DuelCard *zone, const struct EffectScriptStep *step)
{
  EffectAtkScale_AddDelta(zone, AtkScaleChange(step->a1, zone));
  if (step->s0 & EFFECT_ATK_DESTROY_AT_END_PHASE)
    EffectSkeleton_RecordDelayedDestroyZone(zone);
}

/* Matches over the duelists of who (the op's walk), for the gate. */
static u16 CountAtkScaleTargetsForWho(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u16 total = 0;
  u8 i;
  u8 j;
  u8 m;

  for (i = 0; i < WhoCount(step->a0); i++) {
    m = BuildPicks(WhoDuelistAt(step->a0, i, run->controller), EFFECT_ZONE_MONSTERS, picks);
    for (j = 0; j < m; j++) {
      if (AtkScaleTargetMatches(picks[j].zone, step, run))
        total++;
    }
  }
  return total;
}

static enum DuelActionResult AtkScaleFor(u8 duelist, const struct EffectScriptStep *step,
                                         const struct EffectRunCtx *run)
{
  struct SkPick picks[SK_MAX_PICKS];
  u16 limit;
  u16 done = 0;
  u8 n;
  u8 i;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  n = BuildPicks(duelist, EFFECT_ZONE_MONSTERS, picks);
  for (i = 0; i < n && done < limit; i++) {
    if (!AtkScaleTargetMatches(picks[i].zone, step, run))
      continue;
    ApplyAtkScaleTo(picks[i].zone, step);
    done++;
  }
  return FinishPicks(done, DUEL_ACTION_NO_TARGET);
}

/* SK_ATK_SCALE over who. Changes what matches (refreshing the field once and the gfx unless in the AI simulation). */
static enum DuelActionResult AtkScaleOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  if (step->a0 > EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;
  if (step->a1 == EFFECT_ATK_ZERO || step->a1 > EFFECT_ATK_ADD_DEF)
    return DUEL_ACTION_INVALID;

  result = ForEachWho(step, run, AtkScaleFor);
  if (result == DUEL_ACTION_OK) {
    Duel_RefreshMonsterStatOverlays();
    if (!gAiSimInBatch)
      UpdateDuelGfxExceptField();
  }
  return result;
}

/* SK_ATK_SCALE with "pick" (count 1, who SELF in the manifest): the human chooses one face-up monster of who with the cursor;
 * the AI takes the first match (the controller's side first, as a positive stage boost does). */
static enum DuelActionResult AtkScalePickOne(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                             u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *zone;
  u8 n;

  if (step->a0 > EFFECT_WHO_BOTH || step->a1 == EFFECT_ATK_ZERO || step->a1 > EFFECT_ATK_ADD_DEF)
    return DUEL_ACTION_INVALID;

  if (askPlayer) {
    n = CollectPickCandidates(step->a0, EFFECT_ZONE_MONSTERS, step->filter, SK_FLAG_FACE_UP, run, candidates);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else {
    zone = AutoPickZone(step->a0, EFFECT_ZONE_MONSTERS, step->filter, SK_FLAG_FACE_UP, TRUE, run);
    if (zone == NULL)
      return DUEL_ACTION_NO_TARGET;
  }

  ApplyAtkScaleTo(zone, step);
  Duel_RefreshMonsterStatOverlays();
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

/* The attacker of an ATTACKER scale step, when it is a face-up monster that no attack trap has scaled yet (the trap
 * source is run->cardId). Counts only. */
static u8 AtkScaleAttackerIsTarget(const struct DuelCard *zone, const struct EffectRunCtx *run)
{
  if (zone == NULL || GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  return !EffectAtkScale_TrapHasScaled(zone);
}

/* Halves (or doubles) the attacker once for this trap. A monster that the same kind of trap has scaled is not scaled again
 * while that trap stays (Mirror Wall's rule: one halving per monster). */
static enum DuelActionResult AtkScaleAttacker(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone = AttackerZone(run);

  if (step->a1 == EFFECT_ATK_ADD_DEF)
    return DUEL_ACTION_INVALID;
  if (!AtkScaleAttackerIsTarget(zone, run))
    return DUEL_ACTION_NO_TARGET;
  if (step->a1 == EFFECT_ATK_ZERO) {
    /* ZERO: the battle only (EffectAtkScale_EndBattle, after damage). */
    EffectAtkScale_RecordBattleZero(zone, run->cardId);
  } else {
    EffectAtkScale_RecordTrapDelta(zone, run->cardId, AtkScaleDelta(step->a1, Duel_GetZoneFinalAtk(zone)));
  }
  Duel_RefreshMonsterStatOverlays();
  return DUEL_ACTION_OK;
}

/* ---- target check (EffectCond_SkeletonGate) ---------------------------------------- */

/* Matches in zoneKind over the duelists of who (the same walk the op makes). */
static u16 CountTargetsForWho(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                              u8 zoneKind, u8 flags)
{
  u16 total = 0;
  u8 n = WhoCount(step->a0);
  u8 i;

  for (i = 0; i < n; i++)
    total += CountZonesFor(WhoDuelistAt(step->a0, i, run->controller), zoneKind, step->filter, run,
                           flags);
  return total;
}

/* SK_REQUIRE: a face-up copy of cardId on the monster or backrow of turnDuelist. DT7: the card's effective id, so a card
 * whose name becomes another card's name on the field (Dark Magician the Magician of Black Magic) counts as that card. */
static u8 CardOnFieldFor(u8 turnDuelist, u16 cardId)
{
  struct DuelCard *zone;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[MonsterRowOf(turnDuelist)][col];
    if (Duel_ZoneNameCardId(zone) == cardId && EffectZone_IsFaceUpForEffects(zone))
      return TRUE;
    zone = gTurnZones[BackrowOf(turnDuelist)][col];
    if (Duel_ZoneNameCardId(zone) == cardId && EffectZone_IsFaceUpForEffects(zone))
      return TRUE;
  }
  return FALSE;
}

/* SK_REQUIRE (gate only): one condition, for the duelist a0 names (SELF or OPP, relative to the controller). The
 * generator emits one step per condition, so each call tests one. a0 = EFFECT_WHO_BOTH is a card_on_field presence test
 * on either duelist (the generator allows BOTH for card_on_field alone). */
/* DT5 (Arcana Force XIX): a face-up card of one duelist's field (monster and Spell/Trap rows) that matches the filter. */
static u8 CardOnFieldFilterFor(u8 turnDuelist, const struct EffectRunCtx *run, u16 filter, u8 exceptEventZone)
{
  u8 col;
  u8 row;

  for (row = 0; row < 2; row++) {
    u8 fieldRow = row == 0 ? MonsterRowOf(turnDuelist) : BackrowOf(turnDuelist);

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gTurnZones[fieldRow][col];

      /* DT7: the effective id (the name rule) is the one the filter's card_id tests. exceptEventZone: the event's own zone
       * (a card being sent to the Graveyard) is not on the field for this requirement. */
      if (exceptEventZone && run != NULL && zone == run->eventZone)
        continue;
      if (zone != NULL && zone->id != CARD_NONE && EffectZone_IsFaceUpForEffects(zone)
          && SlotMatches(Duel_ZoneNameCardId(zone), zone, filter, run, 0))
        return TRUE;
    }
  }
  return FALSE;
}

static u8 RequireHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 duelist;
  s32 lp;
  u8 exceptEvent = (step->s0 & EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE) != 0;

  if (step->a0 == EFFECT_WHO_BOTH)
    return (step->a1 == EFFECT_REQ_CARD_ON_FIELD
            && (CardOnFieldFor(run->controller, (u16)step->s0)
                || CardOnFieldFor(OtherDuelist(run->controller), (u16)step->s0)))
        || (step->a1 == EFFECT_REQ_CARD_ON_FIELD_FILTER
            && (CardOnFieldFilterFor(run->controller, run, step->filter, exceptEvent)
                || CardOnFieldFilterFor(OtherDuelist(run->controller), run, step->filter, exceptEvent)));
  if (step->a0 > EFFECT_WHO_OPP)
    return FALSE;

  duelist = WhoDuelistAt(step->a0, 0, run->controller);
  lp = (s32)gDuelLifePoints[FixedOf(duelist)];
  switch (step->a1) {
  case EFFECT_REQ_CARD_ON_FIELD_FILTER:
    return CardOnFieldFilterFor(duelist, run, step->filter, exceptEvent);
  case EFFECT_REQ_LP_MIN:
    return lp >= (s32)step->s0;
  case EFFECT_REQ_LP_MIN_COST:
    return lp >= (s32)step->s0 || SpellLpCostWaived(run);
  case EFFECT_REQ_LP_MAX:
    return lp <= (s32)step->s0;
  case EFFECT_REQ_HAND_MIN:
    return (s32)CountZonesFor(duelist, EFFECT_ZONE_HAND, 0, run, 0) >= (s32)step->s0;
  case EFFECT_REQ_HAND_MAX:
    return (s32)CountZonesFor(duelist, EFFECT_ZONE_HAND, 0, run, 0) <= (s32)step->s0;
  case EFFECT_REQ_GY_MIN:
    return (s32)GraveyardExpand_GetCount(FixedOf(duelist)) >= (s32)step->s0;
  case EFFECT_REQ_BOTH_GY_MIN:
    /* PG31 (Exchange of the Spirit): the controller's and the opponent's Graveyards each hold s0 cards. */
    return (s32)GraveyardExpand_GetCount(DUEL_PLAYER) >= (s32)step->s0
        && (s32)GraveyardExpand_GetCount(DUEL_OPPONENT) >= (s32)step->s0;
  case EFFECT_REQ_CARD_ON_FIELD:
    return CardOnFieldFor(duelist, (u16)step->s0);
  case EFFECT_REQ_OWN_MONSTER:
    /* PG29 (Magical Dimension): a monster of the controller matching the step's filter, face-up or face-down. */
    return CountZonesFor(duelist, EFFECT_ZONE_MONSTERS, step->filter, run, 0) > 0;
  case EFFECT_REQ_GY_ALL:
    /* INF3 (Viper's Rebirth): each monster of the controller's Graveyard matches the step's filter (no monster passes vacuously). */
    {
      u8 fixedDuelist = FixedOf(duelist);
      u16 n = GraveyardExpand_GetCount(fixedDuelist);
      u16 i;

      for (i = 0; i < n; i++) {
        u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, (u8)i);

        if (GetTypeGroup(cardId) == TYPE_GROUP_MONSTER && !SlotMatches(cardId, NULL, step->filter, run, 0))
          return FALSE;
      }
      return TRUE;
    }
  case EFFECT_REQ_NO_OWN_MONSTER:
    /* PG35 (Call of the Mummy): no monster of the controller, face-up or face-down. Read straight from the row: a Spell's
     * zone skip (IMMUNE_TO_SPELLS) must not hide a monster from "control no monsters". */
    {
      u8 col;
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        struct DuelCard *zone = gTurnZones[MonsterRowOf(duelist)][col];
        if (zone != NULL && zone->id != CARD_NONE)
          return FALSE;
      }
      return TRUE;
    }
  case EFFECT_REQ_NO_OTHER_OWN_CARDS:
    /* INF19 (Elemental HERO Bubbleman): no card of the controller in its monster row or Spell/Trap row other than the source
     * (run->source). Read straight from the rows, as NO_OWN_MONSTER (a Spell's zone skip must not hide a card). */
    {
      u8 col;
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        struct DuelCard *zone = gTurnZones[MonsterRowOf(duelist)][col];
        if (zone != NULL && zone->id != CARD_NONE && zone != run->source)
          return FALSE;
      }
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        struct DuelCard *zone = gTurnZones[BackrowOf(duelist)][col];
        if (zone != NULL && zone->id != CARD_NONE && zone != run->source)
          return FALSE;
      }
      return TRUE;
    }
  case EFFECT_REQ_NO_OWN_FACEUP_MONSTER:
    /* INF8 (A Hero Lives): no monster of the controller is face-up for effects (a face-down Set does not count; an Attack Position
     * summon counts as face-up, as the legacy MonsterIsFaceUp). Read from the row, not the Spell zone skip. */
    {
      u8 col;
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        struct DuelCard *zone = gTurnZones[MonsterRowOf(duelist)][col];
        if (zone != NULL && zone->id != CARD_NONE && EffectZone_IsFaceUpForEffects(zone))
          return FALSE;
      }
      return TRUE;
    }
  case EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN:
    /* DT8a (Turbo Booster): the controller has Normal Summoned a monster this turn (the flag is cleared at the turn start). */
    return EffectNormalSummon_Done(FixedOf(duelist));
  case EFFECT_REQ_LP_BEHIND_BY:
    /* PG26 (Self-Destruct Button): the controller's LP is below the opponent's by at least s0. */
    return lp < (s32)gDuelLifePoints[FixedOf(OtherDuelist(duelist))]
        && (s32)gDuelLifePoints[FixedOf(OtherDuelist(duelist))] - lp >= (s32)step->s0;
  case EFFECT_REQ_HAND_NO_OPP_OWNED:
    /* PG26 (Monster Recovery): no hand card is owned by the opponent (the willChangeSides mark, as the legacy card read it). */
    {
      u8 col;
      for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
        struct DuelCard *zone = ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], col);
        if (zone != NULL && zone->id != CARD_NONE && zone->willChangeSides)
          return FALSE;
      }
      return TRUE;
    }
  default:
    return FALSE;
  }
}

/* SK_SPECIAL_SUMMON target gate: a zone counts when it has a matching card. A single zone keeps the gate it always had (no
 * block check). A list also skips a zone its own gate blocks, so the step has a target only while some listed zone is open. */
static u8 SummonStepHasTarget(const struct EffectScriptStep *step, u8 fromTurn, const struct EffectRunCtx *run)
{
  u8 mask = SummonZoneMaskOf(step->a1);
  u8 open = mask;

  /* PG25: a level_rel_last summon before its tribute has no LAST CARD in the gate (see LevelRelSummonGateHolds). */
  if (EffectFilter_Get(step->filter) != NULL
      && (EffectFilter_Get(step->filter)->flags2 & EFFECT_FILTER2_LEVEL_REL_LAST) != 0
      && (run->last == NULL || run->last->cardId == CARD_NONE))
    return mask == EFFECT_ZONE_MULTI_DECK && LevelRelSummonGateHolds(step, run);

  if (step->a2 == EFFECT_COUNT_EVENT_CARD) {
    if (SummonBlockedMask() & EFFECT_ZONE_MULTI_GRAVEYARD)
      return FALSE;
    return EventCardGraveyardIndex(FixedOf(fromTurn), step->filter, run) >= 0;
  }
  if (step->a2 == EFFECT_COUNT_REMEMBERED_KILL) {
    if (SummonBlockedMask() & EFFECT_ZONE_MULTI_GRAVEYARD)
      return FALSE;
    return RememberedKillGraveyardIndex(run, fromTurn) >= 0;
  }
  if (mask == 0)
    return FALSE;
  if (SummonFromWhoOf(step) == EFFECT_WHO_BOTH) {
    /* INF24 (Colossal Fighter): the pick from either Graveyard (SummonBothGyPickOf): a match in either one passes the gate. As the
     * single-Graveyard pick (no SummonBlockedMask here, which only a MULTI zone list reads). */
    return CountZonesFor(run->controller, EFFECT_ZONE_GRAVEYARD, step->filter, run, SK_FLAG_SUMMONABLE) > 0
        || CountZonesFor(OtherDuelist(run->controller), EFFECT_ZONE_GRAVEYARD, step->filter, run, SK_FLAG_SUMMONABLE) > 0;
  }
  if ((step->a1 & EFFECT_ZONE_MULTI_FLAG) != 0)
    open &= (u8)~SummonBlockedMask();
  if ((open & EFFECT_ZONE_MULTI_HAND) != 0
      && CountZonesFor(fromTurn, EFFECT_ZONE_HAND, step->filter, run, SK_FLAG_SUMMONABLE) > 0)
    return TRUE;
  if ((open & EFFECT_ZONE_MULTI_DECK) != 0 && CountDeckFor(fromTurn, step->filter, run, SK_FLAG_SUMMONABLE) > 0)
    return TRUE;
  if ((open & EFFECT_ZONE_MULTI_GRAVEYARD) != 0
      && CountZonesFor(fromTurn, EFFECT_ZONE_GRAVEYARD, step->filter, run, SK_FLAG_SUMMONABLE) > 0)
    return TRUE;
  return FALSE;
}

/* ---- control change (SK_TAKE_CONTROL, SK_SWAP_CONTROL) -------------------------------------- */

/* The owning card stands in one of the controller's monster zones. */
static u8 SourceInMonsterRow(const struct EffectRunCtx *run)
{
  u8 col;

  if (run->source == NULL || run->source->id == CARD_NONE || !IsValidTurnDuelist(run->controller))
    return FALSE;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gTurnZones[MonsterRowOf(run->controller)][col] == run->source)
      return TRUE;
  }
  return FALSE;
}

/* SK_TAKE_CONTROL gate: a monster of the other side to take, and a free zone in the controller's row (a zone an earlier
 * step freed counts: monsterZoneFreed). END_OF_TURN also needs a free return slot (not in the AI batch, which records nothing). */
static u8 TakeControlStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 monsterZoneFreed)
{
  if (step->a0 != EFFECT_WHO_OPP)
    return FALSE;
  if (!monsterZoneFreed && FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(run->controller)]) < 0)
    return FALSE;
  if (TakeUntil(step) == EFFECT_TAKE_END_OF_TURN && !gAiSimInBatch && !EffectSkeleton_ControlReturnHasSlot())
    return FALSE;
  return CountTargetsForWho(step, run, EFFECT_ZONE_MONSTERS, SK_TAKE_FLAGS) > 0;
}

/* True if zone is a slot of turnDuelist's hand. */
static u8 ZoneInHandOf(u8 turnDuelist, const struct DuelCard *zone)
{
  u8 col;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    if (ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col) == zone)
      return TRUE;
  }
  return FALSE;
}

/* Hand-zone gates (SK_BANISH HAND, SK_DISCARD, SK_RETURN_TO_DECK HAND): the matching cards in each hand the step names, not
 * counting the run's source when the source is still in that hand (a HAND_IGNITION card). A Spell is Set from the hand with no
 * gate; its activation gate runs on the backrow card, where the source is no longer in the hand and the exclusion is a no-op. */
static u16 CountHandGateTargets(u8 who, u16 filter, const struct EffectRunCtx *run, u8 flags)
{
  u16 total = 0;
  u8 n = WhoCount(who);
  u8 i;

  for (i = 0; i < n; i++) {
    u8 duelist = WhoDuelistAt(who, i, run->controller);

    total += CountZonesFor(duelist, EFFECT_ZONE_HAND, filter, run, flags);
    /* The source is counted above when it matches; take it out again (it is the card in this hand, not one of the others). */
    if (run->source != NULL && run->source->id != CARD_NONE && ZoneInHandOf(duelist, run->source)
        && SlotMatches(run->source->id, run->source, filter, run, flags))
      total--;
  }
  return total;
}

/* SK_SWAP_CONTROL gate: one switchable monster on each side (the owning card, or one of the controller's, is the mine side). */
static u8 SwapControlStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  if (step->a0 != EFFECT_WHO_OPP)
    return FALSE;
  if (CountTargetsForWho(step, run, EFFECT_ZONE_MONSTERS, SK_SWAP_FLAGS) == 0)
    return FALSE;
  if (step->s0 == EFFECT_SWAP_SELF)
    return SourceInMonsterRow(run) && SlotMatches(run->source->id, run->source, 0, run, SK_SWAP_FLAGS);
  return CountZonesFor(run->controller, EFFECT_ZONE_MONSTERS, 0, run, SK_TAKE_FLAGS) > 0;
}

/* PG44 SK_SEARCH gate: a level_lt_last search needs LAST CARD, which a gate context does not store (run->last is NULL). The sent card
 * of an ON_ANY_SENT_TO_GY run (the event's card) stands in for it, so the gate counts the same matches the search takes. Other filters
 * count as before. */
/* INF17 (Illusion Magic): SK_SEARCH "from": ["DECK", "GRAVEYARD"] with pick and one count over both zones (EFFECT_SEARCH_FROM_GY).
 * The Deck matches come first: the player's Deck menu (a cancel ends the Deck part), the AI's first match. Then the Graveyard matches
 * take the rest of the count through AddChosenFromGraveyard (the same menu and cancel, the AI's first matches). Necrovalley stops the
 * Graveyard part only; the count is capped by the empty hand slots. Nothing added is NO_TARGET. */
static enum DuelActionResult SearchDeckThenGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                     u8 askPlayer)
{
  u8 controller = run->controller;
  u8 fixedDuelist = FixedOf(controller);
  u8 cands[EXPANDED_GRAVEYARD_CAPACITY];
  struct EffectScriptStep gy;
  enum DuelActionResult result;
  u16 limit;
  u16 done = 0;
  u8 n;
  s16 pick;
  u16 cardId;

  if (!CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;
  if (limit > CountEmptyHandZones(controller))
    limit = CountEmptyHandZones(controller);
  if (limit == 0)
    return DUEL_ACTION_NO_TARGET;

  while (done < limit) {
    n = SendFromDeckMatches(fixedDuelist, step, run, NULL, 0, cands, EXPANDED_GRAVEYARD_CAPACITY);
    if (n == 0)
      break;
    pick = askPlayer ? EffectSkeleton_PlayerPickDeckIndex(fixedDuelist, cands, n) : cands[0];
    if (pick < 0) {
      if (askPlayer && IsDuelOver() == TRUE)
        return DUEL_ACTION_DUEL_OVER;
      break;
    }
    cardId = gDuelDecks[fixedDuelist].cards[(u8)pick];
    result = Duel_AddDeckCardToHand(controller, cardId, TRUE);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result != DUEL_ACTION_OK)
      break;
    done++;
  }

  if (done < limit && !Necrovalley_BlocksGraveyardMove()) {
    gy = *step;
    gy.op = EFFECT_SCRIPT_SK_ADD_FROM_GY;
    gy.a1 = 0;
    gy.s0 = 0;
    gy.a2 = (u8)(limit - done);
    result = AddChosenFromGraveyard(&gy, run, askPlayer);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result == DUEL_ACTION_OK)
      done++;
  }

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return done > 0 ? DUEL_ACTION_OK : DUEL_ACTION_NO_TARGET;
}

static u8 SearchGateHolds(u8 controller, const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 handFreed)
{
  struct EffectLastCard fake;
  struct EffectRunCtx probe;
  const struct EffectFilter *filter = EffectFilter_Get(step->filter);

  /* INF15 (F1): a search adds to the hand, so it needs one empty hand slot unless an earlier step of the entry freed one (handFreed).
   * A full hand moves nothing, so the activation is refused (the Spell stays Set). */
  if (!handFreed && CountEmptyHandZones(controller) < 1)
    return FALSE;
  /* INF17 (Illusion Magic): a Deck match, or a Graveyard match when Necrovalley does not stop the Graveyard part. */
  if ((step->a1 & EFFECT_SEARCH_FROM_GY) != 0) {
    if (CountDeckFor(controller, step->filter, run, 0) > 0)
      return TRUE;
    return !Necrovalley_BlocksGraveyardMove() && CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, step->filter, run, 0) > 0;
  }
  if (filter == NULL || (filter->flags2 & EFFECT_FILTER2_LEVEL_LT_LAST) == 0)
    return CountDeckFor(controller, step->filter, run, 0) > 0;
  if (run->eventCardId == CARD_NONE)
    return FALSE;
  probe = *run;
  EffectLastCard_Set(&fake, run->eventCardId, run->eventDuelist == 0xFF ? 0 : FixedOf(run->eventDuelist));
  probe.last = &fake;
  return CountDeckFor(controller, step->filter, &probe, 0) > 0;
}

u8 EffectSkeleton_StepFreesHand(const struct EffectScriptStep *step)
{
  return step->op == EFFECT_SCRIPT_SK_DISCARD || step->op == EFFECT_SCRIPT_SK_DISCARD_SELF;
}

u8 EffectSkeleton_StepHasTargetAfter(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                     u8 monsterZoneFreed)
{
  return EffectSkeleton_StepHasTargetAfterHand(step, run, monsterZoneFreed, FALSE);
}

u8 EffectSkeleton_StepHandAddCount(const struct EffectScriptStep *step)
{
  if (step == NULL)
    return 0;
  switch (step->op) {
  case EFFECT_SCRIPT_SK_DRAW:
    /* only the controller's own draw adds to the controller's hand; an ALL or PRIOR count is not known at gate time */
    if (step->a0 != EFFECT_WHO_SELF || step->a2 == EFFECT_COUNT_ALL || step->a2 == EFFECT_COUNT_PRIOR)
      return 0;
    return step->a2;
  case EFFECT_SCRIPT_SK_SEARCH:
  case EFFECT_SCRIPT_SK_ADD_FROM_GY:
    /* both add to the controller's hand; a count of 1..4 is the cards added (ALL and PRIOR are not known at gate time) */
    if (step->a2 == 0 || step->a2 > 4)
      return 0;
    return step->a2;
  default:
    return 0;
  }
}

/* INF22 (Shaddoll Beast): the cards an earlier SK_DRAW / SK_SEARCH / SK_ADD_FROM_GY of the entry put in the controller's hand
 * count as hand cards for a later SELF hand gate. Only a gate with no filter is credited: the added cards are not known at
 * gate time, so a filtered gate cannot tell whether they match. */
static u16 HandAddCredit(const struct EffectScriptStep *plain, u8 handAdded)
{
  if (handAdded == 0 || plain->a0 != EFFECT_WHO_SELF || plain->filter != 0)
    return 0;
  return handAdded;
}

u8 EffectSkeleton_StepHasTargetAfterHand(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                         u8 monsterZoneFreed, u8 handFreed)
{
  return EffectSkeleton_StepHasTargetAfterHands(step, run, monsterZoneFreed, handFreed, 0);
}

u8 EffectSkeleton_StepHasTargetAfterHands(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                          u8 monsterZoneFreed, u8 handFreed, u8 handAdded)
{
  struct EffectScriptStep plain;
  u8 controller;
  u8 summonTurn;
  u8 fromTurn;
  u8 zone;
  u8 wantsPick;

  if (step == NULL || run == NULL || !IsValidTurnDuelist(run->controller))
    return FALSE;

  wantsPick = (step->a1 & EFFECT_STEP_PICK) != 0;
  plain = *step;
  /* SK_STAT_DELTA's a1 holds EFFECT_STAT_DELTA_UNTIL_EOT (0x80), the bit EFFECT_STEP_PICK uses for the other ops: it is not a pick
   * there, so the mask must not strip it (PG21: Graceful Dice's one-shot change was read as a scan without it). */
  if (plain.op != EFFECT_SCRIPT_SK_STAT_DELTA)
    plain.a1 &= EFFECT_STEP_A1_MASK;
  controller = run->controller;

  if (plain.a0 & EFFECT_STEP_ATTACKER)
    return AttackerStepHasTarget(&plain, run);
  if (plain.a0 & EFFECT_STEP_THIS_CARD)
    return ThisCardStepHasTargetFor(&plain, run);
  if (plain.a0 & EFFECT_STEP_EVENT)
    return EventStepHasTarget(&plain, run);

  /* PG31 (Wave-Motion Cannon): "THIS_COUNTER" with a zero counter is no target, so the activation is refused (no fire at 0). */
  if (plain.op == EFFECT_SCRIPT_SK_CHANGE_LP && plain.a1 == EFFECT_LP_THIS_COUNTER)
    return run->source != NULL && run->source->permStage > 0;

  switch (plain.op) {
  case EFFECT_SCRIPT_SK_DESTROY:
    /* PG42 (Deck Destruction Virus): a HAND destroy sends the matching hand cards to the Graveyard (count ALL, may_be_empty). */
    if (plain.a1 == EFFECT_ZONE_HAND && plain.a0 <= EFFECT_WHO_BOTH)
      return (plain.s0 & EFFECT_STEP_MAY_BE_EMPTY) != 0 || CountHandGateTargets(plain.a0, plain.filter, run, 0) > 0;
    /* DT4 (Blowback Dragon): "target": "LAST_CARD" is checked when it runs (DestroyLastCardTarget); the SK_SELECT before it, in the
     * same row, already holds a target, so the gate does not need the card here (no LAST CARD exists yet at the gate). */
    if (plain.s0 & EFFECT_STEP_LAST_TARGET)
      return TRUE;
    if (plain.a0 > EFFECT_WHO_BOTH || plain.a1 > EFFECT_ZONE_FIELD)
      return FALSE;
    /* DT4 (R - Righteous Justice): the count FILTER_COUNT pick needs at least one matching monster of the controller (the count)
     * and a target of who (a Spell or Trap other than the source, the filter's exclude_self). */
    if (plain.a2 == EFFECT_COUNT_FILTER)
      return CountFilterMonsters(&plain, run) > 0 && CountTargetsForWho(&plain, run, plain.a1, SK_FLAG_SKIP_GODS) > 0;
    /* PG37 may_be_empty (Levia-Dragon - Daedalus): the row fires with no target (the destroy of the field may match nothing). */
    if (plain.s0 & EFFECT_STEP_MAY_BE_EMPTY)
      return TRUE;
    /* PG37 atk_le_last: no LAST CARD in the gate, so the pairing of the discard and the destroy is probed (AtkLeLastGateHolds). */
    if (EffectFilter_Get(plain.filter) != NULL && (EffectFilter_Get(plain.filter)->flags2 & EFFECT_FILTER2_ATK_LE_LAST) != 0
        && (run->last == NULL || run->last->cardId == CARD_NONE))
      return AtkLeLastGateHolds(&plain, run);
    return CountTargetsForWho(&plain, run, plain.a1, SK_FLAG_SKIP_GODS) > 0;
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
    if (plain.a0 > EFFECT_WHO_BOTH || plain.a1 > EFFECT_ZONE_SPELL_TRAP)
      return FALSE;
    return CountTargetsForWho(&plain, run, plain.a1, SK_FLAG_SKIP_GODS) > 0;
  case EFFECT_SCRIPT_SK_RETURN_TO_DECK:
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    /* INF5 (Pot of Avarice): the Graveyard pick needs count matches in the controller's own Graveyard. Necrovalley blocks every
     * Graveyard move, so the activation is refused outright (a GY-targeting effect is negated): nothing is paid or drawn. */
    if (plain.a1 == EFFECT_ZONE_GRAVEYARD) {
      if (Necrovalley_BlocksGraveyardMove())
        return FALSE;
      return plain.a0 == EFFECT_WHO_SELF && CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, plain.filter, run, 0) >= plain.a2;
    }
    if (plain.a1 == EFFECT_ZONE_MONSTERS)
      return CountTargetsForWho(&plain, run, EFFECT_ZONE_MONSTERS, SK_FLAG_SKIP_GODS) > 0;
    /* "all" (count ALL, PG13 Reload): the activation needs no card in hand, as the legacy card (an empty hand only shows its
     * text). Nothing returned is NO_TARGET at resolve, and the rest of the run still goes on. */
    if (plain.a2 == EFFECT_COUNT_ALL)
      return TRUE;
    /* INF9 (Moray of Greed, exact): the gate needs count matches in the hand (the cost is all or nothing). */
    if (plain.s0 == EFFECT_STEP_EXACT)
      return CountHandGateTargets(plain.a0, plain.filter, run, SK_FLAG_SKIP_GODS) + HandAddCredit(&plain, handAdded) >= plain.a2;
    return CountHandGateTargets(plain.a0, plain.filter, run, SK_FLAG_SKIP_GODS) + HandAddCredit(&plain, handAdded) > 0;
  case EFFECT_SCRIPT_SK_BANISH:
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    /* DT3 (Trishula): an "up to" banish step (may_be_empty) needs no target; the row goes on past it. */
    if (plain.s0 & EFFECT_STEP_MAY_BE_EMPTY)
      return TRUE;
    zone = plain.a1;
    if (zone != EFFECT_ZONE_MONSTERS && zone != EFFECT_ZONE_SPELL_TRAP
        && zone != EFFECT_ZONE_FIELD && zone != EFFECT_ZONE_GRAVEYARD && zone != EFFECT_ZONE_HAND)
      return FALSE;
    if (plain.s0 == EFFECT_STEP_EXACT) {
      /* the hand count leaves the source out (CountHandGateTargets): a Spell that banishes "other" hand cards needs them. */
      u16 banishable = zone == EFFECT_ZONE_HAND
          ? CountHandGateTargets(plain.a0, plain.filter, run, SK_FLAG_SKIP_GODS)
          : CountTargetsForWho(&plain, run, zone, SK_FLAG_SKIP_GODS);
      return banishable >= plain.a2;
    }
    if (zone == EFFECT_ZONE_HAND)
      return CountHandGateTargets(plain.a0, plain.filter, run, SK_FLAG_SKIP_GODS) > 0;
    return CountTargetsForWho(&plain, run, zone, SK_FLAG_SKIP_GODS) > 0;
  case EFFECT_SCRIPT_SK_SET_LP:
    return TRUE;
  case EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD:
    return TRUE;
  case EFFECT_SCRIPT_SK_MARK_TARGET:
    /* PG32 (Mask of Dispel): a face-up Spell on either side, not the Mask (the filter's exclude_self). */
    return CountTargetsForWho(&plain, run, EFFECT_ZONE_SPELL_TRAP, SK_FLAG_SKIP_GODS) > 0;
  case EFFECT_SCRIPT_SK_LOCK_ZONES: {
    /* PG32 (Ground Collapse): two empty Main Monster Zones (either side) to lock. */
    struct DuelCard *empties[EFFECT_SKEL_PICK_MAX];

    return EffectZoneLock_CollectEmptyMonsterZones(empties) >= 2;
  }
  case EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN:
    /* PG33 (Cost Down): always runs; the gate is the spell's SK_REQUIRE. */
    return TRUE;
  case EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN:
    /* DT9 (Cyber Kirin): always runs after its SK_TRIBUTE this_card (the tribute is the gate). */
    return TRUE;
  case EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL:
    /* PG28 (Vampire Baby): the event's param is the battle-destroyed monster (the loser's card id). */
    return run->eventParam != CARD_NONE;
  case EFFECT_SCRIPT_SK_DECK_TO_TOP:
    return EffectSkeleton_DeckToTopHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_SWAP_ATK_DEF:
    return SwapAtkDefHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_SELECT:
    return SelectLastHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK:
    /* PG40 (De-Fusion): either side's Fusion Monster (the filter), one pick. */
    if (plain.a0 != EFFECT_WHO_BOTH)
      return FALSE;
    return CountTargetsForWho(&plain, run, EFFECT_ZONE_MONSTERS, SK_FLAG_SKIP_GODS) > 0;
  case EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS:
    return EffectSkeleton_SummonMaterialsHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_SEARCH:
    return SearchGateHolds(controller, &plain, run, handFreed);
  case EFFECT_SCRIPT_SK_SEND_FROM_DECK:
    return SendFromDeckGateHolds(controller, &plain, run);
  case EFFECT_SCRIPT_SK_SET_FROM_DECK:
    return SetFromDeckGateHolds(controller, &plain, run);
  case EFFECT_SCRIPT_SK_REVERT_FIELD:
    return TRUE;
  case EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY:
    return EffectSkeleton_CopySpellFromOppGyHolds(run);
  case EFFECT_SCRIPT_SK_ADD_FROM_GY:
    /* INF14 (Oil, Stele): Necrovalley refuses the add (the activation does nothing), unless the step has ignore_necrovalley. */
    if (!(plain.a1 & EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY) && Necrovalley_BlocksGraveyardMove())
      return FALSE;
    /* exact (PG18, Salvage): the activation needs count matches in the Graveyard and count empty hand slots, else nothing. */
    if (plain.s0 == EFFECT_STEP_EXACT)
      return CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, plain.filter, run, 0) >= plain.a2
          && CountEmptyHandZones(controller) >= plain.a2;
    /* INF14 (Oil): a non-exact add needs a match and one empty hand slot (a hand card sent by an earlier step of the entry
     * frees one: handFreed). Otherwise the add moves nothing, as the legacy refused the activation. */
    return CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, plain.filter, run, 0) > 0
        && (handFreed || CountEmptyHandZones(controller) >= 1);
  case EFFECT_SCRIPT_SK_SPECIAL_SUMMON:
    /* PG39: the BANISHED and EXTRA_DECK sources (effect_skeleton_extra.c). PG40: an Extra Deck summon needs a free monster zone
     * (the legacy Magical Scientist refused before it paid), unless an earlier step freed one (Metamorphosis' Tribute). */
    if (EffectSkeleton_SummonIsBanishedOrExtra(&plain)) {
      if ((plain.a1 & EFFECT_STEP_A1_MASK) == EFFECT_ZONE_EXTRA_DECK && !monsterZoneFreed
          && FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(controller)]) < 0)
        return FALSE;
      return EffectSkeleton_SummonBanishedOrExtraHasTarget(&plain, run);
    }
    if (plain.a2 == EFFECT_COUNT_PRIOR) {
      /* INF16 (Amazoness Shamanism): the count is the cards the earlier card-acting step moves, known only in the run. That step's
       * own gate held (the generator requires it before this step), so the step passes here; the run then summons what it can
       * (NO_TARGET when none). A gate that waited for a candidate would refuse the Trap that destroys with an empty Graveyard. */
      return TRUE;
    }
    /* INF17 (Cocoon Party): the count is the distinct names in the Graveyard, read now (no card has moved yet). None: no summon. */
    if (plain.a2 == EFFECT_COUNT_DISTINCT_GY && CountDistinctNamesInGraveyard(controller, plain.perFilter, run) == 0)
      return FALSE;
    if (!SummonWhoOk(&plain))
      return FALSE;
    summonTurn = WhoDuelistAt(plain.a0, 0, controller);
    fromTurn = WhoDuelistAt(SummonFromWhoOf(&plain), 0, controller);
    /* monsterZoneFreed is the controller's own row (EffectSkeleton_StepFreesMonsterZone): it helps only a summon to it. */
    if (!(monsterZoneFreed && summonTurn == controller)
        && FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(summonTurn)]) < 0)
      return FALSE;
    return SummonStepHasTarget(&plain, fromTurn, run);
  case EFFECT_SCRIPT_SK_DISCARD:
    /* "all" (PG20): no card in hand is needed; an empty hand only shows the text, as the legacy card (see SK_RETURN_TO_DECK). */
    if (plain.a2 == EFFECT_DISCARD_ALL)
      return TRUE;
    if (wantsPick) {
      if (plain.a0 != EFFECT_WHO_SELF && plain.a0 != EFFECT_WHO_OPP)
        return FALSE;
      /* PG42: count EVENT (Forced Requisition) takes what the hand has, one card at least. */
      if (plain.a2 == EFFECT_COUNT_EVENT)
        return CountHandGateTargets(plain.a0, 0, run, 0) > 0;
      /* PG37: a picked SELF discard counts the hand cards its filter matches (the candidates of DiscardPick). */
      return CountHandGateTargets(plain.a0, plain.a0 == EFFECT_WHO_SELF ? plain.filter : 0, run, 0)
          + HandAddCredit(&plain, handAdded) >= plain.a2;
    }
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    if (plain.s0 == EFFECT_STEP_EXACT)
      return CountHandGateTargets(plain.a0, plain.filter, run, 0) + HandAddCredit(&plain, handAdded) >= plain.a2;
    return CountHandGateTargets(plain.a0, plain.filter, run, 0) + HandAddCredit(&plain, handAdded) > 0;
  case EFFECT_SCRIPT_SK_TRIBUTE:
    /* NO_TRIBUTES (Mask of Restrict): no tribute cost can be paid, so the gate refuses before anything is sent. */
    if (Effect_GlobalRuleActive(EFFECT_RULE_NO_TRIBUTES))
      return FALSE;
    /* count monsters (a2, 1 by default) must be tributable; with fewer the activation is refused, nothing is sent. */
    return CountTargetsForWho(&plain, run, EFFECT_ZONE_MONSTERS, SK_FLAG_SKIP_GODS)
        >= (plain.a2 == 0 ? 1 : plain.a2);
  case EFFECT_SCRIPT_SK_SEND_SELF_TO_GY:
    return SourceOnField(run);
  case EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK:
    return SourceOnField(run);
  case EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY:
    return SendFieldCardGateHolds(&plain, run);
  case EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY:
    return LinkedEquipSpellOfSource(run) != NULL;
  case EFFECT_SCRIPT_SK_TIMED_WATCH:
    return TRUE;
  case EFFECT_SCRIPT_SK_SEND_ALL_TO_GY:
    /* PG38: no target is needed (the wipe may send nothing; the cost is still paid, as the legacy wipe). */
    return TRUE;
  case EFFECT_SCRIPT_SK_REQUIRE:
    return RequireHolds(&plain, run);
  case EFFECT_SCRIPT_SK_BIND:
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    /* PG25 LAST_CARD: the monster is the one the run's Special Summon (an earlier step) puts out, so this gate passes; the
     * summon's own gate decides whether there is a monster to bind. */
    if ((plain.a2 & EFFECT_BIND_LAST_CARD) != 0)
      return TRUE;
    /* B1 PICKED: the target is the earlier SK_STAT_DELTA pick, whose own gate decides whether there is a monster. */
    if ((plain.a2 & EFFECT_BIND_PICKED) != 0)
      return TRUE;
    return CountTargetsForWho(&plain, run, EFFECT_ZONE_MONSTERS, 0) > 0;
  case EFFECT_SCRIPT_SK_REMOVE_COUNTER:
    /* Needs count counters on the owning card, so the Effect menu refuses it with none. */
    return run->source != NULL && EffectCounters_Get(run->source) >= plain.a2;
  case EFFECT_SCRIPT_SK_CHANGE_POSITION:
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    return CountPositionTargetsForWho(&plain, run) > 0;
  case EFFECT_SCRIPT_SK_TOKEN:
    return TokenStepHasTarget(&plain, run, monsterZoneFreed);
  case EFFECT_SCRIPT_SK_ATK_SCALE:
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    return CountAtkScaleTargetsForWho(&plain, run) > 0;
  case EFFECT_SCRIPT_SK_STAT_DELTA:
    return StatDeltaStepHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_STAT_COPY:
    return StatCopyStepHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT:
    /* A row fires only with at least one counted card (the same count the step makes). */
    if (plain.a0 > EFFECT_WHO_OPP || plain.a2 > EFFECT_WHO_BOTH)
      return FALSE;
    if (plain.a1 == EFFECT_ZONE_DECK || plain.a1 > EFFECT_ZONE_GRAVEYARD)
      return FALSE;
    return PerCountTotal(&plain, run) > 0;
  case EFFECT_SCRIPT_SK_FUSION_SUMMON:
    return EffectSkeleton_FusionSummonHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_EQUIP:
    /* A monster of who the Spell can equip now (face-up, not a god, spell-targetable). No target, no activation. */
    if (plain.a0 > EFFECT_WHO_BOTH)
      return FALSE;
    return CountTargetsForWho(&plain, run, EFFECT_ZONE_MONSTERS, SK_EQUIP_FLAGS) > 0;
  case EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE:
    /* No target: the gate always passes (the count is a duelist's skip, not a card). */
    return TRUE;
  case EFFECT_SCRIPT_SK_TAKE_CONTROL:
    return TakeControlStepHasTarget(&plain, run, monsterZoneFreed);
  case EFFECT_SCRIPT_SK_EXCAVATE_UNTIL:
    /* PG25 (Magical Merchant, Monster Gate): the Deck has a card and the destination has room (ExcavateStepHasTarget). */
    return ExcavateStepHasTarget(&plain, run, monsterZoneFreed);
  case EFFECT_SCRIPT_SK_SWAP_CONTROL:
    return SwapControlStepHasTarget(&plain, run);
  case EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY:
    /* The gate of a GY_IGNITION entry: the owner is still at its Graveyard index and the banish is not blocked. */
    return OwnerAtGraveyardIndex(run) && !GraveyardBanishBlocked();
  case EFFECT_SCRIPT_SK_DISCARD_SELF:
    /* The gate of a HAND_IGNITION entry: the owner is still in the hand. */
    return SourceInHand(run);
  case EFFECT_SCRIPT_SK_HAND_EXCHANGE:
    /* PG20 (Exchange): both hands hold a card (effect_skeleton_hand.c). */
    return EffectSkeleton_HandExchangeHasTarget(run);
  case EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK:
    /* PG20 (Painful Choice): the controller's Deck has plies to show and its hand has room (effect_skeleton_deck_pick.c). */
    return EffectSkeleton_DeckSelectOppPickHasTarget(&plain, run);
  default:
    return TRUE;
  }
}

u8 EffectSkeleton_StepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  return EffectSkeleton_StepHasTargetAfter(step, run, FALSE);
}

/* SK_TRIBUTE frees a zone of the controller's row when the row holds at least count tributable monsters. The tributes
 * are always the controller's (TributeOne reads run->controller), so the count is read from that row, as the gate does. */
static u8 TributeFreesMonsterZone(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 want = step->a2 == 0 ? 1 : step->a2;

  if (Effect_GlobalRuleActive(EFFECT_RULE_NO_TRIBUTES))
    return FALSE;

  return CountZonesFor(WhoDuelistAt(step->a0, 0, run->controller), EFFECT_ZONE_MONSTERS, step->filter, run, SK_FLAG_SKIP_GODS)
         >= want;
}

/* A step that leaves a zone of the controller's row free for a later step of the same entry (the model is boolean: at
 * least one zone): SK_SEND_SELF_TO_GY of the owning monster in that row, or an SK_TRIBUTE of count monsters from it. */
u8 EffectSkeleton_StepFreesMonsterZone(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 col;

  if (step == NULL || run == NULL || !IsValidTurnDuelist(run->controller))
    return FALSE;
  if (step->op == EFFECT_SCRIPT_SK_TRIBUTE)
    return TributeFreesMonsterZone(step, run);
  if (step->op != EFFECT_SCRIPT_SK_SEND_SELF_TO_GY)
    return FALSE;
  if (!SourceOnField(run))
    return FALSE;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gTurnZones[MonsterRowOf(run->controller)][col] == run->source)
      return TRUE;
  }
  return FALSE;
}

/* ---- trigger-entry ops -------------------------------------------------------------- */

/* Destroys the spell / trap that resolved. A missing or protected source does not fail the
 * effect (the rest of its script already ran); only a duel end is passed on. */
static enum DuelActionResult DestroySelfZone(const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  /* PG44: a zone that holds another card now (a Double Spell copy took its zone) is not this card: nothing to destroy. */
  if (run->source == NULL || run->source->id == CARD_NONE || run->source->id != run->cardId)
    return DUEL_ACTION_OK;

  result = Duel_DestroyZone(run->source, run->controller, TRUE);
  if (result == DUEL_ACTION_DUEL_OVER)
    return result;
  return DUEL_ACTION_OK;
}

/* SK_SKIP_DRAW_PHASE: a0 = who (SELF or OPP, relative to the controller) skips its next a2 Draw Phases.
 * The count is added to that duelist's counter (effect_skip_draw.c); a Draw Phase already passed is not affected,
 * because the counter is only read when the next Draw Phase starts. The AI batch simulation (gAiSimInBatch) does not
 * write it, so a simulated action leaves no skip behind (the counter is not in the sim's save/restore). */
static enum DuelActionResult SkipDrawPhaseOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 duelist;

  if (step->a0 > EFFECT_WHO_OPP || step->a2 == 0)
    return DUEL_ACTION_INVALID;
  if (gAiSimInBatch)
    return DUEL_ACTION_OK;

  duelist = FixedOf(WhoDuelistAt(step->a0, 0, run->controller));
  EffectSkipDraw_Add(duelist, step->a2);
  return DUEL_ACTION_OK;
}

/* SK_BIND with no binding (cancelled pick, or nothing to pick): the continuous spell has nothing to hold, so
 * it goes to its owner's graveyard. Duel_DestroyZone takes a turn-relative duelist (the same as DestroySelfZone),
 * and the owner of the spell is its controller. */
static enum DuelActionResult DestroyUnboundBinder(const struct EffectRunCtx *run)
{
  if (run->source == NULL || run->source->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  return Duel_DestroyZone(run->source, run->controller, TRUE);
}

/* One monster bound (cursor or automatic). Any result but OK ends the binder: a cancel or no target
 * destroys it, so a face-up binder always has a live binding. */
/* PG25 SK_BIND "target": "LAST_CARD": the monster the run last Special Summoned (LAST CARD's zone), if it still holds the card. */
static struct DuelCard *LastCardMonsterZone(const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  u8 fixedRow;
  u8 fixedCol;

  if (run == NULL || run->last == NULL || run->last->cardId == CARD_NONE)
    return NULL;
  zone = run->last->zone;
  if (zone == NULL || zone->id == CARD_NONE || zone->id != run->last->cardId)
    return NULL;
  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return NULL;
  return zone;
}

/* B1 SK_BIND "target": "PICKED": binds the monster the run's SK_STAT_DELTA pick chose (run->picked), still in its cell. END_OF_TURN
 * binds it to the Spell (BindChosenZone, the Spell resolving is the binder). TARGET_LEAVES makes a monster lock with no binder
 * (EffectBind_RecordMonsterLock). No binder is destroyed on a miss: the Spell goes at its own SK_DESTROY_SELF, and a monster has none. */
static enum DuelActionResult BindPickedTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  u8 fixedRow;
  u8 fixedCol;

  if (run->picked == NULL)
    return DUEL_ACTION_NO_TARGET;
  zone = *run->picked;
  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return DUEL_ACTION_NO_TARGET;
  if ((step->a2 & EFFECT_BIND_UNTIL_TARGET_LEAVES) != 0)
    return EffectBind_RecordMonsterLock(zone, EffectStep_RuleMask(step), EFFECT_BIND_UNTIL_TARGET_LEAVES)
        ? DUEL_ACTION_OK : DUEL_ACTION_NO_TARGET;
  return BindChosenZone(step, run, zone);
}

static enum DuelActionResult BindOneTarget(const struct EffectScriptStep *step,
                                           const struct EffectRunCtx *run, u8 askPlayer)
{
  enum DuelActionResult result;
  struct DuelCard *lastZone;

  if ((step->a2 & EFFECT_BIND_PICKED) != 0)
    return BindPickedTarget(step, run);

  if ((step->a2 & EFFECT_BIND_LAST_CARD) != 0) {
    lastZone = LastCardMonsterZone(run);
    /* INF20: a binder-less bind has no binder to destroy on a miss (the Spell is not on the field), so it returns at once. */
    if ((step->a2 & EFFECT_BIND_NO_BINDER) != 0)
      return lastZone == NULL ? DUEL_ACTION_NO_TARGET : BindLastCardNoBinder(step, run, lastZone);
    result = lastZone == NULL ? DUEL_ACTION_NO_TARGET : BindNotingLastCard(step, run, lastZone);
  } else {
    result = PickOneField(SK_ACT_BIND, EFFECT_ZONE_MONSTERS, askPlayer, step, run);
  }

  if (result == DUEL_ACTION_OK || result == DUEL_ACTION_DUEL_OVER || result == DUEL_ACTION_INVALID)
    return result;
  if (DestroyUnboundBinder(run) == DUEL_ACTION_DUEL_OVER)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_NO_TARGET;
}

/* One monster equipped (cursor or automatic). As BindOneTarget: any result but OK ends the Spell (a cancel or no target
 * destroys it), so a face-up equip Spell always has its link. */
static enum DuelActionResult EquipOneTarget(const struct EffectScriptStep *step,
                                            const struct EffectRunCtx *run, u8 askPlayer)
{
  enum DuelActionResult result = PickOneField(SK_ACT_EQUIP, EFFECT_ZONE_MONSTERS, askPlayer, step, run);

  if (result == DUEL_ACTION_OK || result == DUEL_ACTION_DUEL_OVER || result == DUEL_ACTION_INVALID)
    return result;
  if (DestroyUnboundBinder(run) == DUEL_ACTION_DUEL_OVER)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_NO_TARGET;
}

/* ---- control change run (SK_TAKE_CONTROL, SK_SWAP_CONTROL) -------------------------------------- */

/* One opponent monster taken (Duel_TakeControlZone). END_OF_TURN records it in a return slot first, outside the AI batch. */
static enum DuelActionResult TakeOneControlZone(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;
  u8 newRow;
  u8 newCol;
  u8 ownerFixed;
  u16 cardId;
  struct DuelCard *moved;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return DUEL_ACTION_NO_TARGET;

  ownerFixed = Duel_FixedDuelistForMonsterRow(fixedRow);
  cardId = zone->id;
  moved = Duel_TakeControlZone(zone, run->controller);
  if (moved == NULL)
    return DUEL_ACTION_NO_ZONE;

  /* PG25: a direct_attack take marks its return slot (EFFECT_CONTROL_DIRECT_BIT), which EffectSkeleton_TakenMonsterAttacksDirectly reads.
   * willChangeSides and unkTwo are left alone: the vanilla turn-end return reads willChangeSides. */
  if (TakeUntil(step) == EFFECT_TAKE_END_OF_TURN && !gAiSimInBatch
      && Duel_FindFixedMonsterZone(moved, &newRow, &newCol))
    EffectSkeleton_RecordControlReturn(newRow, newCol, cardId,
        (u8)(ownerFixed | (((step->s0 & EFFECT_TAKE_DIRECT_ATTACK) != 0) ? EFFECT_CONTROL_DIRECT_BIT : 0)));

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

/* SK_TAKE_CONTROL: a0 = OPP, a1 = EFFECT_STEP_PICK (count 1, the human picks by cursor, else the first target by ATK), a2 =
 * count (1 or EFFECT_COUNT_ALL), s0 = EFFECT_TAKE_*, filter. Stops when the controller's row is full. */
static enum DuelActionResult TakeControlOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                           u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct SkPick picks[SK_MAX_PICKS];
  struct DuelCard *zone;
  enum DuelActionResult result;
  u16 limit;
  u16 done = 0;
  u8 n;
  u8 m;
  u8 j;

  if (step->a0 != EFFECT_WHO_OPP || !CountLimit(step->a2, &limit))
    return DUEL_ACTION_INVALID;

  if (askPlayer && step->a2 == 1) {
    n = CollectPickCandidates(EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, step->filter, SK_TAKE_FLAGS, run, candidates);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    zone = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (zone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
    result = TakeOneControlZone(step, run, zone);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result != DUEL_ACTION_OK)
      return DUEL_ACTION_NO_TARGET;
    if (!gAiSimInBatch)
      UpdateDuelGfxExceptField();
    return DUEL_ACTION_OK;
  }

  m = BuildPicks(OtherDuelist(run->controller), EFFECT_ZONE_MONSTERS, picks);
  for (j = 0; j < m && done < limit; j++) {
    zone = picks[j].zone;
    if (!SlotMatches(zone->id, zone, step->filter, run, SK_TAKE_FLAGS))
      continue;
    if (TakeUntil(step) == EFFECT_TAKE_END_OF_TURN && !gAiSimInBatch && !EffectSkeleton_ControlReturnHasSlot())
      break;
    result = TakeOneControlZone(step, run, zone);
    if (result == DUEL_ACTION_DUEL_OVER)
      return result;
    if (result == DUEL_ACTION_NO_ZONE)
      break;
    if (result == DUEL_ACTION_OK)
      done++;
  }

  if (done == 0)
    return DUEL_ACTION_NO_TARGET;
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

/* SK_SWAP_CONTROL: the controller's monster (the owning card for EFFECT_SWAP_SELF, else a face-up monster the human picks, or
 * the automatic choice) trades control with one opponent monster (a1 EFFECT_STEP_PICK: the cursor, else automatic; filter).
 * The announcement and the row notifies are the same as Creature Swap's. */
static enum DuelActionResult SwapControlOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                           u8 askPlayer)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *mine;
  struct DuelCard *theirs;
  u16 mineId;
  u16 theirId;
  u8 mineRow;
  u8 mineCol;
  u8 theirRow;
  u8 theirCol;
  u8 n;

  if (step->a0 != EFFECT_WHO_OPP)
    return DUEL_ACTION_INVALID;

  if (step->s0 == EFFECT_SWAP_SELF) {
    if (!SourceInMonsterRow(run) || !SlotMatches(run->source->id, run->source, 0, run, SK_SWAP_FLAGS))
      return DUEL_ACTION_NO_TARGET;
    mine = run->source;
  } else if (askPlayer) {
    n = CollectPickCandidates(EFFECT_WHO_SELF, EFFECT_ZONE_MONSTERS, 0, SK_TAKE_FLAGS, run, candidates);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    mine = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (mine == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else {
    mine = AutoPickZone(EFFECT_WHO_SELF, EFFECT_ZONE_MONSTERS, 0, SK_TAKE_FLAGS, FALSE, run);
    if (mine == NULL)
      return DUEL_ACTION_NO_TARGET;
  }

  if (askPlayer) {
    n = CollectPickCandidates(EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, step->filter, SK_SWAP_FLAGS, run, candidates);
    if (n == 0)
      return DUEL_ACTION_NO_TARGET;
    theirs = EffectSkeleton_PlayerPickZone(candidates, n, run->source);
    if (theirs == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;
  } else {
    theirs = AutoPickZone(EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, step->filter, SK_SWAP_FLAGS, FALSE, run);
    if (theirs == NULL)
      return DUEL_ACTION_NO_TARGET;
  }

  if (!Duel_FindFixedMonsterZone(mine, &mineRow, &mineCol) || !Duel_FindFixedMonsterZone(theirs, &theirRow, &theirCol))
    return DUEL_ACTION_NO_TARGET;

  mineId = mine->id;
  theirId = theirs->id;
  Duel_SwapControlZones(mine, theirs);
  Duel_NotifyMonsterControlSwitched(mineId, theirRow);
  if (IsDuelOver() != TRUE)
    Duel_NotifyMonsterControlSwitched(theirId, mineRow);
  Duel_NotifyFixedMonsterRowChanged(mineRow);
  Duel_NotifyFixedMonsterRowChanged(theirRow);
  Duel_RefreshMonsterStatOverlays();
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}

/* ---- PG25: SK_EXCAVATE_UNTIL (Magical Merchant, Monster Gate) ---------------------------------------- */

/* The controller's undrawn Deck cards (the Deck's top is the first undrawn card). */
static u16 UndrawnDeckCount(u8 turnDuelist)
{
  u8 fixed = FixedOf(turnDuelist);
  u8 size = NumCardsInDeck(fixed);

  if (size <= gDuelDecks[fixed].cardsDrawn)
    return 0;
  return (u16)(size - gDuelDecks[fixed].cardsDrawn);
}

/* The excavate gate: the Deck holds a card. A HAND destination needs a free hand slot when a match exists (the match is added to the
 * hand); a SUMMON destination needs a free monster zone (monsterZoneFreed counts a zone an earlier SK_TRIBUTE frees). Without a match
 * the excavated cards all go to the Graveyard (the legacy Magical Merchant and Monster Gate), so no match passes the gate. */
static u8 ExcavateStepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 monsterZoneFreed)
{
  u8 turnDuelist;
  u8 dest = step->a1 & EFFECT_STEP_A1_MASK;

  if (step->a0 != EFFECT_WHO_SELF || !IsValidTurnDuelist(run->controller))
    return FALSE;
  turnDuelist = WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller);
  if (UndrawnDeckCount(turnDuelist) == 0)
    return FALSE;
  /* PG28 (Reasoning): no zone is needed to activate; a match with no room goes to the Graveyard (ExcavateUntilOp). */
  if (dest == EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED)
    return TRUE;
  if (dest == EFFECT_EXCAVATE_SUMMON)
    return monsterZoneFreed || FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(turnDuelist)]) >= 0;
  if (dest == EFFECT_EXCAVATE_HAND)
    return FindDeckIndex(turnDuelist, step->filter, run, 0) < 0 || CountEmptyHandZones(turnDuelist) > 0;
  return FALSE;
}

/* PG28 (Reasoning): the match goes to the Graveyard, not the field, when its Level is the declared Level (run->declared), or when it
 * cannot be Special Summoned (no free monster zone of the controller, or ArchlordKristya's lock). The legacy Reasoning did the same. */
static u8 ExcavateMatchToGraveyard(u8 turnDuelist, u16 cardId, const struct EffectRunCtx *run)
{
  u8 declared = run->declared != NULL ? *run->declared : 0;

  if (declared != 0 && gCardData_NEW[cardId].level == declared)
    return TRUE;
  if (ArchlordKristya_IsSpecialSummonLocked())
    return TRUE;
  return FirstEmptyZoneInRow(gTurnZones[MonsterRowOf(turnDuelist)]) < 0;
}

/* SK_DECLARE_LEVEL (PG28, Reasoning): a0 = who, OPP only. The declarer is the duelist opposite the controller. The human declares
 * with the picker when it is the human (the opponent of an activator) and the text is shown; the AI, a hidden text and the AI
 * simulation take a random Level. The Level is kept in the run (run->declared) for the excavate that follows. */
static enum DuelActionResult DeclareLevelOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 declarer;
  u8 level;

  if (step->a0 != EFFECT_WHO_OPP || !IsValidTurnDuelist(run->controller))
    return DUEL_ACTION_INVALID;
  declarer = FixedOf(WhoDuelistAt(EFFECT_WHO_OPP, 0, run->controller));
  if (declarer == DUEL_PLAYER && !gHideEffectText && !gAiSimInBatch)
    level = EffectDeclare_PlayerLevel();
  else
    level = EffectDeclare_RandomLevel();
  if (run->declared != NULL)
    *run->declared = level;
  return DUEL_ACTION_OK;
}

/* PG28 (Vampire Baby, SK_NOTE_BATTLE_KILL, ON_BATTLE_DESTROYS): the event's card (the battle-destroyed monster) is remembered for the
 * controller's Battle Phase end. Mandatory and no text (the Battle Phase end shows it). */
static enum DuelActionResult NoteBattleKillOp(const struct EffectRunCtx *run)
{
  u8 fixedDuelist;

  /* The battle-destroyed monster is the event's param (the loser's card id, EffectEvent_EmitBattleDestroys); eventCardId is the winner. */
  if (!IsValidTurnDuelist(run->controller) || run->eventParam == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  fixedDuelist = FixedOf(WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller));
  EffectBattlePhase_RememberKill(fixedDuelist, run->eventParam);
  return DUEL_ACTION_OK;
}

/* SK_EXCAVATE_UNTIL: the top of the controller's Deck is excavated until the first card that matches filter. Every card above the match
 * goes to the Graveyard (the mill), and the match goes to the hand (dest HAND) or is Special Summoned face-up in Attack Position
 * (dest SUMMON). With no match, the whole Deck goes to the Graveyard and nothing is added. The match is noted as LAST CARD. */
static enum DuelActionResult ExcavateUntilOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct EffectLastCard snap;
  struct DuelSummonOpts opts;
  enum DuelActionResult result;
  u8 dest = step->a1 & EFFECT_STEP_A1_MASK;
  u8 turnDuelist;
  u8 fixed;
  u8 flags;
  u16 undrawn;
  u16 above;
  u16 cardId;
  s16 index;

  if (step->a0 != EFFECT_WHO_SELF || !IsValidTurnDuelist(run->controller))
    return DUEL_ACTION_INVALID;
  if (dest != EFFECT_EXCAVATE_HAND && dest != EFFECT_EXCAVATE_SUMMON && dest != EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED)
    return DUEL_ACTION_INVALID;
  turnDuelist = WhoDuelistAt(EFFECT_WHO_SELF, 0, run->controller);
  fixed = FixedOf(turnDuelist);
  undrawn = UndrawnDeckCount(turnDuelist);
  if (undrawn == 0)
    return DUEL_ACTION_NO_TARGET;

  flags = dest != EFFECT_EXCAVATE_HAND ? SK_FLAG_SUMMONABLE : 0;
  index = FindDeckIndex(turnDuelist, step->filter, run, flags);
  above = index < 0 ? undrawn : (u16)(index - gDuelDecks[fixed].cardsDrawn);
  if (above > 0) {
    u16 i;

    result = Duel_MillTopDeckCards(turnDuelist, (u8)above, TRUE);
    if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    if (result != DUEL_ACTION_OK)
      return result;
    for (i = 0; i < above; i++)
      NotePriorMoved(run, turnDuelist);
  }
  if (index < 0) {
    if (!gAiSimInBatch)
      UpdateDuelGfxExceptField();
    return DUEL_ACTION_OK;
  }

  cardId = gDuelDecks[fixed].cards[gDuelDecks[fixed].cardsDrawn];
  if (dest == EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED && ExcavateMatchToGraveyard(turnDuelist, cardId, run)) {
    /* The match is the top undrawn card now (the cards above it were milled): mill it with the rest. */
    result = Duel_MillTopDeckCards(turnDuelist, 1, TRUE);
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    if (result == DUEL_ACTION_OK) {
      NotePriorMoved(run, turnDuelist);
      if (!gAiSimInBatch)
        UpdateDuelGfxExceptField();
    }
    return DUEL_ACTION_OK;
  }
  if (dest == EFFECT_EXCAVATE_HAND) {
    result = Duel_AddDeckCardToHand(turnDuelist, cardId, TRUE);
  } else {
    opts = Duel_DefaultSpecialSummonOpts(TRUE);
    result = Duel_SpecialSummonFromDeckFor(turnDuelist, turnDuelist, cardId, opts);
  }
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  if (result != DUEL_ACTION_OK)
    return result;
  NotePriorMoved(run, turnDuelist);
  EffectLastCard_Set(&snap, cardId, fixed);
  NoteLastCard(run, &snap);
  if (!gAiSimInBatch)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

u8 EffectSkeleton_IsSkeletonOp(u8 op)
{
  /* The range DRAW..ATK_SCALE, then the ops appended after it: SK_RETURN_TO_DECK, SK_CHANGE_LP_PER_COUNT, SK_FUSION_SUMMON,
   * SK_EQUIP, SK_SKIP_DRAW_PHASE, SK_TAKE_CONTROL, SK_SWAP_CONTROL, SK_BANISH_SELF_FROM_GY, SK_STAT_DELTA and SK_STAT_COPY. SK_COIN (between ATK_SCALE and RETURN_TO_DECK) is run
   * by the script runner, not here, so it is not listed. Every op appended after SK_ATK_SCALE must be listed here, or RunStep
   * returns DUEL_ACTION_INVALID for it (the bug SK_SKIP_DRAW_PHASE had until this list was extended).
   * tests/host/test_effect_skeleton_op_dispatch.py checks each enumerator against this function. */
  if (op == EFFECT_SCRIPT_SK_FUSION_SUMMON || op == EFFECT_SCRIPT_SK_EQUIP || op == EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE
      || op == EFFECT_SCRIPT_SK_TAKE_CONTROL || op == EFFECT_SCRIPT_SK_SWAP_CONTROL
      || op == EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY || op == EFFECT_SCRIPT_SK_STAT_DELTA
      || op == EFFECT_SCRIPT_SK_STAT_COPY || op == EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON
      || op == EFFECT_SCRIPT_SK_DISCARD_SELF || op == EFFECT_SCRIPT_SK_END_BATTLE_PHASE
      || op == EFFECT_SCRIPT_SK_WIN_COUNTDOWN || op == EFFECT_SCRIPT_SK_SET_FROM_HAND
      || op == EFFECT_SCRIPT_SK_HAND_EXCHANGE || op == EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK
      || op == EFFECT_SCRIPT_SK_ROLL_DIE || op == EFFECT_SCRIPT_SK_DICE_DUEL || op == EFFECT_SCRIPT_SK_TIMED_LOCK)
    return TRUE;
  /* PG28 (Reasoning, appended after SK_SET_LP). */
  if (op == EFFECT_SCRIPT_SK_DECLARE_LEVEL)
    return TRUE;
  /* PG28 (Vampire Baby, appended after SK_DECLARE_LEVEL). */
  if (op == EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL)
    return TRUE;
  /* PG25 (appended after SK_TIMED_LOCK, so the list above keeps its text). */
  if (op == EFFECT_SCRIPT_SK_EXCAVATE_UNTIL)
    return TRUE;
  /* PG26 (appended after SK_EXCAVATE_UNTIL). */
  if (op == EFFECT_SCRIPT_SK_SET_LP)
    return TRUE;
  /* PG43 (appended after SK_TIMED_WATCH). */
  if (op == EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF)
    return TRUE;
  /* PG44 (appended after SK_PAY_OR_DESTROY_SELF). */
  if (op == EFFECT_SCRIPT_SK_REVERT_FIELD || op == EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY)
    return TRUE;
  /* GB1 (appended after SK_COPY_SPELL_FROM_OPP_GY). */
  if (op == EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK)
    return TRUE;
  /* B3 (appended after SK_RETURN_SELF_TO_DECK). */
  if (op == EFFECT_SCRIPT_SK_DETACH_MATERIAL || op == EFFECT_SCRIPT_SK_SEND_FROM_DECK)
    return TRUE;
  /* INF5 (appended after SK_SEND_FROM_DECK). */
  if (op == EFFECT_SCRIPT_SK_SET_FROM_DECK)
    return TRUE;
  /* PG30 (appended after SK_SWAP_ATK_DEF). */
  if (op == EFFECT_SCRIPT_SK_TIMED_GRANT)
    return TRUE;
  /* PG31 (appended after SK_TIMED_GRANT). */
  if (op == EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD)
    return TRUE;
  /* INF17 (Ace of Sword, appended after SK_CHOICE). */
  if (op == EFFECT_SCRIPT_SK_SELECT)
    return TRUE;
  /* PG32 (Mask of Dispel). */
  if (op == EFFECT_SCRIPT_SK_MARK_TARGET)
    return TRUE;
  /* PG32 (Ground Collapse). */
  if (op == EFFECT_SCRIPT_SK_LOCK_ZONES)
    return TRUE;
  /* PG33 (Cost Down). */
  if (op == EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN)
    return TRUE;
  /* DT9 (Cyber Kirin). */
  if (op == EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN)
    return TRUE;
  /* PG37 (Levia-Dragon - Daedalus). */
  if (op == EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY)
    return TRUE;
  /* PG38 (Chaos Emperor Dragon - Envoy of the End). */
  if (op == EFFECT_SCRIPT_SK_SEND_ALL_TO_GY)
    return TRUE;
  /* PG29 (appended after SK_NOTE_BATTLE_KILL). */
  if (op == EFFECT_SCRIPT_SK_DECK_TO_TOP || op == EFFECT_SCRIPT_SK_SWAP_ATK_DEF)
    return TRUE;
  /* PG40 (De-Fusion, appended after SK_SEND_ALL_TO_GY). */
  if (op == EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK || op == EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS)
    return TRUE;
  /* PG42 (Guardian Eatos, Deck Destruction Virus). */
  if (op == EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY || op == EFFECT_SCRIPT_SK_TIMED_WATCH)
    return TRUE;
  return (op >= EFFECT_SCRIPT_SK_DRAW && op <= EFFECT_SCRIPT_SK_ATK_SCALE) || op == EFFECT_SCRIPT_SK_RETURN_TO_DECK
      || op == EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT;
}

/* The step runs (RunStepBody). PRIOR COUNT: the step's moved count is cleared first, and after a card-acting step it becomes
 * the run's prior count (0 when the step moved nothing). */
static enum DuelActionResult RunStepBody(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

enum DuelActionResult EffectSkeleton_RunStep(const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  if (run != NULL && run->prior != NULL) {
    run->prior->stepMoved = 0;
    run->prior->stepMovedFor[ACTIVE_DUELIST] = 0;
    run->prior->stepMovedFor[INACTIVE_DUELIST] = 0;
  }
  result = RunStepBody(step, run);
  if (step != NULL && run != NULL && run->prior != NULL && IsCardActingOp(step->op)) {
    run->prior->count = run->prior->stepMoved;
    run->prior->countFor[ACTIVE_DUELIST] = run->prior->stepMovedFor[ACTIVE_DUELIST];
    run->prior->countFor[INACTIVE_DUELIST] = run->prior->stepMovedFor[INACTIVE_DUELIST];
  }
  /* PG42: a discard step (SK_DISCARD, a cost SK_DISCARD_SELF) emits one ON_DISCARD per duelist that lost hand cards to it, with
   * the cards that step moved (NotePriorMoved counts them per turn duelist). A duel that ended in the step emits nothing. */
  if (step != NULL && run != NULL && run->prior != NULL
      && (step->op == EFFECT_SCRIPT_SK_DISCARD || step->op == EFFECT_SCRIPT_SK_DISCARD_SELF) && IsDuelOver() != TRUE) {
    EffectEvent_EmitDiscard(FixedOf(ACTIVE_DUELIST), run->prior->stepMovedFor[ACTIVE_DUELIST]);
    EffectEvent_EmitDiscard(FixedOf(INACTIVE_DUELIST), run->prior->stepMovedFor[INACTIVE_DUELIST]);
  }
  return result;
}

static enum DuelActionResult RunStepBody(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct EffectScriptStep plain;
  u8 askPlayer;
  u8 wantsPick;

  if (step == NULL || run == NULL)
    return DUEL_ACTION_INVALID;
  if (!IsValidTurnDuelist(run->controller))
    return DUEL_ACTION_INVALID;
  if (run->last != NULL)
    run->last->stepRecorded = FALSE;

  /* a1 may carry EFFECT_STEP_PICK; the ops below read the bare zone / mode from the copy. A pick step
   * takes exactly one target: the cursor when the human is asked, else PickOneField's automatic choice. */
  wantsPick = (step->a1 & EFFECT_STEP_PICK) != 0;
  askPlayer = ShouldAskPlayer(step, run);
  plain = *step;
  /* SK_STAT_DELTA's a1 holds EFFECT_STAT_DELTA_UNTIL_EOT (0x80), the bit EFFECT_STEP_PICK uses for the other ops: it is not a pick
   * there, so the mask must not strip it (PG21: Graceful Dice's one-shot change was read as a scan without it). */
  if (plain.op != EFFECT_SCRIPT_SK_STAT_DELTA)
    plain.a1 &= EFFECT_STEP_A1_MASK;
  step = &plain;

  /* "amount": "PER_PRIOR_COUNT" (SK_STAGE): the stage amount is the run's prior count. Zero moved is NO_TARGET. */
  if (plain.op == EFFECT_SCRIPT_SK_STAGE && plain.s0 == EFFECT_STAGE_PRIOR_COUNT) {
    if (run->prior == NULL || run->prior->count == 0)
      return DUEL_ACTION_NO_TARGET;
    plain.s0 = (s16)run->prior->count;
  }

  if (step->a0 & EFFECT_STEP_ATTACKER)
    return AttackerStep(step, run);
  if (step->a0 & EFFECT_STEP_THIS_CARD)
    return ThisCardStep(step, run);
  if (step->a0 & EFFECT_STEP_EVENT)
    return EventStep(step, run);

  switch (step->op) {
  case EFFECT_SCRIPT_SK_DRAW:
    /* who EVENT_CONTROLLER (PG24, Spirit of the Pot of Greed): the duelist that activated the event's Spell draws. */
    if (step->a0 == EFFECT_WHO_EVENT_CONTROLLER) {
      if (!IsValidTurnDuelist(run->eventDuelist))
        return DUEL_ACTION_NO_TARGET;
      return DrawFor(run->eventDuelist, step, run);
    }
    return ForEachWho(step, run, DrawFor);
  case EFFECT_SCRIPT_SK_CHANGE_LP:
    if (step->a0 == EFFECT_WHO_MARKED_CONTROLLER)
      return ChangeLpMarkedController(step, run);
    if (step->a0 == EFFECT_WHO_EVENT_CONTROLLER || step->a0 == EFFECT_WHO_EVENT_OWNER)
      return ChangeLpEventController(step, run);
    return ForEachWho(step, run, ChangeLpFor);
  case EFFECT_SCRIPT_SK_MILL:
    return ForEachWho(step, run, MillFor);
  case EFFECT_SCRIPT_SK_DISCARD:
    if (step->a1 & EFFECT_DISCARD_EVENT_CARD)
      return DiscardEventCard(step, run);
    if (wantsPick && step->a2 == EFFECT_COUNT_EVENT)
      return DiscardPickEventCount(step, run, askPlayer);
    if (wantsPick)
      return DiscardPick(step, run, askPlayer);
    return ForEachWho(step, run, DiscardFor);
  case EFFECT_SCRIPT_SK_DESTROY:
    /* DT4 (Blowback Dragon): "target": "LAST_CARD" destroys the card the SK_SELECT before it recorded. */
    if (step->s0 & EFFECT_STEP_LAST_TARGET)
      return DestroyLastCardTarget(run);
    /* DT4 (R - Righteous Justice): a pick with count FILTER_COUNT is one pick per matching monster (DestroyPickFilterCount). */
    if (wantsPick && step->a2 == EFFECT_COUNT_FILTER)
      return DestroyPickFilterCount(step, run, askPlayer);
    if (wantsPick && step->a1 <= EFFECT_ZONE_FIELD)
      return PickOneField(SK_ACT_DESTROY, step->a1, askPlayer, step, run);
    if (step->a1 == EFFECT_ZONE_MONSTERS && FilterHighestAtk(step->filter))
      return DestroyHighestAtk(step, run);
    return ForEachWho(step, run, DestroyFor);
  case EFFECT_SCRIPT_SK_RETURN_TO_HAND:
    if (step->a1 > EFFECT_ZONE_SPELL_TRAP)
      return DUEL_ACTION_INVALID;
    if (wantsPick)
      return PickOneField(SK_ACT_RETURN_TO_HAND, step->a1, askPlayer, step, run);
    return ForEachWho(step, run, ReturnFor);
  case EFFECT_SCRIPT_SK_RETURN_TO_DECK:
    if (step->a1 == EFFECT_ZONE_GRAVEYARD)
      return wantsPick ? ReturnGraveyardToDeckPicked(step, run, askPlayer) : DUEL_ACTION_INVALID;
    if (wantsPick)
      return step->a1 == EFFECT_ZONE_MONSTERS
          ? PickOneField(SK_ACT_RETURN_TO_DECK, EFFECT_ZONE_MONSTERS, askPlayer, step, run)
          : ReturnHandToDeckPick(step, run, askPlayer);
    if (step->a1 == EFFECT_ZONE_MONSTERS)
      return ForEachWho(step, run, ReturnMonsterToDeckFor);
    return ForEachWho(step, run, ReturnHandToDeckFor);
  case EFFECT_SCRIPT_SK_BANISH:
    if (wantsPick && step->a1 != EFFECT_ZONE_GRAVEYARD && step->a1 <= EFFECT_ZONE_FIELD)
      return PickOneField(SK_ACT_BANISH, step->a1, askPlayer, step, run);
    if (wantsPick && step->a1 == EFFECT_ZONE_GRAVEYARD)
      return BanishGraveyardPicked(step, run, askPlayer);
    return ForEachWho(step, run, BanishFor);
  case EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY:
    return SendLinkedEquipToGraveyard(run);
  case EFFECT_SCRIPT_SK_TIMED_WATCH:
    return TimedWatchOp(step, run);
  case EFFECT_SCRIPT_SK_SEARCH:
    /* INF17: "from" DECK and GRAVEYARD (Illusion Magic), one count over both zones. */
    if ((plain.a1 & EFFECT_SEARCH_FROM_GY) != 0)
      return SearchDeckThenGraveyard(step, run, askPlayer);
    /* wantsPick: RunStepBody strips EFFECT_STEP_PICK from plain.a1 before the switch. */
    if (wantsPick)
      return SearchPickedFromDeck(step, run, askPlayer);
    return SearchFromDeck(step, run);
  case EFFECT_SCRIPT_SK_SEND_FROM_DECK:
    return SendFromDeck(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_SET_FROM_DECK:
    return SetFromDeck(step, run);
  case EFFECT_SCRIPT_SK_ADD_FROM_GY:
    if (wantsPick || step->s0 == EFFECT_STEP_EXACT)
      return AddChosenFromGraveyard(step, run, askPlayer && wantsPick);
    return AddFromGraveyard(step, run);
  case EFFECT_SCRIPT_SK_SPECIAL_SUMMON:
    /* INF24: the copy above drops EFFECT_STEP_PICK, so a pick from both Graveyards (from_who BOTH) gets it back here. */
    if (wantsPick && SummonFromWhoOf(&plain) == EFFECT_WHO_BOTH) {
      struct EffectScriptStep pickStep = plain;

      pickStep.a1 |= EFFECT_STEP_PICK;
      return SpecialSummonFrom(&pickStep, run);
    }
    return SpecialSummonFrom(step, run);
  case EFFECT_SCRIPT_SK_STAGE:
    return StageOp(&plain, run, askPlayer, wantsPick);
  case EFFECT_SCRIPT_SK_STAGE_PER_COUNT:
    return StagePerCount(step, run);
  case EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT:
    return ChangeLpPerCount(step, run);
  case EFFECT_SCRIPT_SK_FUSION_SUMMON:
    return EffectSkeleton_FusionSummon(step, run);
  case EFFECT_SCRIPT_SK_EQUIP:
    return EquipOneTarget(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE:
    return SkipDrawPhaseOp(step, run);
  case EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE:
    if (step->a1 & EFFECT_DESTROY_END_LAST)
      return RecordDelayedDestroyLast(run);
    return ForEachWho(step, run, RecordDelayedDestroyFor);
  case EFFECT_SCRIPT_SK_BIND:
    return BindOneTarget(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_ADD_COUNTER:
    return AddCountersSelf(step, run);
  case EFFECT_SCRIPT_SK_REMOVE_COUNTER:
    return RemoveCountersSelf(step, run);
  case EFFECT_SCRIPT_SK_DESTROY_SELF:
    return DestroySelfZone(run);
  case EFFECT_SCRIPT_SK_ATK_SCALE:
    if (wantsPick)
      return AtkScalePickOne(step, run, askPlayer);
    return AtkScaleOp(step, run);
  case EFFECT_SCRIPT_SK_STAT_DELTA:
    return StatDeltaOp(step, run);
  case EFFECT_SCRIPT_SK_STAT_COPY:
    return StatCopyOp(step, run);
  case EFFECT_SCRIPT_SK_END_BATTLE_PHASE:
    /* PG18 (Negate Attack): the turn duelist's Battle Phase ends; Duel_CanMonsterDeclareAttackWithCachedRestrictions refuses the rest. */
    EffectBattlePhase_End();
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_WIN_COUNTDOWN:
    /* PG18 (Final Countdown): a countdown of a2 turns for the controller (the activation turn is the 1st). No free slot: nothing. */
    if (!EffectCountdown_Start(FixedOf(run->controller), (u8)step->a2))
      return DUEL_ACTION_NO_ZONE;
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_SET_FROM_HAND:
    /* PG20 (Dust Tornado): the optional Set of a Spell or Trap from the hand (effect_skeleton_hand.c). */
    return EffectSkeleton_SetFromHand(step, run);
  case EFFECT_SCRIPT_SK_HAND_EXCHANGE:
    return EffectSkeleton_HandExchange(run);
  case EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK:
    return EffectSkeleton_DeckSelectOppPick(step, run);
  case EFFECT_SCRIPT_SK_ROLL_DIE:
    return EffectSkeleton_RollDie(run);
  case EFFECT_SCRIPT_SK_DICE_DUEL:
    return EffectSkeleton_DiceDuel(run);
  case EFFECT_SCRIPT_SK_EXCAVATE_UNTIL:
    return ExcavateUntilOp(step, run);
  case EFFECT_SCRIPT_SK_DECLARE_LEVEL:
    return DeclareLevelOp(step, run);
  case EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL:
    return NoteBattleKillOp(run);
  case EFFECT_SCRIPT_SK_DECK_TO_TOP:
    return EffectSkeleton_DeckToTop(step, run);
  case EFFECT_SCRIPT_SK_SWAP_ATK_DEF:
    return SwapAtkDefOp(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_SELECT:
    return SelectLastOp(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK:
    /* PG40 (De-Fusion): the pick is always made (the cursor for the human, the automatic first candidate for the AI). */
    if (step->a0 != EFFECT_WHO_BOTH)
      return DUEL_ACTION_INVALID;
    return PickOneField(SK_ACT_RETURN_TO_EXTRA_DECK, EFFECT_ZONE_MONSTERS, askPlayer, step, run);
  case EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS:
    return EffectSkeleton_SummonMaterials(step, run);
  case EFFECT_SCRIPT_SK_TIMED_GRANT:
    /* PG30 (Charm of Shabti): the controller's monsters that match the filter get the rule mask until the turn boundary. */
    if (EffectStep_RuleMask(step) == 0)
      return DUEL_ACTION_INVALID;
    EffectTimedGrant_Set(Duel_FixedDuelistForTurnDuelist(run->controller), EffectStep_RuleMask(step), step->filter);
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_TIMED_LOCK:
    /* PG21 (Sasuke Samurai #2): the rules (step s0 mask) are locked for both duelists until the turn boundary. */
    if (EffectStep_RuleMask(step) == 0)
      return DUEL_ACTION_INVALID;
    /* PG38: "who" SELF (a1 EFFECT_TIMED_LOCK_SELF) locks only the controller's own cards and effects (gEffectTimedSelfLocks). */
    if (step->a1 == EFFECT_TIMED_LOCK_SELF)
      EffectTimedLocks_AddFor(Duel_FixedDuelistForTurnDuelist(run->controller), EffectStep_RuleMask(step));
    else
      EffectTimedLocks_Add(EffectStep_RuleMask(step));
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_NEGATE_ATTACK: {
    /* The attack was cancelled when its window opened (IsTrapTriggered TRUE, effect_trap_window.h). A negated attack uses up
     * the attacker's attack for the turn, so the attacker alone is locked for the rest of the turn (not its whole row, as the
     * legacy negate traps did with LockMonsterCardsInRow). The lock is isLocked; the extra-attack code clears it. */
    struct DuelCard *attackerZone = AttackerZone(run);

    if (attackerZone != NULL && attackerZone->id != CARD_NONE)
      attackerZone->isLocked = TRUE;
    return DUEL_ACTION_OK;
  }
  case EFFECT_SCRIPT_SK_TRIBUTE:
    return TributeCount(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_SEND_SELF_TO_GY:
    return SendSelfToGraveyard(run);
  case EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK:
    return ReturnSelfToDeckOp(run);
  case EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY:
    return SendFieldCardToGraveyard(step, run);
  case EFFECT_SCRIPT_SK_SEND_ALL_TO_GY:
    return SendAllToGraveyard(run);
  case EFFECT_SCRIPT_SK_REQUIRE:
    /* Gate only: EffectSkeleton_StepHasTarget checks it before any step runs. */
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_CHANGE_POSITION:
    return ChangePositionOp(step, run, askPlayer, wantsPick);
  case EFFECT_SCRIPT_SK_TOKEN:
    if (step->a0 > EFFECT_WHO_OPP)
      return DUEL_ACTION_INVALID;
    return SummonTokensFor(WhoDuelistAt(step->a0, 0, run->controller), step);
  case EFFECT_SCRIPT_SK_NEGATE:
    EffectEvent_RequestActivationNegate();
    return DUEL_ACTION_OK;
  case EFFECT_SCRIPT_SK_SET_LP:
    return SetLpOp(step, run);
  case EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF:
    return PayOrDestroySelfOp(step, run);
  case EFFECT_SCRIPT_SK_REVERT_FIELD:
    return RevertFieldOp();
  case EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY:
    return EffectSkeleton_CopySpellFromOppGy(run);
  case EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD:
    return EffectSkeleton_SwapDeckGraveyard(step, run);
  case EFFECT_SCRIPT_SK_MARK_TARGET:
    return MarkTargetOp(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_LOCK_ZONES:
    return LockZonesOp(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN:
    return LevelDeltaHandTurnOp(step, run);
  case EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN:
    return NoEffectDamageThisTurnOp(step, run);
  case EFFECT_SCRIPT_SK_TAKE_CONTROL:
    return TakeControlOp(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_SWAP_CONTROL:
    return SwapControlOp(step, run, askPlayer);
  case EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY:
    return BanishSelfFromGraveyard(run);
  case EFFECT_SCRIPT_SK_DISCARD_SELF:
    return DiscardSelfFromHand(run);
  case EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON:
    /* The controller's one extra Normal Summon or Set this turn (the Double Summon state, code_803F02C_hooks.c). */
    EnableDoubleSummonForTurn();
    return DUEL_ACTION_OK;
  default:
    return DUEL_ACTION_INVALID;
  }
}

/* ---- filter matching ---------------------------------------------------------------- */

/* "atk_max_lp": a face-up or face-down field monster whose final ATK is at or below the LP of the duelist who controls it. */
static u8 AtkAtOrBelowControllerLp(const struct DuelCard *zone)
{
  struct DuelCard *field = (struct DuelCard *)zone;
  u8 fixedRow;
  u8 col;
  u8 fixedDuelist;

  if (zone == NULL || !Duel_FindFixedMonsterZone(field, &fixedRow, &col))
    return FALSE;
  fixedDuelist = fixedRow == Duel_FixedMonsterRowForDuelist(DUEL_PLAYER) ? DUEL_PLAYER : DUEL_OPPONENT;
  return (s32)Duel_GetZoneFinalAtk(field) <= (s32)gDuelLifePoints[fixedDuelist];
}

/* "attack_only": a face-up monster in a monster zone that is not in Defense Position. Only a field cell can match: a hand, Deck
 * or Graveyard candidate has no fixed monster cell, so it is refused here. */
static u8 IsAttackOnlyZone(const struct DuelCard *zone)
{
  struct DuelCard *field = (struct DuelCard *)zone;
  u8 fixedRow;
  u8 col;

  if (zone == NULL || !Duel_FindFixedMonsterZone(field, &fixedRow, &col))
    return FALSE;
  return EffectZone_IsFaceUpForEffects(zone) && !zone->isDefending;
}

/* "face_down_only": a field cell (a monster cell or a Spell & Trap cell) that is not face-up for effects: a Set monster, or a
 * face-down Spell or Trap. A hand, Deck or Graveyard candidate is no field cell, so it never matches. */
static u8 IsFaceDownFieldZone(const struct DuelCard *zone)
{
  struct DuelCard *field = (struct DuelCard *)zone;
  u8 fixedRow;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedZone(field, &fixedRow, &col))
    return FALSE;
  return !EffectZone_IsFaceUpForEffects(zone);
}

/* "defense_only": a face-up or Set monster in a monster cell that is in Defense Position (isDefending). A Spell & Trap cell and
 * every other candidate never match. */
static u8 IsDefenseMonsterZone(const struct DuelCard *zone)
{
  struct DuelCard *field = (struct DuelCard *)zone;
  u8 fixedRow;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedMonsterZone(field, &fixedRow, &col))
    return FALSE;
  return zone->isDefending != 0;
}

/* PG25 "normal_summonable": a monster that can be Normal Summoned or Set: color NORMAL or EFFECT, and not a card the hand
 * placement refuses as special-summon-only (CardRequiresSpecialSummonOnly, code_8043EF4_hooks.c, the same list the player's and
 * the AI's placement use). */
static u8 IsNormalSummonableCard(u16 cardId)
{
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  SetCardInfo(cardId);
  if (gCardInfo.color != COLOR_NORMAL && gCardInfo.color != COLOR_EFFECT)
    return FALSE;
  return !CardRequiresSpecialSummonOnly(cardId);
}

/* PG37 "atk_le_last" (Armed Dragon LV5): the card is a monster whose base ATK is at or below LAST CARD's base ATK (a monster LAST
 * CARD). No monster LAST CARD: FALSE. The base ATK is the card data, as the legacy destroy read it. */
static u8 AtkLeLastHolds(u16 cardId, const struct EffectRunCtx *run)
{
  if (run == NULL || run->last == NULL || run->last->cardId == CARD_NONE || !run->last->isMonster)
    return FALSE;
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  return gCardData_NEW[cardId].atk <= run->last->atk;
}

/* PG37 atk_le_last gate (SK_DESTROY, no LAST CARD yet): the gate holds when some monster in the controller's hand, taken as the
 * LAST CARD of the discard before it, has a target of the rest of the filter. One probe run per hand monster. */
static u8 AtkLeLastGateHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 col;

  if (!IsValidTurnDuelist(run->controller))
    return FALSE;
  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    struct DuelCard *zone = ExpandedHand_ZoneAtHandRow(gTurnHands[run->controller], col);
    struct EffectRunCtx probe;
    struct EffectLastCard fake;

    if (zone == NULL || zone->id == CARD_NONE || GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
      continue;
    probe = *run;
    EffectLastCard_Set(&fake, zone->id, FixedOf(run->controller));
    probe.last = &fake;
    if (CountTargetsForWho(step, &probe, EFFECT_ZONE_MONSTERS, SK_FLAG_SKIP_GODS) > 0)
      return TRUE;
  }
  return FALSE;
}

/* INF17 "atk_lt_source" (Elemental HERO Thunder Giant): the card is a monster whose ORIGINAL ATK (card data) is below the source's
 * CURRENT final ATK. No source zone: FALSE. Duel_GetZoneFinalAtk fills gCardInfo, so the caller reads nothing from it afterwards. */
static u8 AtkBelowSourceHolds(u16 cardId, const struct EffectRunCtx *run)
{
  if (run == NULL || run->source == NULL || run->source->id == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  return gCardData_NEW[cardId].atk < Duel_GetZoneFinalAtk(run->source);
}

/* PG25 "level_rel_last": the card is a monster whose base Level is LAST CARD's base Level + levelRel. No monster LAST CARD: FALSE. */
static u8 LevelRelLastHolds(const struct EffectFilter *filter, u16 cardId, const struct EffectRunCtx *run)
{
  if (run == NULL || run->last == NULL || run->last->cardId == CARD_NONE || !run->last->isMonster)
    return FALSE;
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  SetCardInfo(cardId);
  return (s32)gCardInfo.level == (s32)run->last->level + (s32)filter->levelRel;
}

/* PG44 "level_lt_last" (Pandemonium's search): the card is a monster whose base Level is below LAST CARD's base Level. No monster LAST
 * CARD: FALSE. */
static u8 LevelBelowLastHolds(u16 cardId, const struct EffectRunCtx *run)
{
  if (run == NULL || run->last == NULL || run->last->cardId == CARD_NONE || !run->last->isMonster)
    return FALSE;
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  SetCardInfo(cardId);
  return (s32)gCardInfo.level < (s32)run->last->level;
}

/* PG25: TRUE when the controller's Deck holds a card that matches filterIndex, with lastCardId as LAST CARD (the level relation of
 * the filter reads it). Used for a tribute candidate (deck_level_rel), and for the Special Summon gate of level_rel_last, which has
 * no LAST CARD yet: each monster of the controller stands in for the tributed one. */
static u8 DeckHoldsWithLast(u16 filterIndex, u16 lastCardId, const struct EffectRunCtx *run)
{
  struct EffectRunCtx probe;
  struct EffectLastCard fake;

  if (run == NULL || !IsValidTurnDuelist(run->controller) || lastCardId == CARD_NONE)
    return FALSE;
  probe = *run;
  EffectLastCard_Set(&fake, lastCardId, FixedOf(run->controller));
  probe.last = &fake;
  return FindDeckIndex(run->controller, filterIndex, &probe, SK_FLAG_SUMMONABLE) >= 0;
}

/* PG25 (Insect Imitation): the summon gate of a level_rel_last Special Summon with no LAST CARD yet. The tribute (an earlier
 * SK_TRIBUTE, with the same deck_level_rel check) takes one of the controller's monsters, so the gate holds when some monster of
 * the controller has a Deck match at its Level + levelRel. The tribute gate is still needed (it AND-s with this one). */
static u8 LevelRelSummonGateHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  u8 col;

  if (!IsValidTurnDuelist(run->controller))
    return FALSE;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[MonsterRowOf(run->controller)][col];
    if (zone != NULL && zone->id != CARD_NONE && DeckHoldsWithLast(step->filter, zone->id, run))
      return TRUE;
  }
  return FALSE;
}

u8 EffectFilter_MatchCard(u16 filterIndex, u16 cardId, const struct DuelCard *zone,
                          const struct EffectRunCtx *run)
{
  const struct EffectFilter *filter = EffectFilter_Get(filterIndex);
  u8 group;
  u8 needInfo;

  if (filter == NULL || cardId == CARD_NONE)
    return FALSE;
  if (filter->cardId != CARD_NONE && filter->cardId != cardId)
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_FACE_UP_ONLY) && !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_EXCLUDE_SELF) && zone != NULL && run != NULL
      && run->source != NULL && zone == run->source)
    return FALSE;
  /* except_self_name: any zone (Deck and GY included) of the card with the effect's own card id is out. */
  if ((filter->flags & EFFECT_FILTER_EXCEPT_SELF_NAME) && run != NULL && run->cardId != CARD_NONE
      && cardId == run->cardId)
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_ATK_MAX_LP) && !AtkAtOrBelowControllerLp(zone))
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_ATTACK_ONLY) && !IsAttackOnlyZone(zone))
    return FALSE;
  /* "exclude_token": the Token monsters (DT6: MOON_TOKEN, REPTILIANNE_TOKEN and WICKED_TOKEN, the Token cards of the card data). */
  if ((filter->flags & EFFECT_FILTER_EXCLUDE_TOKEN)
      && (cardId == MOON_TOKEN || cardId == REPTILIANNE_TOKEN || cardId == WICKED_TOKEN))
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_FACE_DOWN_ONLY) && !IsFaceDownFieldZone(zone))
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_DEFENSE_ONLY) && !IsDefenseMonsterZone(zone))
    return FALSE;
  /* An id-set key: the candidate's card id is in the set (compiled by the generator from the card data). */
  if ((filter->flags & EFFECT_FILTER_HAS_ID_SET) && !EffectIdSet_Contains(filter->idSet, cardId))
    return FALSE;
  if ((filter->flags & EFFECT_FILTER_SPECIAL_SUMMONED) && !EffectSpecialSummon_Get(zone))
    return FALSE;

  group = (u8)GetTypeGroup(cardId);
  switch (filter->cardKind) {
  case EFFECT_FILTER_KIND_ANY:
    break;
  case EFFECT_FILTER_KIND_MONSTER:
    /* PG32: a Trap in monster form (Embodiment of Apophis) is a monster on the field (the legacy Coffin Seller counted it). */
    if (group != TYPE_GROUP_MONSTER && !(zone != NULL && zone->id == EMBODIMENT_OF_APOPHIS
                                         && EmbodimentOfApophisZoneIsMonsterForm(zone)))
      return FALSE;
    break;
  case EFFECT_FILTER_KIND_SPELL:
    if (group != TYPE_GROUP_SPELL)
      return FALSE;
    break;
  case EFFECT_FILTER_KIND_TRAP:
    if (group != TYPE_GROUP_TRAP)
      return FALSE;
    break;
  case EFFECT_FILTER_KIND_SPELL_OR_TRAP:
    if (group != TYPE_GROUP_SPELL && group != TYPE_GROUP_TRAP)
      return FALSE;
    break;
  default:
    return FALSE;
  }

  needInfo = (filter->flags & (EFFECT_FILTER_HAS_TYPE | EFFECT_FILTER_HAS_TYPES | EFFECT_FILTER_HAS_ATTRIBUTE
                               | EFFECT_FILTER_HAS_COLOR)) != 0
      || filter->levelMin != 0 || filter->levelMax != 0xFF
      || filter->atkMin != 0 || filter->atkMax != 0xFFFF
      || filter->defMin != 0 || filter->defMax != 0xFFFF;
  if (needInfo) {
    /* Base card data: the "no min / no max" sentinels make these range checks total. */
    SetCardInfo(cardId);
    if ((filter->flags & EFFECT_FILTER_HAS_TYPE) && gCardInfo.type != filter->type)
      return FALSE;
    if ((filter->flags & EFFECT_FILTER_HAS_TYPES) && (filter->typeMask & (1u << gCardInfo.type)) == 0)
      return FALSE;
    if ((filter->flags & EFFECT_FILTER_HAS_ATTRIBUTE) && gCardInfo.attribute != filter->attribute)
      return FALSE;
    if ((filter->flags & EFFECT_FILTER_HAS_COLOR) && gCardInfo.color != filter->color)
      return FALSE;
    if (gCardInfo.level < filter->levelMin || gCardInfo.level > filter->levelMax)
      return FALSE;
    if (gCardInfo.atk < filter->atkMin || gCardInfo.atk > filter->atkMax)
      return FALSE;
    if (gCardInfo.def < filter->defMin || gCardInfo.def > filter->defMax)
      return FALSE;
  }

  if (filter->nameContains != NULL && !Duel_CardNameContains(cardId, filter->nameContains))
    return FALSE;
  /* PG25 keys (after the static checks, so the card data is loaded for the level and color reads). */
  if ((filter->flags & EFFECT_FILTER_NORMAL_SUMMONABLE) && !IsNormalSummonableCard(cardId))
    return FALSE;
  if ((filter->flags2 & EFFECT_FILTER2_LEVEL_REL_LAST) && !LevelRelLastHolds(filter, cardId, run))
    return FALSE;
  if ((filter->flags2 & EFFECT_FILTER2_ATK_LE_LAST) && !AtkLeLastHolds(cardId, run))
    return FALSE;
  if ((filter->flags2 & EFFECT_FILTER2_LEVEL_LT_LAST) && !LevelBelowLastHolds(cardId, run))
    return FALSE;
  if ((filter->flags2 & EFFECT_FILTER2_DECK_LEVEL_REL) && !DeckHoldsWithLast(filter->subFilter, cardId, run))
    return FALSE;
  /* PG39 extra_level_rel (Metamorphosis): the candidate's Level has an active Extra Deck match (effect_skeleton_extra.c). */
  if ((filter->flags2 & EFFECT_FILTER2_EXTRA_LEVEL_REL) && !ExtraHoldsWithLast(filter->subFilter, cardId, run))
    return FALSE;
  /* PG26 owned_by_self (Monster Recovery): a card the controller holds for the opponent is no match. */
  if ((filter->flags2 & EFFECT_FILTER2_OWNED_BY_SELF) && !EffectSkeleton_ZoneOwnedBySelf(zone))
    return FALSE;
  /* PG29 spell_kind FIELD (An Owl of Luck): a Field Spell card, the canonical test (FieldBarrier_IsFieldSpellCard). */
  if ((filter->flags2 & EFFECT_FILTER2_FIELD_SPELL) && !FieldBarrier_IsFieldSpellCard(cardId))
    return FALSE;
  /* B1 atk_final_max 0 (Reptilianne Viper, Hydra): a field monster whose current final ATK is zero. */
  if ((filter->flags2 & EFFECT_FILTER2_FINAL_ATK_ZERO)
      && (zone == NULL || Duel_GetZoneFinalAtk((struct DuelCard *)zone) != 0))
    return FALSE;
  /* INF3 "tuner" (Viper's Rebirth: non-Tuner): the Tuner flag of the card data (Card_IsTuner). */
  if ((filter->flags2 & EFFECT_FILTER2_TUNER) && !Card_IsTuner(cardId))
    return FALSE;
  if ((filter->flags2 & EFFECT_FILTER2_NON_TUNER) && Card_IsTuner(cardId))
    return FALSE;
  /* INF17 atk_lt_source (Thunder Giant): last, because Duel_GetZoneFinalAtk overwrites gCardInfo. */
  if ((filter->flags2 & EFFECT_FILTER2_ATK_LT_SOURCE) && !AtkBelowSourceHolds(cardId, run))
    return FALSE;
  /* DT8a battled_this_turn (Turbo Booster): the zone's cell has the BATTLED mark (a hand, Deck or GY candidate reads FALSE). */
  if ((filter->flags2 & EFFECT_FILTER2_BATTLED_THIS_TURN) && !EffectCellGb_Battled(zone))
    return FALSE;

  return TRUE;
}

u8 EffectFilter_MatchCardOwnedBy(u16 filterIndex, u16 cardId, const struct DuelCard *zone, u16 ownerCardId)
{
  struct EffectRunCtx run;

  run.controller = ACTIVE_DUELIST;
  run.cardId = ownerCardId;
  run.source = NULL;
  run.attacker = NULL;
  run.attackerFromEvent = FALSE;
  run.eventZone = NULL;
  run.eventCardId = CARD_NONE;
  run.eventDuelist = 0xFF;
  run.eventParam = 0;
  run.eventBattled = FALSE;
  run.summonFixed = 0xFF;
  run.last = NULL;
  run.prior = NULL;
  run.die = NULL;
  run.declared = NULL;
  run.picked = NULL;
  run.gyFixed = 0xFF;
  run.gyIndex = 0xFF;
  return EffectFilter_MatchCard(filterIndex, cardId, zone, &run);
}
