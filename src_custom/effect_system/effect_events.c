#include "global.h"
#include "common-chax.h"
#include "ancient_gear_drill.h"
#include "ancient_gear_factory.h"
#include "berserker_soul.h"
#include "chain_summoning.h"
#include "cold_wave.h"
#include "contact_gate.h"
#include "dark_fusion.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "card.h"
#include "effect_atk_scale.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "en_engage_neo_space.h"
#include "effect_events.h"
#include "effect_global_rules.h"
#include "effect_attack_lock.h"
#include "ai_sim.h"
#include "effect.h"
#include "expanded_card_hand.h"
#include "effect_skeleton.h"
#include "effect_battle_phase.h"
#include "effect_cell_battle_kill.h"
#include "amazoness_empress.h"
#include "evil_assault.h"
#include "forbidden_chalice.h"
#include "forbidden_dress.h"
#include "fusion_deployment.h"
#include "fusion_destiny.h"
#include "hidden_temples_of_necrovalley.h"
#include "parallel_world_fusion.h"
#include "second_coin_toss.h"
#include "supreme_kings_castle.h"
#include "destined_rivals.h"
#include "meteorain.h"
#include "harpies_feather_storm.h"
#include "harpie_lady_elegance_lock.h"
#include "alector_sovereign_of_birds.h"
#include "el_shaddoll_winda.h"
#include "amazoness_scouts.h"
#include "el_shaddoll_wendigo.h"
#include "babycerasaurus.h"
#include "morphtronic_cameran.h"
#include "mucus_yolk.h"
#include "spell_effects.h"
#include "green_baboon_defender_of_the_forest.h"
#include "crimson_blader.h"
#include "destiny_hero_captain_tenacious.h"
#include "aroma_lp_gain.h"
#include "destiny_hero_dreamer.h"
#include "necrovalley_temple.h"
#include "ancient_gear_megaton_golem.h"
#include "el_shaddoll_wendigo.h"
#include "blue_eyes_jet_dragon.h"
#include "harpie_conductor.h"
#include "cyber_slash_harpie_lady.h"
#include "harpie_perfumer.h"

extern EffectEventHandler gEffectEventHandlers[EFFECT_EVENT_COUNT][EFFECT_EVENT_MAX_SUBSCRIBERS];
extern u8 gEffectEventHandlerCounts[EFFECT_EVENT_COUNT];
extern u16 gEffectOptUsedIds[EFFECT_OPT_MAX_CARDS];
extern u8 gEffectOptUsedCount;
extern u8 gEffectActivationNegated;

void DestinyHeroFearMonger_EnsureInit(void);
void DestinyHeroCaptainTenacious_EnsureInit(void);
void TheWhiteStoneOfAncients_EnsureInit(void);
void AmazonessEmpress_EnsureInit(void);
void EvilHeroDarkestKnight_EnsureInit(void);
void CuriousTheLightswornDominion_EnsureInit(void);
void DarkMagicianDestroyRevive_EnsureInit(void);
void ElderEntityNorden_EnsureInit(void);
void GladiatorBeastDarius_EnsureInit(void);
void EvilHeroViciousClaws_EnsureInit(void);
/* BATCH10 */
void CrossKeeper_EnsureInit(void);
void DestinyHeroDenier_EnsureInit(void);
void ShaddollDragon_EnsureInit(void);

static u8 sEffectEventsInited APPEND_DATA = {0};

static void EffectEvent_OnFieldChangeHandler(const struct EffectEvent *ev)
{
  (void)ev;

  HiddenTemplesOfNecrovalley_CheckAfterFieldChange();

  /* Rivalry / Ring text flips skip AI-sim (gHideEffectText). */
  if (gHideEffectText)
    return;

  Duel_CheckRivalryOfWarlordsAfterFieldChange();
}

