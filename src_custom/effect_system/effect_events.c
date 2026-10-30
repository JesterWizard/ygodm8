#include "global.h"
#include "common-chax.h"
#include "ancient_gear_advance.h"
#include "ancient_gear_drill.h"
#include "ancient_gear_factory.h"
#include "berserker_soul.h"
#include "chain_summoning.h"
#include "cold_wave.h"
#include "contact_gate.h"
#include "dark_contact.h"
#include "dark_fusion.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "card.h"
#include "effect_atk_scale.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "en_engage_neo_space.h"
#include "effect_events.h"
#include "effect.h"
#include "effect_skeleton.h"
#include "amazoness_empress.h"
#include "evil_assault.h"
#include "forbidden_chalice.h"
#include "forbidden_dress.h"
#include "forbidden_lance.h"
#include "fusion_deployment.h"
#include "fusion_destiny.h"
#include "hidden_temples_of_necrovalley.h"
#include "parallel_world_fusion.h"
#include "second_coin_toss.h"
#include "spell_gear.h"
#include "supreme_kings_castle.h"
#include "tornado_wall.h"
#include "destined_rivals.h"
#include "meteorain.h"
#include "harpies_feather_storm.h"
#include "harpie_lady_elegance_lock.h"
#include "alector_sovereign_of_birds.h"
#include "el_shaddoll_winda.h"
#include "amazoness_scouts.h"
#include "ancient_gear_cannon.h"
#include "el_shaddoll_wendigo.h"
#include "ancient_gear_frame.h"
#include "birdface.h"
#include "babycerasaurus.h"
#include "charm_of_shabti.h"
#include "colossal_fighter.h"
#include "gravekeepers_nobleman.h"
#include "morphtronic_cameran.h"
#include "mucus_yolk.h"
#include "spell_effects.h"
#include "troop_dragon.h"
#include "ultimate_ancient_gear_golem.h"
#include "warm_worm.h"
#include "zeradias_herald_of_heaven.h"
#include "gravekeepers_recruiter.h"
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
#include "harpie_harpist.h"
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
void DestinyHeroDoubleDude_EnsureInit(void);
void EvilHeroDarkestKnight_EnsureInit(void);
void CuriousTheLightswornDominion_EnsureInit(void);
void DarkMagicianDestroyRevive_EnsureInit(void);
void ElderEntityNorden_EnsureInit(void);
void GladiatorBeastDarius_EnsureInit(void);
void EvilHeroViciousClaws_EnsureInit(void);
/* BATCH10 */
void CoralDragon_EnsureInit(void);
void CrossKeeper_EnsureInit(void);
void DestinyHeroDenier_EnsureInit(void);
void ShaddollDragon_EnsureInit(void);
void ShaddollSquamata_EnsureInit(void);
/* BATCH13 */
void LightswornDragonling_EnsureInit(void);
/* BATCH16 */
void MichaelTheArchLightsworn_EnsureInit(void);

static u8 sEffectEventsInited APPEND_DATA = {0};

