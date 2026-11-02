#include "global.h"
#include "effect_global_rules.h"
#include "effect_events.h"
#include "ancient_gear_attack_lock.h"
#include "common-chax.h"
#include "aroma_jar.h"
#include "flip_deck_search.h"
#include "call_of_the_haunted.h"
#include "constants/card_ids.h"
#include "embodiment_of_apophis.h"
#include "configs/runtime.h"
#include "debug_ruleset.h"
#include "duel_helpers.h"
#include "effect_trap_window.h"
#include "cyber_barrier_dragon.h"
#include "elemental_hero_core.h"
#include "elemental_hero_ice_edge.h"
#include "cats_ear_tribe.h"
#include "spirit_ryu.h"
#include "graveyard_effects.h"
#include "tyrant_wing.h"
#include "extra_attack_unk4.h"
#include "the_tripper_mercury.h"
#include "chimeratech_overdragon.h"
#include "elemental_hero_wildedge.h"
#include "the_unhappy_maiden.h"
#include "vampire_baby.h"
#include "ghost_knight_of_jackal.h"
#include "goyo_guardian.h"
#include "toll.h"
#include "the_dark_door.h"
#include "hamon_lord_of_striking_thunder.h"

struct AI_Command {
  u16 action;
  u8 zone1Position;
  u8 zone2Position;
  u8 zone3Position;
  u8 zone4Position;
  u8 zone5Position;
  u8 zone6Position;
};

extern struct AI_Command sAI_Command;

void sub_801BC00(void);
void sub_8022080(void);
void CheckGraveyardAndLoserFlags(void);
void HandleAtkAndLifePointsAction(void);
void SetAttackAction(s32, s32);
void UpdateAllDuelGfx(void);
void ResolveTheUnhappyMaidenBattleEffect(void);
void ResolveVampireBabyBattleEffect(void);
void ResolveGhostKnightOfJackalBattleEffect(void);
void ResolveArcanaForceViiChariotBattleEffect(void);
void ResolveAmazonessTraineeBattleEffect(void);
void ResolveHyperHammerheadBattleEffect(void);
void ResolveDDWarriorBattleEffect(void);
void ResolveDesKangarooBattleEffect(void);
void ResolveContinuousDestructionPunchBattleEffect(void);
void ResolveAmazonessHeirloomBattleEffect(void);
void ResolveCoffinSellerBattleEffect(void);
void ResolveYubelAttackedReflectEffect(void);
void FinishGraveyardDrawBattleResolve(void);

struct CallOfTheHauntedAttackResume {
  u8 valid;
  u8 isDirect;
  u8 attackerRow;
  u8 attackerCol;
  u8 defenderRow;
  u8 defenderCol;
};
extern struct CallOfTheHauntedAttackResume gCallOfTheHauntedAttackResume;
extern u8 gRevivedMonsterTurnCol;
extern u8 gAttackTollAlreadyPaid;
extern u8 gAiResimulateAttackerRow;
extern u8 gAiResimulateAttackerCol;

void CallOfTheHauntedRequestAiResimulate(void)
{
  if (gHideEffectText)
    return;

  gAiResimulateAfterCallOfTheHaunted = TRUE;
  gAiResimulateAttackerRow = sAI_Command.zone1Position >> 4;
  gAiResimulateAttackerCol = sAI_Command.zone1Position & 0xF;
  gCallOfTheHauntedAttackResume.valid = FALSE;
}

void CallOfTheHauntedUnlockAiAttackerAfterTrap(void)
{
  struct DuelCard *zone;

  if (gAiResimulateAttackerRow != 0xFF) {
    zone = gTurnZones[gAiResimulateAttackerRow][gAiResimulateAttackerCol];
    gAiResimulateAttackerRow = 0xFF;
    gAiResimulateAttackerCol = 0xFF;
  } else if (GetTypeGroup(gTrapEffectData.originCardId) == TYPE_GROUP_MONSTER) {
    zone = gTurnZones[gTrapEffectData.originRow][gTrapEffectData.originCol];
  } else {
    return;
  }

  if (zone->id != CARD_NONE)
    UnlockCard(zone);
}
void MarkCallOfTheHauntedAttackTollPaid(void)
{
  gAttackTollAlreadyPaid = TRUE;
}