void EffectEvent_EnsureInit(void)
{
  if (sEffectEventsInited)
    return;

  sEffectEventsInited = TRUE;
  EffectEvent_Subscribe(EFFECT_EVENT_ON_FIELD_CHANGE, EffectEvent_OnFieldChangeHandler);
  DestinyHeroFearMonger_EnsureInit();
  DestinyHeroCaptainTenacious_EnsureInit();
  TheWhiteStoneOfAncients_EnsureInit();
  AmazonessEmpress_EnsureInit();
  EvilHeroDarkestKnight_EnsureInit();
  MorphtronicCameran_EnsureInit();
  MucusYolk_EnsureInit();
  Babycerasaurus_EnsureInit();
  GreenBaboon_EnsureInit();
  AromaLpGain_EnsureInit();
  NecrovalleyTemple_EnsureInit();
  CuriousTheLightswornDominion_EnsureInit();
  DarkMagicianDestroyRevive_EnsureInit();
  ElderEntityNorden_EnsureInit();
  GladiatorBeastDarius_EnsureInit();
  EvilHeroViciousClaws_EnsureInit();
  DestinyHeroDreamer_EnsureInit();
  AncientGearMegatonGolem_EnsureInit();
  ElShaddollWendigo_EnsureInit();
  BlueEyesJetDragon_EnsureInit();
  /* Damage-calc ATK boosts: Effect_DispatchEvent → sEffectsExtra CONTINUOUS. */
  /* BATCH10 */
  CrossKeeper_EnsureInit();
  DestinyHeroDenier_EnsureInit();
  ShaddollDragon_EnsureInit();
  /* BATCH11 */
  HarpieConductor_EnsureInit();
  CyberSlashHarpieLady_EnsureInit();
  HarpiesFeatherStorm_EnsureInit();
}

void EffectEvent_Subscribe(u8 eventId, EffectEventHandler handler)
{
  u8 i;
  u8 n;

  if (eventId >= EFFECT_EVENT_COUNT || handler == NULL)
    return;

  n = gEffectEventHandlerCounts[eventId];
  for (i = 0; i < n; i++) {
    if (gEffectEventHandlers[eventId][i] == handler)
      return;
  }

  if (n >= EFFECT_EVENT_MAX_SUBSCRIBERS)
    return;

  gEffectEventHandlers[eventId][n] = handler;
  gEffectEventHandlerCounts[eventId] = n + 1;
}

void EffectEvent_Emit(const struct EffectEvent *ev)
{
  u8 i;
  u8 n;

  EffectEvent_EnsureInit();

  if (ev == NULL || ev->type >= EFFECT_EVENT_COUNT)
    return;

  /* Registered Effects (TRIGGER / CONTINUOUS) — YGOPRO-style by code. */
  Effect_DispatchEvent(ev);

  n = gEffectEventHandlerCounts[ev->type];
  for (i = 0; i < n; i++) {
    if (gEffectEventHandlers[ev->type][i] != NULL)
      gEffectEventHandlers[ev->type][i](ev);
  }
}

static void EmitWithFlags(u8 eventId, u16 cardId, struct DuelCard *zone, u8 flags)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  ev.type = eventId;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = 0xFF;
  ev.flags = flags;
  ev.param = 0;
  ev.zone = zone;

  if (zone != NULL && Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
    if (Duel_IsFixedMonsterRow(fixedRow))
      ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);
    else
      ev.controller = GetDuelistForZone(zone);
  }

  EffectEvent_Emit(&ev);
}

void EffectEvent_EmitSimple(u8 eventId, u16 cardId, struct DuelCard *zone)
{
  EmitWithFlags(eventId, cardId, zone, 0);
}

void EffectEvent_EmitBattleDestroyed(u16 cardId, struct DuelCard *zone, u8 asDefender)
{
  EmitWithFlags(EFFECT_EVENT_ON_BATTLE_DESTROY, cardId, zone,
                asDefender ? EFFECT_EVENT_BATTLE_DESTROYED_AS_DEFENDER : 0);
}

void EffectEvent_EmitSummon(u16 cardId, struct DuelCard *zone, u8 modeBits)
{
  /* PG24: a face-up summon marks the monster (Yata-Garasu's SUMMONED_OR_FLIPPED_THIS_TURN). A Set is not marked. */
  if (zone != NULL && zone->id == cardId && EffectZone_IsFaceUpForEffects(zone))
    EffectMark_SummonedOrFlipped(zone);
  EmitWithFlags(EFFECT_EVENT_ON_SUMMON, cardId, zone, modeBits);
}

