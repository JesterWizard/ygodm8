#include "global.h"
#include "effect_normal_summon.h"
#include "effect_no_effect_damage.h"
#include "effect_mark_target.h"
#include "effect_zone_lock.h"
#include "effect_battle_phase.h"
#include "effect_countdown.h"
#include "effect_timed_watch.h"
#include "effect_once_per_duel.h"
#include "effect_global_rules.h"
#include "effect_attack_lock.h"
#include "effect_cost_rules.h"
#include "configs/runtime.h"
#include "debug_ai_mode.h"
#include "debug_ruleset.h"
#include "yubel.h"
#include "timed_duel.h"
#include "mechanics_tutorial.h"
#include "duel_helpers.h"
#include "summon_tribute.h"
#include "gladiator_beast_battled.h"
#include "the_dark_door.h"
#include "level_limit_area_b.h"
#include "amazoness_baby_tiger.h"
#include "tribute_summon_marks.h"
#include "wall_of_revealing_light.h"
#include "world_suppression.h"
#include "spell_effects.h"
#include "duel_opponent_hand_scroll.h"
#include "six_card_hand.h"
#include "removed_from_play.h"
#include "duel_attack_restrictions.h"
#include "effect.h"
#include "effect_skeleton.h"
#include "effect_cell_battle_kill.h"
#include "effect_cell_gb.h"
#include "effect_synchro_record.h"
#include "yowie.h"
#include "effect_skip_draw.h"
#include "effect_name_lock.h"
#include "great_maju_garzett.h"
#include "the_tyrant_neptune.h"
#include "the_grand_jupiter.h"
#include "the_wicked_avatar.h"
#include "the_supremacy_sun.h"
#include "archlord_kristya.h"
#include "card.h"
#include "chimeratech_overdragon.h"
#include "evil_hero_dark_gaia.h"
#include "cybernetic_fusion_support.h"
#include "power_bond.h"
#include "instant_contact.h"
#include "dynamic_equip.h"
#include "embodiment_of_apophis.h"
#include "ai_sim.h"
#include "expanded_graveyard.h"
#include "xyz_duel.h"
#include "removed_from_play.h"
#include "effect_hand_level_delta.h"
#include "custom_field_spell.h"
#include "graveyard_effects.h"
#include "elemental_hero_flash.h"
#include "arcana_force_vii_the_chariot.h"
#include "amazoness_spy.h"
#include "amazoness_trainee.h"
#include "elemental_hero_core.h"
#include "elemental_hero_ice_edge.h"
#include "elemental_hero_tempest.h"
#include "elemental_hero_wildedge.h"
#include "jenis_lightsworn_mender.h"
#include "continuous_destruction_punch.h"
#include "amazoness_heirloom.h"
#include "elemental_hero_necroshade.h"
#include "elemental_hero_neos_alius.h"
#include "neo_spacian_grand_mole.h"
#include "neo_spacian_glow_moss.h"
#include "neo_spacian_twinkle_moss.h"
#include "reptilianne_gorgon.h"
#include "red_dragon_archfiend.h"
#include "reptilianne_scylla.h"
#include "riryoku.h"
#include "effect_atk_scale.h"
#include "effect_stat_delta.h"
#include "cyber_barrier_dragon.h"
#include "the_wicked_dreadroot.h"
#include "the_wicked_avatar.h"
#include "elemental_hero_gaia.h"
#include "elemental_hero_absolute_zero.h"
#include "elemental_hero_the_shining.h"
#include "monster_effect_usage.h"
#include "effect_events.h"
#include "el_shaddoll_winda.h"
#include "harpie_perfumer.h"
#include "harpie_lady_elegance_lock.h"
#include "future_fusion.h"
#include "doppelganger.h"
#include "effect_atk_def_swap.h"

void DecrementSorlTurns(unsigned char);

extern u8 gSorlSkipDecrementAfterActivation;

static const u8 sSorlRemainPrefix[] APPEND_RODATA =
    "Swords of Revealing Light#0remains in effect for ";
static const u8 sSorlRemainSingular[] APPEND_RODATA = "#0more turn.#1";
static const u8 sSorlRemainPlural[] APPEND_RODATA = "#0more turns.#1";
static const u8 sSorlTurnCountOne[] APPEND_RODATA = "One";
static const u8 sSorlTurnCountTwo[] APPEND_RODATA = "Two";
static const u8 sSorlTurnCountThree[] APPEND_RODATA = "Three";

static const u8 *const sSorlTurnCountWords[] APPEND_RODATA = {
  NULL,
  sSorlTurnCountOne,
  sSorlTurnCountTwo,
  sSorlTurnCountThree,
};

static u8 *AppendSorlAscii(u8 *dest, const u8 *src) {
  while (*src)
    *dest++ = *src++;
  return dest;
}

static void Sorl_ShowTurnsRemainingText(u8 turnsRemaining) {
  u8 buffer[96];
  u8 *write = buffer;
  const u8 *turnWord;

  if (turnsRemaining == 0 || turnsRemaining > 3)
    return;

  turnWord = sSorlTurnCountWords[turnsRemaining];
  if (turnWord == NULL)
    return;

  write = AppendSorlAscii(write, sSorlRemainPrefix);
  write = AppendSorlAscii(write, turnWord);
  if (turnsRemaining == 1)
    write = AppendSorlAscii(write, sSorlRemainSingular);
  else
    write = AppendSorlAscii(write, sSorlRemainPlural);
  *write = 0;

  sub_8041C94(buffer, SWORDS_OF_REVEALING_LIGHT, 0, 0, 0);
}

void Sorl_MarkActivatedThisTurn(void) {
  gSorlSkipDecrementAfterActivation = TRUE;
}