void NoteCallOfTheHauntedRevivedMonster(u8 turnCol)
{
  gRevivedMonsterTurnCol = turnCol;
}

u8 CallOfTheHauntedRedirectsDirectAttack(u8 *defenderFixedCol)
{
  struct DuelCard *zone;

  if (defenderFixedCol == NULL || gRevivedMonsterTurnCol == 0xFF)
    return FALSE;

  zone = gTurnZones[INACTIVE_DUELIST_MONSTER_ROW][gRevivedMonsterTurnCol];
  if (zone->id == CARD_NONE)
    return FALSE;

  *defenderFixedCol = gRevivedMonsterTurnCol;
  return TRUE;
}

static u8 FindTurnZoneForCard(struct DuelCard *zone, u8 *row, u8 *col)
{
  u8 i;
  u8 j;

  if (zone == NULL)
    return FALSE;

  for (i = 0; i < 4; i++) {
    for (j = 0; j < MAX_ZONES_IN_ROW; j++) {
      if (gTurnZones[i][j] == zone) {
        *row = i;
        *col = j;
        return TRUE;
      }
    }
  }

  return FALSE;
}

void PrepareCallOfTheHauntedAttackResume(struct DuelCard *attacker,
    struct DuelCard *defender)
{
  u8 row;
  u8 col;

  if (attacker == NULL || attacker->id == CARD_NONE)
    return;
  if (!FindTurnZoneForCard(attacker, &row, &col))
    return;

  gCallOfTheHauntedAttackResume.valid = TRUE;
  gCallOfTheHauntedAttackResume.attackerRow = row;
  gCallOfTheHauntedAttackResume.attackerCol = col;

  if (defender != NULL && defender->id != CARD_NONE
      && FindTurnZoneForCard(defender, &row, &col)) {
    gCallOfTheHauntedAttackResume.isDirect = FALSE;
    gCallOfTheHauntedAttackResume.defenderRow = row;
    gCallOfTheHauntedAttackResume.defenderCol = col;
    return;
  }

  gCallOfTheHauntedAttackResume.isDirect = TRUE;
}

void SaveCallOfTheHauntedAttackResume(void)
{
  u8 row2;
  u8 col2;
  u8 row3;
  u8 col3;

  gCallOfTheHauntedAttackResume.valid = TRUE;
  gCallOfTheHauntedAttackResume.attackerRow = gTrapEffectData.originRow;
  gCallOfTheHauntedAttackResume.attackerCol = gTrapEffectData.originCol;

  if (WhoseTurn() == DUEL_PLAYER
      && gTrapEffectData.originRow == gDuelCursor.currentY
      && gTrapEffectData.originCol == gDuelCursor.currentX
      && gDuelCursor.currentY == ACTIVE_DUELIST_MONSTER_ROW) {
    gCallOfTheHauntedAttackResume.isDirect = TRUE;
    return;
  }

  if (WhoseTurn() == DUEL_PLAYER
      && gTrapEffectData.originRow == gDuelCursor.destY
      && gTrapEffectData.originCol == gDuelCursor.destX
      && gDuelCursor.currentY == INACTIVE_DUELIST_MONSTER_ROW) {
    gCallOfTheHauntedAttackResume.isDirect = FALSE;
    gCallOfTheHauntedAttackResume.defenderRow = gDuelCursor.currentY;
    gCallOfTheHauntedAttackResume.defenderCol = gDuelCursor.currentX;
    return;
  }

  row2 = sAI_Command.zone1Position >> 4;
  col2 = sAI_Command.zone1Position & 0xF;
  row3 = sAI_Command.zone2Position >> 4;
  col3 = sAI_Command.zone2Position & 0xF;

  if (row2 == gTrapEffectData.originRow && col2 == gTrapEffectData.originCol
      && row3 == INACTIVE_DUELIST_MONSTER_ROW
      && col3 < MAX_ZONES_IN_ROW
      && gTurnZones[row3][col3]->id != CARD_NONE) {
    gCallOfTheHauntedAttackResume.isDirect = FALSE;
    gCallOfTheHauntedAttackResume.defenderRow = row3;
    gCallOfTheHauntedAttackResume.defenderCol = col3;
    return;
  }

  gCallOfTheHauntedAttackResume.isDirect = TRUE;
}