static u16 ClampEventParam(s32 value)
{
  if (value < 0)
    return 0;
  if (value > 0xFFFF)
    return 0xFFFF;
  return (u16)value;
}

void EffectEvent_EmitLpChange(u8 fixedDuelist, s32 delta, u8 flags)
{
  struct EffectEvent ev;
  u32 mag;

  if (delta == 0 || fixedDuelist > DUEL_OPPONENT || gAiSimInBatch)
    return;

  if (delta < 0)
    mag = (u32)(-delta);
  else
    mag = (u32)delta;
  if (mag > 0xFFFF)
    mag = 0xFFFF;

  ev.type = (delta > 0) ? EFFECT_EVENT_ON_LP_GAIN : EFFECT_EVENT_ON_LP_LOSS;
  ev.cardId = CARD_NONE;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = fixedDuelist;
  ev.flags = flags;
  ev.param = (u16)mag;
  ev.zone = NULL;
  EffectEvent_Emit(&ev);
}

/* PG28 (Drop Off): the Draw Phase normal draw runs as a window (BeginDrawPhaseNormalDraws .. EndDrawPhaseNormalDraws). Set
 * while it runs, so a draw that is not the normal draw is not noted (the draw code notes the card with
 * EffectEvent_NoteDrawPhaseCard, and the Draw Phase event takes it). The note lives in the RAM map (gEffectDrawNote*). */
/* gDrawPhaseNormalDrawActive, gEffectDrawNoteFixed (0xFF = no note; else the drawn card's fixed duelist) and
 * gEffectDrawNoteHandSlot are EWRAM in asm/ram_map_ewram.s. */
extern u8 gEffectDrawNoteFixed;
extern u8 gEffectDrawNoteHandSlot;

void BeginDrawPhaseNormalDraws(void)
{
  gDrawPhaseNormalDrawActive = TRUE;
  gEffectDrawNoteFixed = 0xFF;
}

void EndDrawPhaseNormalDraws(void)
{
  gDrawPhaseNormalDrawActive = FALSE;
}

void EffectEvent_NoteDrawPhaseCard(u8 fixedDuelist, u8 handSlot)
{
  if (!gDrawPhaseNormalDrawActive || fixedDuelist > DUEL_OPPONENT)
    return;
  gEffectDrawNoteFixed = fixedDuelist;
  gEffectDrawNoteHandSlot = handSlot;
}

/* ON_DRAW (see effect_events.h): one event per draw action, the drawer's fixed duelist. Not in the AI simulation. A Draw Phase
 * normal draw also names the drawn card (cardId, zone = its hand zone) when the draw code noted it. */
void EffectEvent_EmitDraw(u8 drawerFixedDuelist, u8 count, u8 flags)
{
  struct EffectEvent ev;
  struct DuelCard *drawnZone = NULL;
  u16 drawnCardId = CARD_NONE;

  if ((flags & EFFECT_EVENT_DRAW_IN_DRAW_PHASE) && gEffectDrawNoteFixed <= DUEL_OPPONENT) {
    drawnZone = ExpandedHand_GetFixed(gEffectDrawNoteFixed, gEffectDrawNoteHandSlot);
    if (drawnZone != NULL)
      drawnCardId = drawnZone->id;
  }
  gEffectDrawNoteFixed = 0xFF;

  if (count == 0 || drawerFixedDuelist > DUEL_OPPONENT || gAiSimInBatch)
    return;

  ev.type = EFFECT_EVENT_ON_DRAW;
  ev.cardId = drawnCardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = drawerFixedDuelist;
  ev.flags = flags;
  ev.param = count;
  ev.zone = drawnCardId == CARD_NONE ? NULL : drawnZone;
  EffectEvent_Emit(&ev);
}