void Sorl_TryDecrementAfterTurnEnd(void) {
  if (gSorlSkipDecrementAfterActivation) {
    gSorlSkipDecrementAfterActivation = FALSE;
    return;
  }

  if (gTurnDuelistBattleState[INACTIVE_DUELIST]->sorlTurns)
    DecrementSorlTurns(INACTIVE_DUELIST);
}

extern u8 gSuppressSentToGyEvent;

#define FLAG_LOSER_PLAYER 4
#define FLAG_LOSER_OPPONENT 16

struct CheckLoserActionData {
  unsigned short playerCardId;
  unsigned short playerCardAtkOrLifePointsMod;
  unsigned short playerCardDefense;
  unsigned short playerLifePoints;
  unsigned char playerCardAttribute;
  unsigned char playerMonsterRow;
  unsigned char unkA;
  unsigned short opponentCardId;
  unsigned short opponentCardAtkOrLifePointsMod;
  unsigned short opponentCardDefense;
  unsigned short opponentLifePoints;
  unsigned char opponentCardAttribute;
  unsigned char opponentMonsterRow;
  unsigned char unk16;
  unsigned char filler17;
  unsigned char id;
  unsigned char flags;
  unsigned char unk1A;
  unsigned char unk1B;
};

extern struct CheckLoserActionData sActionData;

void CopyCard(struct DuelCard *dst, struct DuelCard *src);
u8 ShouldApplySliferSummonPenalty(struct DuelCard *dst, struct DuelCard *src);
void MaybeApplySliferSummonPenaltyAfterCopy(struct DuelCard *dst);
void ClearPendingSliferSummonPenalty(void);
void ResolvePendingSliferSummonPenalty(void);
void ResetUltimateOfferingTurnState(void);
void ResetExecutorMakyuraTurnState(void);
void TryUnlockHandForUltimateOfferingExtraSummon(void);
void UnlockCardsInRow(unsigned char turnRow);
void UnblockTurnSummoning(unsigned char currPlayer);
void BeginDuelBoardTurn(void);

void InitBoard(void);
void PlayerTurnMain(void);
void AI_Main(void);
void UpdateDuelGfxExceptField(void);
void InitButtonMaps(void);
void DisplayCardInfoBar(void);
void sub_8041E70(unsigned char, unsigned char);
void MoveCursorUp(void);
void MoveCursorDown(void);
void MoveCursorLeft(void);
void MoveCursorRight(void);
void HandleAButtonAction(void);
void sub_8042F04(void);

extern unsigned char gIsPlayerTurnOver;
void sub_8041014(void);
void sub_8044B2C(void);
void UpdateAllDuelGfx(void);
void HandleBButtonAction(void);
void TryActivatingTurnEffects(void);
void TryActivatingPermanentEffects(void);
void UpdateFilteredInput_WithRepeat(void);
void DeclareLoser(unsigned char);
void DestroyKarateManAtEndOfTurn(void);
void DecrementSorlTurns(unsigned char);
void CheckLoserFlags(void);

extern u8 gDoubleSummonExtraSummonPending;
extern u8 gDoubleSummonExtraSummonUsed;

void EnableDoubleSummonForTurn(void);
static void TryUnlockHandForDoubleSummon(void);

static struct DuelCard *FindActiveSorlZone(void)
{
  u8 row;
  u8 i;

  for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      struct DuelCard *zone = gFixedZones[row][i];

      if (zone->id == SWORDS_OF_REVEALING_LIGHT
          && zone->isFaceUp == TRUE
          && !(GetTypeGroup(SWORDS_OF_REVEALING_LIGHT) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)))
        return zone;
    }
  }

  return NULL;
}

static u8 GetSorlBlockedDuelistByZone(struct DuelCard *zone)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gFixedZones[PLAYER_BACKROW][i] == zone)
      return DUEL_OPPONENT;
    if (gFixedZones[OPPONENT_BACKROW][i] == zone)
      return DUEL_PLAYER;
  }

  return 2;
}

extern u16 gRepeatedOrNewButtons;
extern u16 gNewButtons;

static unsigned char ProcessInput__Replacement(void) {
  UpdateFilteredInput_WithRepeat();
  if (gRepeatedOrNewButtons & DPAD_UP)
    return 1;
  if (gRepeatedOrNewButtons & DPAD_DOWN)
    return 2;
  if (gRepeatedOrNewButtons & DPAD_LEFT)
    return 3;
  if (gRepeatedOrNewButtons & DPAD_RIGHT)
    return 4;
  if (gNewButtons & A_BUTTON)
    return 5;
  if (gNewButtons & L_BUTTON)
    return 6;
  if (gNewButtons & R_BUTTON)
    return 7;
  if (gNewButtons & B_BUTTON)
    return 8;
  if (gRepeatedOrNewButtons & START_BUTTON) {
    if (gRuntimeConfig.instant_win_with_start_button == TRUE)
      return 10;
    return 0;
  }
  if (gRepeatedOrNewButtons & SELECT_BUTTON)
    return 0;
  return 0;
}