static u8 FixedColForZone(struct DuelCard *zone, u8 fixedRow)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gFixedZones[fixedRow][i] == zone)
      return i;
  }

  return 0;
}

static u8 SoleMonsterRedirectsAttack(u8 *defenderTurnCol)
{
  u8 col;
  u8 monsterCount = 0;
  u8 soleMonsterCol = 0xFF;
  struct DuelCard *zone;

  if (defenderTurnCol == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[INACTIVE_DUELIST_MONSTER_ROW][col];
    if (zone->id == CARD_NONE)
      continue;
    monsterCount++;
    soleMonsterCol = col;
  }

  if (monsterCount != 1)
    return FALSE;

  *defenderTurnCol = soleMonsterCol;
  return TRUE;
}

static u8 ShouldRedirectToRevivedMonster(u8 *defenderTurnCol)
{
  u8 revivedCol = gRevivedMonsterTurnCol;

  if (defenderTurnCol == NULL)
    return FALSE;

  if (revivedCol != 0xFF
      && gTurnZones[INACTIVE_DUELIST_MONSTER_ROW][revivedCol]->id != CARD_NONE) {
    if (gCallOfTheHauntedAttackResume.isDirect) {
      *defenderTurnCol = revivedCol;
      return TRUE;
    }
    if (SoleMonsterRedirectsAttack(defenderTurnCol))
      return TRUE;
  }

  return SoleMonsterRedirectsAttack(defenderTurnCol);
}

static u8 TryPayResumeAttackToll(void)
{
  if (gAttackTollAlreadyPaid) {
    gAttackTollAlreadyPaid = FALSE;
    return IsDuelOver() != TRUE;
  }

  return TryPayAttackFieldCosts();
}

void CallOfTheHauntedShowActivationText(void)
{
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = CALL_OF_THE_HAUNTED;
    gCardEffectTextData.cardId2 = gTrapEffectData.originCardId;
    ActivateCardEffectText();
  }
}