/* ON_ADDED_FROM_DECK (see effect_events.h): a card effect added cardId from fixedDuelist's Deck to its hand. */
void EffectEvent_EmitAddedFromDeck(u8 fixedDuelist, u16 cardId)
{
  struct EffectEvent ev;

  if (fixedDuelist > DUEL_OPPONENT || cardId == CARD_NONE || gAiSimInBatch)
    return;

  ev.type = EFFECT_EVENT_ON_ADDED_FROM_DECK;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = fixedDuelist;
  ev.flags = 0;
  ev.param = 0;
  ev.zone = NULL;
  EffectEvent_Emit(&ev);
}

/* ON_ATTACK_DECLARED / ON_ATTACKED (see effect_events.h). The event names the defender; the attacker is the attack origin. */
static void EmitAttackedEvent(struct DuelCard *defender, u8 flags)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  if (defender == NULL || defender->id == CARD_NONE || !Duel_FindFixedMonsterZone(defender, &fixedRow, &col))
    return;

  ev.type = EFFECT_EVENT_ON_ATTACKED;
  ev.cardId = defender->id;
  ev.fixedRow = fixedRow;
  ev.col = col;
  ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);
  ev.flags = flags;
  ev.param = 0;
  ev.zone = defender;
  EffectEvent_Emit(&ev);
}

void EffectEvent_EmitAttackDeclared(struct DuelCard *defender)
{
  struct EffectEvent ev;
  u8 fixedRow = 0xFF;
  u8 col = 0xFF;

  if (gHideEffectText)
    return;

  ev.type = EFFECT_EVENT_ON_ATTACK_DECLARED;
  ev.cardId = CARD_NONE;
  ev.zone = NULL;
  /* A direct attack names no monster: the attacked duelist is the one the attacker's turn does not belong to. */
  ev.controller = WhoseTurn() == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;
  ev.flags = 0;
  ev.param = 0;
  if (defender != NULL && defender->id != CARD_NONE && Duel_FindFixedMonsterZone(defender, &fixedRow, &col)) {
    ev.cardId = defender->id;
    ev.zone = defender;
    ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);
  }
  ev.fixedRow = fixedRow;
  ev.col = col;
  EffectEvent_Emit(&ev);

  if (defender == NULL)
    return;
  /* A trigger that destroyed the defender leaves the battle with nothing to fight. */
  VoidPendingBattleIfOpponentCardGone();
  EmitAttackedEvent(defender, 0);
}

/* INF4: the permanent scan runs from the duel action points only. A battle can destroy the monster a SCAN row depends on (Spined
 * Gillman's boost to a Fish stays until the next action), so the scan runs again after each battle resolution. The guard refuses a
 * scan started inside a scan (an activated effect that resolves a battle, for example). gPermanentScanAfterBattleActive is a
 * transient call guard: it is set and cleared inside this one call, so it is in the RAM map but not in the AI-sim backup. */
void TryActivatingPermanentEffects(void);
unsigned char IsDuelOver(void);

extern u8 gPermanentScanAfterBattleActive;

static void EffectEvent_RescanPermanentsAfterBattle(void)
{
  u8 savedHide;

  if (gPermanentScanAfterBattleActive || IsDuelOver() == TRUE)
    return;

  /* Vanilla runs its own visible TryActivatingPermanentEffects right after each battle, so this scan is silent (gHideEffectText
   * TRUE: no scanner sweep, no effect text) and only refreshes the SCAN stats. It must be idempotent: running it again must
   * change nothing. */
  gPermanentScanAfterBattleActive = TRUE;
  savedHide = gHideEffectText;
  gHideEffectText = TRUE;
  TryActivatingPermanentEffects();
  gHideEffectText = savedHide;
  gPermanentScanAfterBattleActive = FALSE;
}

void EffectEvent_AttackResolved(struct DuelCard *defender)
{
  if (!gHideEffectText && defender != NULL)
    EmitAttackedEvent(defender, EFFECT_EVENT_ATTACK_AFTER_DAMAGE);
  EffectAtkScale_EndBattle();
  /* B1: the end of the Damage Step ends an attack lock (Ancient Gear Soldier). */
  EffectAttackLock_End();
  /* INF4: one permanent scan per battle resolution, after the monsters it destroyed have left the field. */
  EffectEvent_RescanPermanentsAfterBattle();
}