void Duel_RunPickZoneInputLoop(void)
{
  u8 y;

  if (gDuelCursor.state != DUEL_CURSOR_PICK_ZONE && gPickZoneState.validator != NULL
      && IsDuelOver() != TRUE)
    Duel_EnterPickZoneTargeting();

  if (gDuelCursor.state != DUEL_CURSOR_PICK_ZONE || IsDuelOver() == TRUE)
    return;

  InitButtonMaps();
  while (gDuelCursor.state == DUEL_CURSOR_PICK_ZONE && IsDuelOver() != TRUE) {
    y = gDuelCursor.currentY;
    switch (ProcessInput__Replacement()) {
      case 1:
        MoveCursorUp();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 2:
        MoveCursorDown();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 3:
        MoveCursorLeft();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 4:
        MoveCursorRight();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 5:
        HandleAButtonAction();
        break;
      case 8:
        HandleBButtonAction();
        WaitForVBlank();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

LYN_REPLACE_CHECK(sub_803FBCC);
unsigned char sub_803FBCC__Replacement(unsigned char a, unsigned char b) {
  /* Mirror vanilla advantages/weaknesses (code_803F02C.c). No .rodata tables:
   * static const arrays in LynJump objs get gc'd and break the link. */
  if (gRuntimeConfig.disable_element_system == TRUE)
    return 1;
  if (a == ATTRIBUTE_DIVINE || b == ATTRIBUTE_DIVINE)
    return 1;

  switch (a) {
  case ATTRIBUTE_SHADOW:
    if (b == ATTRIBUTE_LIGHT) return 0;
    if (b == ATTRIBUTE_DREAM) return 2;
    break;
  case ATTRIBUTE_LIGHT:
    if (b == ATTRIBUTE_FIEND) return 0;
    if (b == ATTRIBUTE_SHADOW) return 2;
    break;
  case ATTRIBUTE_FIEND:
    if (b == ATTRIBUTE_DREAM) return 0;
    if (b == ATTRIBUTE_LIGHT) return 2;
    break;
  case ATTRIBUTE_DREAM:
    if (b == ATTRIBUTE_SHADOW) return 0;
    if (b == ATTRIBUTE_FIEND) return 2;
    break;
  case ATTRIBUTE_PYRO:
    if (b == ATTRIBUTE_FOREST) return 0;
    if (b == ATTRIBUTE_AQUA) return 2;
    break;
  case ATTRIBUTE_FOREST:
    if (b == ATTRIBUTE_WIND) return 0;
    if (b == ATTRIBUTE_PYRO) return 2;
    break;
  case ATTRIBUTE_WIND:
    if (b == ATTRIBUTE_EARTH) return 0;
    if (b == ATTRIBUTE_FOREST) return 2;
    break;
  case ATTRIBUTE_EARTH:
    if (b == ATTRIBUTE_THUNDER) return 0;
    if (b == ATTRIBUTE_WIND) return 2;
    break;
  case ATTRIBUTE_THUNDER:
    if (b == ATTRIBUTE_AQUA) return 0;
    if (b == ATTRIBUTE_EARTH) return 2;
    break;
  case ATTRIBUTE_AQUA:
    if (b == ATTRIBUTE_PYRO) return 0;
    if (b == ATTRIBUTE_THUNDER) return 2;
    break;
  default:
    break;
  }
  return 1;
}

/* Per-duel reset of state that moved from APPEND_DATA (ROM) to EWRAM. Each lives in its owning file. */
void TourOfDoom_ResetDuelState(void);
void AiDecision_ResetDuelState(void);
void DuelHelpers_ResetDuelState(void);
void DestinyHeroDrawhand_ResetDuelState(void);
void ChaosCommandMagician_ResetDuelState(void);
void DrainingShield_ResetDuelState(void);
void CallOfTheHaunted_ResetDuelState(void);
void Hangman_ResetDuelState(void);
void ReptilianneLamia_ResetDuelState(void);
void AmazonessScouts_ResetDuelState(void);
void CrimsonBlader_ResetDuelState(void);
void WeissLightsworn_ResetDuelState(void);
void MorphtronicLantron_ResetDuelState(void);
void DestinyHeroDoomLordStandby_ResetDuelState(void);
void DestinyHeroDreamer_ResetDuelState(void);
void DestinyHeroCaptainTenacious_ResetDuelState(void);
void CuriousLightsworn_ResetDuelState(void);
void HeliosDuoMegistus_ResetDuelState(void);
void DestinyHeroDecider_ResetDuelState(void);
void DestinyHeroDynatag_ResetDuelState(void);
void DestinyHeroDreadnoughtServant_ResetDuelState(void);
void BrionacDragon_ResetDuelState(void);
void ArcanaForceXv_ResetDuelState(void);
void GungnirDragon_ResetDuelState(void);
void CyberSlashHarpieLady_ResetDuelState(void);
void ArmedDragonLv7_ResetDuelState(void);
void HarpieConductor_ResetDuelState(void);
void AncientGearDrill_ResetDuelState(void);
void AncientGearFactory_ResetDuelState(void);
void AromaGarden_ResetDuelState(void);
void BerserkerSoul_ResetDuelState(void);
void CelestialSwordEatos_ResetDuelState(void);
void ChainSummoning_ResetDuelState(void);
void ChickenGame_ResetDuelState(void);
void ColdWave_ResetDuelState(void);
void ColosseumCageOfTheGladiatorBeasts_ResetDuelState(void);
void ContactGate_ResetDuelState(void);
void CyberneticZone_ResetDuelState(void);
void DarkFusion_ResetDuelState(void);
void DarkMagicalCircle_ResetDuelState(void);
void DarkMagicianCircle_ResetDuelState(void);
void DifferentDimensionCapsule_ResetDuelState(void);
void EnEngageNeoSpace_ResetDuelState(void);
void EnShuffle_ResetDuelState(void);
void EvilAssault_ResetDuelState(void);
void FlavianColosseum_ResetDuelState(void);
void ForbiddenChalice_ResetDuelState(void);
void ForbiddenDress_ResetDuelState(void);
void FusionDeployment_ResetDuelState(void);
void FusionDestiny_ResetDuelState(void);
void FutureFusion_ResetDuelState(void);
void GadgetBox_ResetDuelState(void);
void GenerationNext_ResetDuelState(void);
void GravekeepersInscription_ResetDuelState(void);
void HarpieLadyPhoenixFormation_ResetDuelState(void);
void HarpiesHuntingGround_ResetDuelState(void);
void HystericSign_ResetDuelState(void);
void InfectedMail_ResetDuelState(void);
void InstantContact_ResetDuelState(void);
void LevelTuning_ResetDuelState(void);
void LightBarrier_ResetDuelState(void);
void LightForce_ResetDuelState(void);
void MoltingEscape_ResetDuelState(void);
void NepheShaddollFusion_ResetDuelState(void);
void NeutronBlast_ResetDuelState(void);
void OverDestiny_ResetDuelState(void);
void ParallelWorldFusion_ResetDuelState(void);
void SecondCoinToss_ResetDuelState(void);
void ShiningSarcophagus_ResetDuelState(void);
void SupremeKingsCastle_ResetDuelState(void);
void TheClawOfHermos_ResetDuelState(void);
void TheGazeOfTimaeus_ResetDuelState(void);
void EffectAtkDefSwap_ResetDuel(void);

LYN_REPLACE_CHECK(InitBoard);
void InitBoard__Replacement(void) {
  unsigned char i, j;

  Duel_ResetAttackRestrictions();
  ResetYowieSkipDraw();
  EffectSkipDraw_Reset();
  NameLock_ResetDuelState();
  TributeSummonRecord_Reset();
  EffectSkeleton_ResetDelayedDestroys();
  EffectSkeleton_ResetEndPhaseReturns();
  EffectSkeleton_ResetControlReturns();
  EffectCounters_ResetAll();
  EffectSpecialSummon_ResetAll();
  EffectCellGb_ResetAll();
  EffectNormalSummon_ClearTurn(); /* DT8a: duel start clears the Normal Summon record */
  EffectNoEffectDamage_ResetAll(); /* DT9: duel start clears Cyber Kirin's flags and the turn serial */
  EffectSynchroRecord_ResetAll(); /* DT8b: duel start clears the Synchro material records */
  EffectCellBattleKill_ResetAll();
  EffectTurnStages_ResetAll();
  EffectBind_ResetAll();
  EffectAttackLock_ResetAll();
  EffectTimedLocks_ResetAll();
  EffectAtkScale_ResetAll();
  EffectStatDelta_ResetAll();
  ResetUltimateOfferingTurnState();
  ResetExecutorMakyuraTurnState();
  TributeMark_ClearAll();
  NoAttackOnSummonTurn_ClearAllMarks();
  WallOfRevealingLight_ClearThreshold();
  WorldSuppression_ClearNegation();
  ResetDynamicEquips();
  ResetTheGrandJupiterEquipState();
  ResetApophisLinks();
  HandLevelDelta_ClearTurn();
  ResetCustomFieldSpellState();
  ClearPendingSliferSummonPenalty();
  InitDuelZonePtrs(2);
  GraveyardExpand_Init();
  XyzOverlays_InitBoard();
  RemovedFromPlay_Init();
  SixCardHand_Init();
  ElementalHeroNecroshade_Reset();
  ElementalHeroNeosAlius_Reset();
  gAiSimInBatch = FALSE;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 5; j++)
      EffectEvent_ClearZoneNoSend(&gDuel.board[i][j]);
  for (i = 0; i < 2; i++)
    for (j = 0; j < 5; j++) {
      EffectEvent_ClearZoneNoSend(&gDuel.hands[i][j]);
      TryDrawingCard(i);
    }
  gDuel.field = gRuntimeConfig.duel_start_field < NUM_FIELDS
      ? gRuntimeConfig.duel_start_field
      : gDuelData.duelist.field;
  gDeferGraveyardDrawBattleResolve = FALSE;
  gPendingGraveyardDrawFixedDuelist = PENDING_GRAVEYARD_DRAW_NONE;
  gGraveyardSendWasFromField = FALSE;
  ClearElementalHeroFlashBattleDestroyPending();
  EffectBattlePhase_ClearKills();
  ClearArcanaForceViiChariotPending();
  ClearAmazonessTraineePending();
  GladiatorBeast_ClearBattlePhaseActive();
  EffectBattlePhase_ClearTurn();
  EffectCountdown_ResetAll();
  EffectTimedWatch_ResetAll();
  ClearElementalHeroCoreBattledPending();
  ClearCyberBarrierDragonTurnState();
  ClearElementalHeroIceEdgeBattledPending();
  gElementalHeroCoreRevivePending = FALSE;
  ClearCyberneticFusionSupport();
  PowerBond_ClearState();
  ClearTheWickedAvatarLock();
  ClearTheSupremacySunState();
  ClearArchlordKristyaState();
  ClearElementalHeroTempestProtection();
  ClearElementalHeroWildedgeState();
  JenisLightswornMender_ClearTurnState();
  ClearChimeratechOverdragonState();
  ClearNeoSpacianGrandMolePending();
  gPendingNeoSpacianGlowMossDraw = FALSE;
  gPendingNeoSpacianTwinkleMossDraw = FALSE;
  gPendingReptilianneGorgonZeroAtk = FALSE;
  ClearRedDragonArchfiendPending();
  ClearReptilianneScyllaPending();
  ClearContinuousDestructionPunchPending();
  ClearAmazonessHeirloomPending();
  EffectOncePerDuel_ResetDuelState();
  EffectMarkTarget_ResetDuelState();
  EffectZoneLock_ResetDuelState();
  TourOfDoom_ResetDuelState();
  AiDecision_ResetDuelState();
  DuelHelpers_ResetDuelState();
  DestinyHeroDrawhand_ResetDuelState();
  ElShaddollWinda_ClearTurnState();
  HarpieOracle_ClearOnTurnBoundary();
  HarpieLadyElegance_ClearOnTurnBoundary();
  ChaosCommandMagician_ResetDuelState();
  DrainingShield_ResetDuelState();
  CallOfTheHaunted_ResetDuelState();
  Hangman_ResetDuelState();
  ReptilianneLamia_ResetDuelState();
  AmazonessScouts_ResetDuelState();
  CrimsonBlader_ResetDuelState();
  WeissLightsworn_ResetDuelState();
  MorphtronicLantron_ResetDuelState();
  DestinyHeroDoomLordStandby_ResetDuelState();
  DestinyHeroDreamer_ResetDuelState();
  DestinyHeroCaptainTenacious_ResetDuelState();
  CuriousLightsworn_ResetDuelState();
  HeliosDuoMegistus_ResetDuelState();
  DestinyHeroDecider_ResetDuelState();
  DestinyHeroDynatag_ResetDuelState();
  DestinyHeroDreadnoughtServant_ResetDuelState();
  BrionacDragon_ResetDuelState();
  ArcanaForceXv_ResetDuelState();
  GungnirDragon_ResetDuelState();
  CyberSlashHarpieLady_ResetDuelState();
  ArmedDragonLv7_ResetDuelState();
  HarpieConductor_ResetDuelState();
  AncientGearDrill_ResetDuelState();
  AncientGearFactory_ResetDuelState();
  AromaGarden_ResetDuelState();
  BerserkerSoul_ResetDuelState();
  CelestialSwordEatos_ResetDuelState();
  ChainSummoning_ResetDuelState();
  ChickenGame_ResetDuelState();
  ColdWave_ResetDuelState();
  ColosseumCageOfTheGladiatorBeasts_ResetDuelState();
  ContactGate_ResetDuelState();
  CyberneticZone_ResetDuelState();
  DarkFusion_ResetDuelState();
  DarkMagicalCircle_ResetDuelState();
  DarkMagicianCircle_ResetDuelState();
  DifferentDimensionCapsule_ResetDuelState();
  EnEngageNeoSpace_ResetDuelState();
  EnShuffle_ResetDuelState();
  EvilAssault_ResetDuelState();
  FlavianColosseum_ResetDuelState();
  ForbiddenChalice_ResetDuelState();
  ForbiddenDress_ResetDuelState();
  FusionDeployment_ResetDuelState();
  FusionDestiny_ResetDuelState();
  FutureFusion_ResetDuelState();
  GadgetBox_ResetDuelState();
  GenerationNext_ResetDuelState();
  GravekeepersInscription_ResetDuelState();
  HarpieLadyPhoenixFormation_ResetDuelState();
  HarpiesHuntingGround_ResetDuelState();
  HystericSign_ResetDuelState();
  InfectedMail_ResetDuelState();
  InstantContact_ResetDuelState();
  LevelTuning_ResetDuelState();
  LightBarrier_ResetDuelState();
  LightForce_ResetDuelState();
  MoltingEscape_ResetDuelState();
  NepheShaddollFusion_ResetDuelState();
  NeutronBlast_ResetDuelState();
  OverDestiny_ResetDuelState();
  ParallelWorldFusion_ResetDuelState();
  SecondCoinToss_ResetDuelState();
  ShiningSarcophagus_ResetDuelState();
  SupremeKingsCastle_ResetDuelState();
  TheClawOfHermos_ResetDuelState();
  TheGazeOfTimaeus_ResetDuelState();
  EffectAtkDefSwap_ResetDuel();
  Yubel_ClearBattlePending();
  ElementalHeroAbsoluteZero_ResetPendingState();
  gSorlSkipDecrementAfterActivation = FALSE;
  for (i = 0; i < 2; i++) {
    gDuel.duelistbattleState[i].sorlTurns = 0;
    gDuel.duelistbattleState[i].defenseBlocked = 0;
    gDuel.duelistbattleState[i].graveyard = CARD_NONE;
    UnblockSummoning(i);
  }
  TimedDuel_ApplySetupIfActive();
  MechanicsTutorial_ApplySetupIfActive();
}

LYN_REPLACE_CHECK(PlayerTurnMain);
void PlayerTurnMain__Replacement(void) {
  if (DebugAiMode_IsBothSides() == TRUE) {
    AI_Main();
    DebugRuleset_TryEnforceMustPlayMonsterRule();
    if (IsDuelOver() == TRUE)
      return;
    EffectSkeleton_RunDelayedDestroys();
    UpdateDuelGfxExceptField();
    return;
  }

  gIsPlayerTurnOver = 0;
  UpdateDuelGfxExceptField();
  TryActivatingTurnEffects();
  if (IsDuelOver() == TRUE)
    return;
  TryActivatingPermanentEffects();
  if (IsDuelOver() == TRUE)
    return;
  InitButtonMaps();
  MechanicsTutorial_TryShowIntro();
  while (IsDuelOver() != TRUE && gIsPlayerTurnOver != TRUE) {
    unsigned char y = gDuelCursor.currentY;
    switch (ProcessInput__Replacement()) {
      case 1:
        MoveCursorUp();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 2:
        MoveCursorDown();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 3:
        MoveCursorLeft();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 4:
        MoveCursorRight();
        DisplayCardInfoBar();
        sub_8041E70(y, gDuelCursor.currentY);
        break;
      case 5:
        HandleAButtonAction();
        break;
      case 6:
        if (gRuntimeConfig.enable_removed_from_play_zone == TRUE) {
          Duel_RemovedFromPlayViewer_Open(DUEL_PLAYER);
          UpdateAllDuelGfx();
        } else {
          sub_8042F04();
          WaitForVBlank();
          sub_8041014();
        }
        break;
      case 7:
        if (gRuntimeConfig.enable_removed_from_play_zone == TRUE) {
          Duel_RemovedFromPlayViewer_Open(DUEL_OPPONENT);
          UpdateAllDuelGfx();
        } else if (!IsOpponentHandFieldScrollEnabled()) {
          sub_8044B2C();
          UpdateAllDuelGfx();
        } else {
          WaitForVBlank();
        }
        break;
      case 8:
        HandleBButtonAction();
        WaitForVBlank();
        break;
      case 9:
        DeclareLoser(0);
        break;
      case 10:
        DeclareLoser(1);
        break;
      default:
        WaitForVBlank();
        break;
    }
  }

  DebugRuleset_TryEnforceMustPlayMonsterRule();
  if (IsDuelOver() == TRUE)
    return;

  ResolveYubelEndPhaseEffectsAtTurnEnd();
  if (IsDuelOver() == TRUE)
    return;

  TryApplyRedDragonArchfiendEndPhaseEffect();
  if (IsDuelOver() == TRUE)
    return;

  if (gPickZoneState.validator != NULL)
    Duel_RunPickZoneInputLoop();
  if (IsDuelOver() == TRUE)
    return;

  EffectSkeleton_RunDelayedDestroys();
  UpdateDuelGfxExceptField();
}

LYN_REPLACE_CHECK(LockMonsterCardsInRow);
void LockMonsterCardsInRow__Replacement(unsigned char turnRow) {
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[turnRow][i]->id != CARD_NONE
        && (GetTypeGroup(gTurnZones[turnRow][i]->id) == TYPE_GROUP_MONSTER
            || EmbodimentOfApophisZoneIsMonsterForm(gTurnZones[turnRow][i])))
      gTurnZones[turnRow][i]->isLocked = TRUE;
  }

  if (turnRow == ACTIVE_DUELIST_HAND)
    TryUnlockHandForUltimateOfferingExtraSummon();
  if (turnRow == ACTIVE_DUELIST_HAND)
    TryUnlockHandForDoubleSummon();
}