static void EffectEvent_OnFieldChangeHandler(const struct EffectEvent *ev)
{
  (void)ev;

  Duel_CheckLevelLimitAreaAAfterFieldChange();
  HiddenTemplesOfNecrovalley_CheckAfterFieldChange();
  TryMaintainZeradiasHeraldOfHeaven();

  /* Rivalry / Ring text flips skip AI-sim (gHideEffectText). */
  if (gHideEffectText)
    return;

  Duel_CheckRivalryOfWarlordsAfterFieldChange();
  TornadoWall_CheckAfterFieldChange();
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
  DestinyHeroDoubleDude_EnsureInit();
  EvilHeroDarkestKnight_EnsureInit();
  AncientGearFrame_EnsureInit();
  Birdface_EnsureInit();
  TroopDragon_EnsureInit();
  ColossalFighter_EnsureInit();
  MorphtronicCameran_EnsureInit();
  GravekeepersNobleman_EnsureInit();
  WarmWorm_EnsureInit();
  MucusYolk_EnsureInit();
  UltimateAncientGearGolem_EnsureInit();
  Babycerasaurus_EnsureInit();
  GravekeepersRecruiter_EnsureInit();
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
  CoralDragon_EnsureInit();
  CrossKeeper_EnsureInit();
  DestinyHeroDenier_EnsureInit();
  ShaddollDragon_EnsureInit();
  ShaddollSquamata_EnsureInit();
  /* BATCH11 */
  HarpieConductor_EnsureInit();
  CyberSlashHarpieLady_EnsureInit();
  HarpieHarpist_EnsureInit();
  HarpiesFeatherStorm_EnsureInit();
  /* BATCH13 */
  LightswornDragonling_EnsureInit();
  /* BATCH16 */
  MichaelTheArchLightsworn_EnsureInit();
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

void EffectEvent_EmitSimple(u8 eventId, u16 cardId, struct DuelCard *zone)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  ev.type = eventId;
  ev.cardId = cardId;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = 0xFF;
  ev.flags = 0;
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

/* Fixed duelist (DUEL_PLAYER / DUEL_OPPONENT) for a turn-relative one (ACTIVE_DUELIST / INACTIVE_DUELIST). */
static u8 FixedDuelistOfTurnDuelist(u8 turnDuelist)
{
  return ((turnDuelist == ACTIVE_DUELIST) == (WhoseTurn() == DUEL_PLAYER)) ? DUEL_PLAYER : DUEL_OPPONENT;
}

static u16 ClampEventParam(s32 value)
{
  if (value < 0)
    return 0;
  if (value > 0xFFFF)
    return 0xFFFF;
  return (u16)value;
}

void EffectEvent_EmitLpChange(u8 turnDuelist, s32 delta)
{
  struct EffectEvent ev;
  u32 mag;

  if (delta == 0 || turnDuelist > INACTIVE_DUELIST)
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
  /* Duel_ChangeLp passes a turn-relative duelist; the event carries the fixed one (as every other event does). */
  ev.controller = FixedDuelistOfTurnDuelist(turnDuelist);
  ev.flags = 0;
  ev.param = (u16)mag;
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

void EffectEvent_AttackResolved(struct DuelCard *defender)
{
  if (!gHideEffectText && defender != NULL)
    EmitAttackedEvent(defender, EFFECT_EVENT_ATTACK_AFTER_DAMAGE);
  EffectAtkScale_EndBattle();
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
                                   u8 loserDuelist)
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
  ev.param = loserCardId;
  ev.zone = zone;

  if (zone != NULL && Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
  }
  EffectEvent_Emit(&ev);
}

/* ON_SENT_TO_GY. The detection is the one the legacy Skull Invitation hook used (ClearZone of a field zone): a copy that
 * goes to or from a hand slot is not a send (EffectEvent_ShouldSuppressSentToGyOnCopy sets gSuppressSentToGyEvent in
 * CopyCard), and the AI simulation (gHideEffectText) reports nothing. The flag is read and cleared on every ClearZone, as
 * it always was. */
extern u8 gSuppressSentToGyEvent;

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

void EffectEvent_EmitSentToGraveyard(struct DuelCard *zone)
{
  struct EffectEvent ev;
  u8 suppress = gSuppressSentToGyEvent;
  u8 fixedDuelist;
  u8 fixedRow;
  u8 col;

  gSuppressSentToGyEvent = FALSE;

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
  ev.flags = 0;
  ev.param = 0;
  ev.zone = zone;

  if (Duel_FindFixedZone(zone, &fixedRow, &col)) {
    ev.fixedRow = fixedRow;
    ev.col = col;
  }
  EffectEvent_Emit(&ev);
}

/* ON_FLIP: the zone is a monster that was a Set before this flip (wasSet, read by the caller before isFaceUp is set). The
 * event's controller is the monster's duelist. Nothing is emitted for an attack-position monster whose isFaceUp was only 0
 * until the End Phase, or in the AI simulation. */
void EffectEvent_EmitFlipped(struct DuelCard *zone, u8 wasSet)
{
  struct EffectEvent ev;
  u8 fixedRow;
  u8 col;

  if (!wasSet || gHideEffectText)
    return;
  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedMonsterZone(zone, &fixedRow, &col))
    return;

  ev.type = EFFECT_EVENT_ON_FLIP;
  ev.cardId = zone->id;
  ev.fixedRow = fixedRow;
  ev.col = col;
  ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);
  ev.flags = 0;
  ev.param = 0;
  ev.zone = zone;
  EffectEvent_Emit(&ev);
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
  EffectBind_OnTurnBoundary();
  AncientGearAdvance_OnTurnBoundary();
  AncientGearDrill_OnTurnBoundary();
  AncientGearFactory_OnTurnBoundary();
  BerserkerSoul_OnTurnBoundary();
  ChainSummoning_ResetTurnState();
  ColdWave_OnTurnBoundary();
  ContactGate_OnTurnBoundary();
  DarkContact_ClearOnTurnBoundary();
  DarkFusion_ClearOnTurnBoundary();
  EN_ENGAGE_NEO_SPACE_ClearOnTurnBoundary();
  EvilAssault_OnTurnBoundary();
  ForbiddenChalice_ClearOnTurnBoundary();
  ForbiddenDress_ClearOnTurnBoundary();
  ForbiddenLance_ClearOnTurnBoundary();
  SecondCoinToss_ClearOnTurnBoundary();
  SpellGear_OnTurnBoundary();
  SupremeKingsCastle_ClearOnTurnBoundary();
  ParallelWorldFusion_ClearOnTurnBoundary();
  FusionDeployment_ClearOnTurnBoundary();
  FusionDestiny_ClearDarkHeroSpecialSummonLock();
  GenerationNext_ClearOnTurnBoundary();
  LevelTuning_ClearAtTurnBoundary();
  LightForce_ClearTurnState();
  ElShaddollWinda_ClearTurnState();
  AmazonessScouts_ClearTurnState();
  AncientGearCannon_ClearTurnState();
  ElShaddollWendigo_ClearTurnMarks();
  CharmOfShabti_ClearOnTurnBoundary();
  DestinedRivals_ClearExhaustedOnTurnBoundary();
  Meteorain_ClearOnTurnBoundary();
  HarpiesFeatherStorm_ClearAtTurnBoundary();
  Alector_ClearNegateMarksAtTurnBoundary();
  CrimsonBlader_ClearOnTurnBoundary();
  HarpieLadyElegance_ClearOnTurnBoundary();
  HarpieConductor_ClearOnTurnBoundary();
  HarpieHarpist_OnTurnBoundary();
  HarpieOracle_ClearOnTurnBoundary();

  ev.type = EFFECT_EVENT_ON_TURN_STANDBY;
  ev.cardId = CARD_NONE;
  ev.fixedRow = 0xFF;
  ev.col = 0xFF;
  ev.controller = WhoseTurn();
  ev.flags = 0;
  ev.param = 0;
  ev.zone = NULL;
  EffectEvent_Emit(&ev);
}