static void EmitEquipEvent(u8 eventId, u16 cardId, struct DuelCard *zone, u8 fixedDuelist)
{
  struct EffectEvent ev;

  ev.type = eventId;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = fixedDuelist;
  ev.flags = 0;
  ev.param = 0;
  ev.zone = zone;
  EffectEvent_Emit(&ev);
}

void EffectEvent_EmitEquip(u16 cardId, struct DuelCard *zone, u8 fixedDuelist)
{
  EmitEquipEvent(EFFECT_EVENT_ON_EQUIP, cardId, zone, fixedDuelist);
}

void EffectEvent_EmitEquipLeave(u16 cardId, struct DuelCard *zone, u8 fixedDuelist)
{
  EmitEquipEvent(EFFECT_EVENT_ON_EQUIP_LEAVE, cardId, zone, fixedDuelist);
}

/* PG42: ON_DISCARD (see the event enum). The discarding duelist is fixed; the count is the action's total. */
void EffectEvent_EmitDiscard(u8 fixedDuelist, u8 count)
{
  struct EffectEvent ev;

  if (count == 0 || fixedDuelist > DUEL_OPPONENT || gAiSimInBatch)
    return;

  ev.type = EFFECT_EVENT_ON_DISCARD;
  ev.cardId = CARD_NONE;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = fixedDuelist;
  ev.flags = 0;
  ev.param = count;
  ev.zone = NULL;
  EffectEvent_Emit(&ev);
}

void EffectEvent_EmitCardActivate(u16 cardId, struct DuelCard *zone, u8 activateFlags)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  gEffectActivationNegated = FALSE;

  ev.type = EFFECT_EVENT_ON_CARD_ACTIVATE;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = WhoseTurn();
  ev.flags = activateFlags;
  ev.param = 0;
  ev.zone = zone;

  if (zone != NULL && Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
    if (Duel_IsFixedMonsterRow(fixedRow))
      ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);
    else
      ev.controller = GetDuelistForZone(zone);
  }

  EffectEvent_Emit(&ev);
}

/* ON_BATTLE_DAMAGE: the damaged duelist is fixed; the dealing monster is the other side's (its card id and zone may be
 * CARD_NONE / NULL when the caller has none). */
void EffectEvent_EmitBattleDamage(u8 damagedDuelist, s32 damage, u16 cardId, struct DuelCard *zone, u8 flags)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  ev.type = EFFECT_EVENT_ON_BATTLE_DAMAGE;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = damagedDuelist;
  ev.flags = flags;
  ev.param = ClampEventParam(damage);
  ev.zone = zone;

  if (zone != NULL && Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
  }
  EffectEvent_Emit(&ev);
}

/* ON_BATTLE_DESTROYS: controller is the winner's duelist (fixed); cardId / zone are the winning monster. */
void EffectEvent_EmitBattleDestroys(u8 winnerDuelist, u16 cardId, struct DuelCard *zone, u16 loserCardId,
                                   u8 loserDuelist, u8 loserDefense)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  ev.type = EFFECT_EVENT_ON_BATTLE_DESTROYS;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = winnerDuelist;
  /* flags: the loser's fixed duelist, param: the loser's card id (the LAST CARD of the run, see SetRunLastCard). */
  ev.flags = loserDuelist;
  /* PG21: bit EFFECT_EVENT_BATTLE_LOSER_DEFENSE (0x02) when the loser was in Defense Position. */
  if (loserDefense)
    ev.flags |= EFFECT_EVENT_BATTLE_LOSER_DEFENSE;
  ev.param = loserCardId;
  ev.zone = zone;
  /* PG37: the winner's cell remembers the battle kill for the rest of the turn (its End Phase rows read it). */
  EffectCellBattleKill_Set(zone);

  if (zone != NULL && Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
  }
  EffectEvent_Emit(&ev);
}