void EnableDoubleSummonForTurn(void) {
  gDoubleSummonExtraSummonPending = TRUE;
  gDoubleSummonExtraSummonUsed = gTurnDuelistBattleState[ACTIVE_DUELIST]->summoningBlocked;

  if (gDoubleSummonExtraSummonUsed)
    UnlockCardsInRow(ACTIVE_DUELIST_HAND);
}

static void TryUnlockHandForDoubleSummon(void) {
  if (!gDoubleSummonExtraSummonPending || gDoubleSummonExtraSummonUsed)
    return;

  gDoubleSummonExtraSummonUsed = TRUE;
  UnlockCardsInRow(ACTIVE_DUELIST_HAND);
}

LYN_REPLACE_CHECK(UnblockTurnSummoning);
void UnblockTurnSummoning__Replacement(unsigned char currPlayer) {
  if (gDuelType == DUEL_TYPE_LINK)
    BeginDuelBoardTurn();
  gTurnDuelistBattleState[currPlayer]->summoningBlocked = 0;
  gDoubleSummonExtraSummonPending = FALSE;
  gDoubleSummonExtraSummonUsed = FALSE;
  DebugRuleset_ResetTurnAttack();
  OneAttackPerTurn_ResetTurn();
  NoAttackOnSummonTurn_ClearAllMarks();
  WorldSuppression_ClearNegation();
}