void TryResumeInterruptedAttackAfterCallOfTheHaunted(void)
{
  u8 playerCol;
  u8 opponentCol;
  u8 defenderTurnCol;
  u8 attackerFixedCol;
  u8 isDirect;
  struct DuelCard *attacker;
  struct DuelCard *defender;

  if (!gCallOfTheHauntedAttackResume.valid)
    return;

  if (IsDuelOver() == TRUE)
    return;

  attacker = gTurnZones[gCallOfTheHauntedAttackResume.attackerRow][gCallOfTheHauntedAttackResume.attackerCol];
  if (attacker->id == CARD_NONE)
    return;

  attacker->isDefending = FALSE;
  attacker->isFaceUp = TRUE;
  attacker->isLocked = TRUE;

  if (!TryPayResumeAttackToll())
    return;

  gTrapEffectData.originRow = gCallOfTheHauntedAttackResume.attackerRow;
  gTrapEffectData.originCol = gCallOfTheHauntedAttackResume.attackerCol;
  gTrapEffectData.originCardId = attacker->id;
  if (TryNegateDeclaredAttackWithCyberBarrierDragon()) {
    sub_801BC00();
    UpdateAllDuelGfx();
    return;
  }

  isDirect = gCallOfTheHauntedAttackResume.isDirect;

  if (ShouldRedirectToRevivedMonster(&defenderTurnCol)) {
    defender = gTurnZones[INACTIVE_DUELIST_MONSTER_ROW][defenderTurnCol];
    EffectEvent_FlipFaceUp(defender);
    TryAromaJarOnFaceUp(defender);
    TryActivateFlipDeckSearchOnFaceUp(defender);

    if (WhoseTurn() == DUEL_PLAYER) {
      playerCol = FixedColForZone(attacker, PLAYER_MONSTER_ROW);
      opponentCol = FixedColForZone(defender, OPPONENT_MONSTER_ROW);
    } else {
      playerCol = FixedColForZone(defender, PLAYER_MONSTER_ROW);
      opponentCol = FixedColForZone(attacker, OPPONENT_MONSTER_ROW);
    }

    SetAttackAction(playerCol, opponentCol);
  } else if (isDirect) {
    attackerFixedCol = (WhoseTurn() == DUEL_PLAYER)
        ? FixedColForZone(attacker, PLAYER_MONSTER_ROW)
        : FixedColForZone(attacker, OPPONENT_MONSTER_ROW);
    PerformDirectAttackOrRedirectToEmbodimentOfApophis(attackerFixedCol);
  } else {
    defender = gTurnZones[gCallOfTheHauntedAttackResume.defenderRow][gCallOfTheHauntedAttackResume.defenderCol];
    if (defender->id == CARD_NONE)
      return;

    EffectEvent_FlipFaceUp(defender);
    TryAromaJarOnFaceUp(defender);
    TryActivateFlipDeckSearchOnFaceUp(defender);

    if (WhoseTurn() == DUEL_PLAYER) {
      playerCol = FixedColForZone(attacker, PLAYER_MONSTER_ROW);
      opponentCol = FixedColForZone(defender, OPPONENT_MONSTER_ROW);
    } else {
      playerCol = FixedColForZone(defender, PLAYER_MONSTER_ROW);
      opponentCol = FixedColForZone(attacker, OPPONENT_MONSTER_ROW);
    }

    SetAttackAction(playerCol, opponentCol);
  }

  gCallOfTheHauntedAttackResume.valid = FALSE;
  gRevivedMonsterTurnCol = 0xFF;

  TrapWindow_RunAttackPassThrough();
  TryApplyElementalHeroCoreAtkDouble();
  TryApplyCatsEarTribeToPendingAction();
  TryApplySpiritRyuToPendingAction();
  HandleAtkAndLifePointsAction();
  DebugRuleset_MarkAttackUsed();
  OneAttackPerTurn_MarkUsed();
  CheckGraveyardAndLoserFlags();
  TryUnlockTheTripperMercuryForSecondAttack(attacker);
  TryUnlockChimeratechOverdragonForNextAttack(attacker);
  TryUnlockElementalHeroWildedgeForNextAttack(
      attacker,
      isDirect ? NULL
               : gTurnZones[gCallOfTheHauntedAttackResume.defenderRow][gCallOfTheHauntedAttackResume.defenderCol]);
  TryUnlockTyrantWingForSecondAttack(attacker);
  TryUnlockUnk4MarkedExtraAttack(attacker);
  sub_801BC00();
  UpdateAllDuelGfx();
  ResolveTheUnhappyMaidenBattleEffect();
  ResolveVampireBabyBattleEffect();
  ResolveGhostKnightOfJackalBattleEffect();
  ResolveGoyoGuardianBattleEffect();
  ResolveArcanaForceViiChariotBattleEffect();
  ResolveAmazonessTraineeBattleEffect();
  ResolveHyperHammerheadBattleEffect();
  ResolveDDWarriorBattleEffect();
  ResolveDesKangarooBattleEffect();
  ResolveContinuousDestructionPunchBattleEffect();
  ResolveAmazonessHeirloomBattleEffect();
  ResolveCoffinSellerBattleEffect();
  sub_8022080();
  FinishGraveyardDrawBattleResolve();
  ResolveElementalHeroCoreBattledEffect();
  ResolveElementalHeroIceEdgeBattleEffect();
  ResolveYubelAttackedReflectEffect();
}

/* Duel start (InitBoard__Replacement): no revived monster, toll, or AI re-simulation is pending. */
void CallOfTheHaunted_ResetDuelState(void)
{
  gCallOfTheHauntedAttackResume.valid = FALSE;
  gRevivedMonsterTurnCol = 0xFF;
  gAttackTollAlreadyPaid = FALSE;
  gAiResimulateAttackerRow = 0xFF;
  gAiResimulateAttackerCol = 0xFF;
}