/* ON_BATTLED (PG23): the surviving monster the event names (the owner's zone), or NULL. The trigger guards read it through here. */
struct DuelCard *EffectEvent_BattledPartnerZone(const struct EffectEvent *ev)
{
  if (ev == NULL || ev->type != EFFECT_EVENT_ON_BATTLED || ev->partnerRow >= 5 || ev->partnerCol >= MAX_ZONES_IN_ROW)
    return NULL;
  return gFixedZones[ev->partnerRow][ev->partnerCol];
}

/* PG28 (Vampire Baby): the turn duelist's Battle Phase ended (see EFFECT_EVENT_ON_END_OF_BATTLE_PHASE). Not in the AI simulation. */
void EffectEvent_EmitEndOfBattlePhase(u8 turnFixedDuelist)
{
  struct EffectEvent ev;

  if (turnFixedDuelist > DUEL_OPPONENT || gAiSimInBatch)
    return;
  ev.type = EFFECT_EVENT_ON_END_OF_BATTLE_PHASE;
  ev.cardId = CARD_NONE;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = turnFixedDuelist;
  ev.flags = 0;
  ev.param = 0;
  ev.zone = NULL;
  ev.partnerRow = 0xFF;
  ev.partnerCol = 0xFF;
  EffectEvent_Emit(&ev);
}

/* ON_BATTLED (PG23): the event card is the other monster; the owner is the surviving monster at ownerRow / ownerCol. The
 * controller is the event card's fixed duelist (the one its Graveyard holds when destroyed, for "target": "EVENT" steps). */
void EffectEvent_EmitBattled(u16 eventCardId, struct DuelCard *eventZone, u8 eventRow, u8 eventCol, u8 ownerRow, u8 ownerCol,
                             u8 flags, u16 eventAtk)
{
  struct EffectEvent ev;

  ev.type = EFFECT_EVENT_ON_BATTLED;
  ev.cardId = eventCardId;
  ev.fixedRow = eventRow;
  ev.col = eventCol;
  ev.controller = Duel_FixedDuelistForMonsterRow(eventRow);
  ev.flags = flags;
  ev.param = eventAtk;
  ev.zone = eventZone;
  ev.partnerRow = ownerRow;
  ev.partnerCol = ownerCol;
  EffectEvent_Emit(&ev);
}

/* ON_SENT_TO_GY. The detection is the one the legacy Skull Invitation hook used (ClearZone of a field zone): a copy that
 * goes to or from a hand slot is not a send (EffectEvent_ShouldSuppressSentToGyOnCopy sets gSuppressSentToGyEvent in
 * CopyCard), and the AI simulation (gHideEffectText) reports nothing. The flag is read and cleared on every ClearZone, as
 * it always was. A zone cleared for a return, a banish or a move is marked the same way (EffectEvent_ClearZoneNoSend). */
extern u8 gSuppressSentToGyEvent;
/* The cause of the send in progress (EFFECT_EVENT_SENT_BY_*), set by a sender right before its ClearZone. Read and cleared
 * by the emit, so a stale value cannot reach a later send (the senders clear it again after their call). */
extern u8 gSentToGyPendingCause;

u8 EffectEvent_ShouldSuppressSentToGyOnCopy(const struct DuelCard *dst, const struct DuelCard *src)
{
  if (GetDuelistForZone(src) == 0xFF)
    return FALSE;
  /* Copying TO a hand slot (draw / return-to-hand): the ClearZone on the source zone is a copy to a field zone. */
  if (Duel_ZoneIsHandSlot(dst))
    return TRUE;
  /* Copying FROM a hand slot (play a card from hand): the ClearZone on the source hand slot is the placement cleanup. */
  if (Duel_ZoneIsHandSlot(src))
    return TRUE;
  return FALSE;
}

extern u8 gSummonBatchFollower;

void EffectEvent_SetSummonBatchFollower(u8 follower)
{
  gSummonBatchFollower = follower ? TRUE : FALSE;
}

u8 EffectEvent_IsSummonBatchFollower(void)
{
  return gSummonBatchFollower;
}