LYN_REPLACE_CHECK(TryDisplaySorlTurnsRemainingText);
void TryDisplaySorlTurnsRemainingText__Replacement(void) {
  u8 turns = gDuel.duelistbattleState[WhoseTurn()].sorlTurns;

  if (turns == 0)
    return;
  if (FindActiveSorlZone() == NULL)
    return;

  Sorl_ShowTurnsRemainingText(turns);
}

LYN_REPLACE_CHECK(DecrementSorlTurns);
void DecrementSorlTurns__Replacement(unsigned char currPlayer) {
  struct DuelCard *sorlZone = FindActiveSorlZone();
  u8 blockedDuelist;
  u8 turns;

  (void)currPlayer;

  if (sorlZone == NULL) {
    gDuel.duelistbattleState[DUEL_PLAYER].sorlTurns = 0;
    gDuel.duelistbattleState[DUEL_OPPONENT].sorlTurns = 0;
    return;
  }

  blockedDuelist = GetSorlBlockedDuelistByZone(sorlZone);
  if (blockedDuelist >= 2)
    return;

  turns = gDuel.duelistbattleState[blockedDuelist].sorlTurns;
  if (turns == 0)
    return;

  turns--;
  gDuel.duelistbattleState[blockedDuelist].sorlTurns = turns;

  if (turns == 0) {
    ClearZoneAndSendMonToGraveyard(sorlZone,
        blockedDuelist == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER);
  }
}