void EffectEvent_SetSentToGyCause(u8 causeFlags)
{
  gSentToGyPendingCause = causeFlags & EFFECT_EVENT_SENT_BY_OPP_MASK;
}

void EffectEvent_ClearZoneNoSend(struct DuelCard *zone)
{
  /* EffectEvent_EmitSentToGraveyard runs first in ClearZone and reads this flag before anything else. */
  gSuppressSentToGyEvent = TRUE;
  ClearZone(zone);
}

void EffectEvent_EmitSentToGraveyard(struct DuelCard *zone)
{
  struct EffectEvent ev;
  u8 suppress = gSuppressSentToGyEvent;
  u8 cause = gSentToGyPendingCause;
  u8 fixedDuelist;
  u8 fixedRow;
  u8 col;

  gSuppressSentToGyEvent = FALSE;
  gSentToGyPendingCause = 0;

  if (suppress || gHideEffectText)
    return;
  if (zone == NULL || zone->id == CARD_NONE)
    return;
  fixedDuelist = GetDuelistForZone(zone);
  if (fixedDuelist == 0xFF)
    return;

  ev.type = EFFECT_EVENT_ON_SENT_TO_GY;
  ev.cardId = zone->id;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = fixedDuelist;
  ev.flags = cause & EFFECT_EVENT_SENT_BY_OPP_MASK;
  ev.param = 0;
  ev.zone = zone;

  if (Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
    if (fixedRow == PLAYER_HAND)
      ev.flags |= EFFECT_EVENT_SENT_FROM_HAND;
    else if (fixedRow < PLAYER_HAND) {
      ev.flags |= EFFECT_EVENT_SENT_FROM_FIELD;
      if (!zone->isFaceUp)
        ev.flags |= EFFECT_EVENT_SENT_WAS_FACE_DOWN;
    }
  }
  EffectEvent_Emit(&ev);
}

void EffectEvent_EmitSentToGraveyardId(u16 cardId, u8 fixedDuelist, u8 flags)
{
  struct EffectEvent ev;

  if (gHideEffectText || gAiSimInBatch)
    return;
  if (cardId == CARD_NONE || fixedDuelist > DUEL_OPPONENT)
    return;

  ev.type = EFFECT_EVENT_ON_SENT_TO_GY;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = fixedDuelist;
  ev.flags = flags & (EFFECT_EVENT_SENT_FROM_MASK | EFFECT_EVENT_SENT_BY_OPP_MASK);
  ev.param = 0;
  ev.zone = NULL;
  EffectEvent_Emit(&ev);
}

/* ON_FLIP: the zone is a monster that was a Set before this flip (wasSet, read by the caller before isFaceUp is set). The
 * event's controller is the monster's duelist. Nothing is emitted for an attack-position monster whose isFaceUp was only 0
 * until the End Phase, or in the AI simulation. */
static void EmitFlippedWithFlags(struct DuelCard *zone, u8 wasSet, u8 flags)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  if (!wasSet)
    return;
  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedMonsterZone(zone, &fixedRow, &col))
    return;

  /* PG24: a flip to face-up marks the monster as flipped this turn (before the AI-simulation check, so the mark is kept there). */
  EffectMark_SummonedOrFlipped(zone);
  if (gHideEffectText)
    return;

  ev.type = EFFECT_EVENT_ON_FLIP;
  ev.cardId = zone->id;
  ev.fixedRow = fixedRow;
  ev.col = col;
  ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);
  ev.flags = flags;
  ev.param = 0;
  ev.zone = zone;
  EffectEvent_Emit(&ev);
}

void EffectEvent_EmitFlipped(struct DuelCard *zone, u8 wasSet)
{
  EmitFlippedWithFlags(zone, wasSet, 0);
}

void EffectEvent_EmitFlipSummon(struct DuelCard *zone, u8 wasSet)
{
  EmitFlippedWithFlags(zone, wasSet, EFFECT_EVENT_FLIP_SUMMON);
}

void EffectEvent_FlipFaceUp(struct DuelCard *zone)
{
  u8 wasSet;

  if (zone == NULL)
    return;
  wasSet = zone->isDefending != 0 && zone->isFaceUp == 0;
  zone->isFaceUp = TRUE;
  EffectEvent_EmitFlipped(zone, wasSet);
}

void EffectEvent_RequestActivationNegate(void)
{
  gEffectActivationNegated = TRUE;
}

u8 EffectEvent_ConsumeActivationNegate(void)
{
  u8 negated = gEffectActivationNegated;

  gEffectActivationNegated = FALSE;
  return negated;
}

void EffectOpt_ClearAll(void)
{
  gEffectOptUsedCount = 0;
}

u8 EffectOpt_IsUsed(u16 cardId)
{
  u8 i;

  if (cardId == CARD_NONE)
    return FALSE;

  for (i = 0; i < gEffectOptUsedCount; i++) {
    if (gEffectOptUsedIds[i] == cardId)
      return TRUE;
  }

  return FALSE;
}

void EffectOpt_MarkUsed(u16 cardId)
{
  if (cardId == CARD_NONE || EffectOpt_IsUsed(cardId))
    return;

  if (gEffectOptUsedCount >= EFFECT_OPT_MAX_CARDS)
    return;

  gEffectOptUsedIds[gEffectOptUsedCount] = cardId;
  gEffectOptUsedCount++;
}

void EffectEvent_OnTurnBoundary(void)
{
  struct EffectEvent ev;

  EffectOpt_ClearAll();
  EffectTurnStages_ResetAll();
  EffectTimedLocks_OnTurnBoundary();
  EffectBind_OnTurnBoundary();
  EffectAttackLock_ResetAll();
  AncientGearDrill_OnTurnBoundary();
  AncientGearFactory_OnTurnBoundary();
  BerserkerSoul_OnTurnBoundary();
  ChainSummoning_ResetTurnState();
  ColdWave_OnTurnBoundary();
  ContactGate_OnTurnBoundary();
  DarkFusion_ClearOnTurnBoundary();
  EN_ENGAGE_NEO_SPACE_ClearOnTurnBoundary();
  EvilAssault_OnTurnBoundary();
  ForbiddenChalice_ClearOnTurnBoundary();
  ForbiddenDress_ClearOnTurnBoundary();
  SecondCoinToss_ClearOnTurnBoundary();
  SupremeKingsCastle_ClearOnTurnBoundary();
  ParallelWorldFusion_ClearOnTurnBoundary();
  FusionDeployment_ClearOnTurnBoundary();
  FusionDestiny_ClearDarkHeroSpecialSummonLock();
  GenerationNext_ClearOnTurnBoundary();
  LevelTuning_ClearAtTurnBoundary();
  LightForce_ClearTurnState();
  ElShaddollWinda_ClearTurnState();
  AmazonessScouts_ClearTurnState();
  ElShaddollWendigo_ClearTurnMarks();
  DestinedRivals_ClearExhaustedOnTurnBoundary();
  Meteorain_ClearOnTurnBoundary();
  HarpiesFeatherStorm_ClearAtTurnBoundary();
  Alector_ClearNegateMarksAtTurnBoundary();
  CrimsonBlader_ClearOnTurnBoundary();
  HarpieLadyElegance_ClearOnTurnBoundary();
  HarpieConductor_ClearOnTurnBoundary();
  HarpieOracle_ClearOnTurnBoundary();
  EffectBattlePhase_ClearKills();

  ev.type = EFFECT_EVENT_ON_TURN_STANDBY;
  ev.cardId = CARD_NONE;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = WhoseTurn();
  ev.flags = 0;
  ev.param = 0;
  ev.zone = NULL;
  EffectEvent_Emit(&ev);
  /* PG24: the summoned-or-flipped marks serve the End Phase rows of the turn that just ended (emitted above); clear them now. */
  EffectMark_ClearSummonedOrFlippedAfterEndPhase();
  /* PG37: the End Phase rows of the turn that just ended have run (emitted above); clear the battle-kill marks now. */
  EffectCellBattleKill_ResetAll();
}