LYN_REPLACE_CHECK(ClearZone);
void ClearZone__Replacement(struct DuelCard *zone) {
  EffectEvent_EmitSentToGraveyard(zone);
  Effect_OnZoneLeave(zone);
  EffectTurnStages_OnZoneLeave(zone);
  EffectSpecialSummon_Set(zone, FALSE);
  EffectCellGb_OnZoneCleared(zone);
  EffectSynchroRecord_Clear(zone); /* DT8b */
  EffectSkeleton_ForgetEndPhaseReturn(zone);
  EffectMarkTarget_OnZoneLeave(zone);
  EffectZoneLock_OnZoneLeave(zone);
  TryApplyFutureFusionOnMonsterLeave(zone);
  FutureFusion_OnZoneCleared(zone);
  OnCustomFieldSpellZoneCleared(zone);
  OnDynamicEquipZoneAboutToClear(zone);
  OnEmbodimentOfApophisZoneAboutToClear(zone);
  ClearRiryokuAtkDeltaForZone(zone);
  PowerBond_ClearAtkBonusForZone(zone);
  EffectAtkScale_OnZoneCleared(zone);
  EffectStatDelta_OnZoneCleared(zone);
  EffectSkeleton_ClearDelayedDestroyZone(zone);
  EffectAtkDefSwap_OnZoneCleared(zone);
  TheWickedDreadroot_OnZoneCleared(zone);
  TheWickedAvatar_OnZoneCleared(zone);
  ElementalHeroGaia_OnZoneCleared(zone);
  ElementalHeroAbsoluteZero_OnZoneCleared(zone);
  ElementalHeroTheShining_OnZoneCleared(zone);

  if (zone->id == THE_GRAND_JUPITER)
    ClearTheGrandJupiterEquipsForJupiterZone(zone);
  else {
    u8 fixedRow;
    u8 fixedCol;

    if (Duel_FindFixedZone(zone, &fixedRow, &fixedCol)
        && (fixedRow == OPPONENT_BACKROW || fixedRow == PLAYER_BACKROW)
        && IsGrandJupiterEquipZone(fixedRow, fixedCol))
      ClearTheGrandJupiterEquipSlot(fixedRow, fixedCol);
  }

  if (zone->id == SWORDS_OF_REVEALING_LIGHT && zone->isFaceUp == TRUE) {
    u8 blockedDuelist = GetSorlBlockedDuelistByZone(zone);

    if (blockedDuelist < 2)
      gDuel.duelistbattleState[blockedDuelist].sorlTurns = 0;
  }

  InstantContact_ClearRestrictedSummon(zone);
  zone->id = CARD_NONE;
  zone->isFaceUp = 0;
  zone->isLocked = 0;
  zone->isDefending = 0;
  zone->unkTwo = 0;
  zone->unkThree = 0;
  zone->effectExhausted = 0;
  zone->effectUsedThisTurn = 0;
  ResetPermStage(zone);
  ResetTempStage(zone);
  zone->unk4 = 0;
  zone->willChangeSides = 0;
  ElementalHeroNeosAlius_ClearZone(zone);
  ClearGreatMajuGarzettBoardStatsForZone(zone);
  ClearTheTyrantNeptuneBoardStatsForZone(zone);
  ClearChimeratechOverdragonBoardStatsForZone(zone);
  EvilHeroDarkGaia_ClearBoardStatsForZone(zone);
  TributeMark_ClearZone(zone);
  NoAttackOnSummonTurn_ClearZoneMark(zone);
  RecalculateAllDynamicEquips();
  SixCardHand_OnZoneCleared(zone);
}

LYN_REPLACE_CHECK(CopyCard);
void CopyCard__Replacement(struct DuelCard *dst, struct DuelCard *src)
{
  u8 checkSliferSummonPenalty = ShouldApplySliferSummonPenalty(dst, src);
  u8 markNoAttackOnSummonOnHandSummon = FALSE;
  u8 dstFixedRow;
  u8 dstFixedCol;

  if (dst->id == CARD_NONE && src->id != CARD_NONE
      && GetTypeGroup(src->id) == TYPE_GROUP_MONSTER
      && Duel_ZoneIsHandSlot(src)
      && Duel_FindFixedMonsterZone(dst, &dstFixedRow, &dstFixedCol)) {
    if (!Effect_OppMonsterCapAllows(dstFixedRow) || Effect_ZoneLocked(dstFixedRow, dstFixedCol))
      return;
    markNoAttackOnSummonOnHandSummon = TRUE;
  }

  if (ShouldPayHandPlayLpCostForHandToFieldCopy(dst, src)) {
    if (!TryPayHandPlayLpCost())
      return;
  }

  if (EffectEvent_ShouldSuppressSentToGyOnCopy(dst, src))
    gSuppressSentToGyEvent = TRUE;

  dst->id = src->id;
  SetPermStage(dst, PermStage(src));
  ResetTempStage(dst);
  dst->unk4 = src->unk4;
  dst->isFaceUp = src->isFaceUp;
  dst->isLocked = src->isLocked;
  dst->isDefending = src->isDefending;
  dst->unkTwo = src->unkTwo;
  dst->unkThree = src->unkThree;
  dst->willChangeSides = src->willChangeSides;
  dst->effectExhausted = src->effectExhausted;
  dst->effectUsedThisTurn = src->effectUsedThisTurn;
  TributeMark_TransferZone(dst, src);
  NoAttackOnSummonTurn_TransferZoneMark(dst, src);
  RecalculateAllDynamicEquips();

  if (checkSliferSummonPenalty)
    MaybeApplySliferSummonPenaltyAfterCopy(dst);

  if (dst->id != CARD_NONE && GetTypeGroup(dst->id) == TYPE_GROUP_MONSTER) {
    Duel_NotifyMonsterZoneChanged(dst);
    if (markNoAttackOnSummonOnHandSummon)
      NoAttackOnSummonTurn_OnMonsterPlacement(dst);
    TryAmazonessBabyTigerOnAmazonessPlacement(dst);
    TryTheWickedDreadrootOnMonsterPlacement(dst);
    TryElementalHeroAbsoluteZeroOnMonsterPlacement(dst);
  }
}

s8 ComputeFinalStage(const struct DuelCard *zone)
{
  int stage;

  if (zone == NULL)
    return 0;

  stage = zone->permStage + zone->tempStage + GetDynamicEquipStageDelta(zone);

  /* ponytail: Orichalcos debug — only check field spell ID */
  if (gActiveCustomFieldSpellId == CUSTOM_FIELD_SPELL_SEAL_OF_ORICHALCOS)
    stage++;

  /* Full guarded check — commented out for debugging
  if (gActiveCustomFieldSpellId == CUSTOM_FIELD_SPELL_SEAL_OF_ORICHALCOS
      && zone->id != CARD_NONE
      && GetTypeGroup(zone->id) == TYPE_GROUP_MONSTER
      && gActiveFieldSpellController != FIELD_SPELL_CONTROLLER_NONE
      && GetDuelistForZone(zone) == gActiveFieldSpellController
      && !IsWorldSuppressionNegatingFieldSpell(SEAL_OF_ORICHALCOS))
    stage++;
  */

  if (stage > 127)
    stage = 127;
  if (stage < -128)
    stage = -128;

  return (s8)stage;
}

LYN_REPLACE_CHECK(GetFinalStage);
int GetFinalStage__Replacement(struct DuelCard *zone)
{
  gSetFinalStatZone = zone;
  /* Leave gSetFinalStatZone set for the paired SetFinalStat (battle damage, etc.). */
  return ComputeFinalStage(zone);
}

/* An LP action (ids 7-10, the Set*LifePoints* calls) that HandleAtkAndLifePointsAction has applied: ON_LP_GAIN for a gain
 * (7 player, 10 opponent), ON_LP_LOSS for a loss (8 player, 9 opponent; flagged EFFECT_EVENT_LP_EFFECT). The amount is the
 * action's requested amount. The action keeps only the post-action LP, so a loss that reaches 0 or a gain past 65000 reports
 * the requested amount, not the applied one. The action id is cleared here, so a later CheckLoserFlags with no new action
 * (a stale id, e.g. after Slifer's Duel_DestroyZone) emits nothing. */
static void EmitLpActionEvent(void)
{
  u8 actionId = sActionData.id;
  u8 fixedDuelist;
  u8 isGain;
  u16 amount;

  switch (actionId) {
  case 7:
    fixedDuelist = DUEL_PLAYER;
    isGain = TRUE;
    amount = sActionData.playerCardAtkOrLifePointsMod;
    break;
  case 8:
    fixedDuelist = DUEL_PLAYER;
    isGain = FALSE;
    amount = sActionData.playerCardAtkOrLifePointsMod;
    break;
  case 9:
    fixedDuelist = DUEL_OPPONENT;
    isGain = FALSE;
    amount = sActionData.opponentCardAtkOrLifePointsMod;
    break;
  case 10:
    fixedDuelist = DUEL_OPPONENT;
    isGain = TRUE;
    amount = sActionData.opponentCardAtkOrLifePointsMod;
    break;
  default:
    return;
  }

  sActionData.id = 0;
  if (amount == 0 || IsDuelOver() == TRUE)
    return;
  EffectEvent_EmitLpChange(fixedDuelist, isGain ? (s32)amount : -(s32)amount,
                           isGain ? 0 : EFFECT_EVENT_LP_EFFECT);
}

LYN_REPLACE_CHECK(CheckLoserFlags);
void CheckLoserFlags__Replacement(void)
{
  u8 actionId = sActionData.id;
  u16 doppelgangerDamage = 0;

  if (sActionData.flags & FLAG_LOSER_PLAYER)
    DeclareLoser(DUEL_PLAYER);
  if (sActionData.flags & FLAG_LOSER_OPPONENT)
    DeclareLoser(DUEL_OPPONENT);

  if (actionId == 9)
    doppelgangerDamage = sActionData.opponentCardAtkOrLifePointsMod;
  else if (actionId == 8)
    doppelgangerDamage = sActionData.playerCardAtkOrLifePointsMod;

  EmitLpActionEvent();

  if (actionId == 9 && doppelgangerDamage > 0)
    TryApplyDoppelgangerAfterEffectDamage(DUEL_OPPONENT, doppelgangerDamage);
  else if (actionId == 8 && doppelgangerDamage > 0)
    TryApplyDoppelgangerAfterEffectDamage(DUEL_PLAYER, doppelgangerDamage);
}

LYN_REPLACE_CHECK(UnlockCardsInRow);
void UnlockCardsInRow__Replacement(unsigned char turnRow)
{
  u8 i;

  if (turnRow == ACTIVE_DUELIST_MONSTER_ROW) {
    ClearElementalHeroWildedgeState();
    ClearChimeratechOverdragonAttacksUsed();
    ClearElementalHeroIceEdgeDirectAttackFlags();
    ClearCyberneticFusionSupport();
  }

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    struct DuelCard *zone = gTurnZones[turnRow][i];

    if (zone->id == CARD_NONE)
      continue;

    zone->effectUsedThisTurn = FALSE;

    zone->isLocked = FALSE;
  }
}

/* DT9 (revision 1, Cyber Kirin): the vanilla life-point setters that monster_effects.c uses for effect damage (action ids 8 and
 * 9, the vanilla effects such as Catapult Turtle, Penguin Torpedo, Reflect Bounder). A flagged duelist takes 0 from them
 * (EffectNoEffectDamage_Blocks, effect_no_effect_damage.c). The body is the vanilla one with the amount changed; sActionData is
 * the CheckLoserActionData declared above (the same layout as struct Unk2023E80 in src/duel/code_803F02C.c). */
LYN_REPLACE_CHECK(SetPlayerLifePointsToSubtract);
void SetPlayerLifePointsToSubtract__Replacement(unsigned lifePoints) {
  if (!gLpApplyingDelta && EffectNoEffectDamage_Blocks(DUEL_PLAYER))
    lifePoints = 0;
  sActionData.id = 8;
  sActionData.unk1A = 0;
  sActionData.unk1B = 1;
  sActionData.playerCardAtkOrLifePointsMod = lifePoints;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

LYN_REPLACE_CHECK(SetOpponentLifePointsToSubtract);
void SetOpponentLifePointsToSubtract__Replacement(unsigned lifePoints) {
  if (!gLpApplyingDelta && EffectNoEffectDamage_Blocks(DUEL_OPPONENT))
    lifePoints = 0;
  sActionData.id = 9;
  sActionData.unk1A = 0;
  sActionData.unk1B = 1;
  sActionData.opponentCardAtkOrLifePointsMod = lifePoints;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}
