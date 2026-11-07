#include "global.h"
#include "common-chax.h"
#include "ai_actions.h"
#include "ai_decision.h"
#include "call_of_the_haunted.h"
#include "card.h"
#include "constants/card_ids.h"
#include "constants/duel_fields.h"
#include "constants/spell_effects.h"
#include "debug_ruleset.h"
#include "configs/runtime.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_battle_phase.h"
#include "ai_sim.h"
#include "ai_spell_targets.h"
#include "effect_unique.h"
#include "expanded_graveyard.h"
#include "permanent_effect.h"
#include "the_unhappy_maiden.h"

#define AI_ACTION_TABLE_COUNT 0x3B2
#define ZONE_POSITION(row, col) ((row) << 4 | (col))

struct AI_Command {
  u16 action;
  u8 zone1Position;
  u8 zone2Position;
  u8 zone3Position;
  u8 zone4Position;
  u8 zone5Position;
  u8 zone6Position;
};

extern const struct AI_Command gAED58[];
extern struct AI_Command sAI_Command;

void sub_800EE24__Replacement(void);
void sub_800EE94__Replacement(void);
u16 sub_800EF0C(void);

typedef void (*FnVoid)(void);
typedef u8 (*FnU8Void)(void);

static inline void CallThumbVoid(u32 addr)
{
  ((FnVoid)(addr | 1))();
}

static inline u8 CallThumbU8(u32 addr)
{
  return ((FnU8Void)(addr | 1))();
}

void AiClearCommandData(void)
{
  g2021BF8 = 0;
  sAI_Command.action = 0;
  sAI_Command.zone1Position = 0;
  sAI_Command.zone2Position = 0;
  sAI_Command.zone3Position = 0;
  sAI_Command.zone4Position = 0;
  sAI_Command.zone5Position = 0;
  sAI_Command.zone6Position = 0;
}

void AiInitCommandData(u16 arg0)
{
  g2021BF8 = arg0;
  sAI_Command.action = gAED58[arg0].action;
  sAI_Command.zone1Position = gAED58[arg0].zone1Position;
  sAI_Command.zone2Position = gAED58[arg0].zone2Position;
  sAI_Command.zone3Position = gAED58[arg0].zone3Position;
  sAI_Command.zone4Position = gAED58[arg0].zone4Position;
  sAI_Command.zone5Position = gAED58[arg0].zone5Position;
  sAI_Command.zone6Position = gAED58[arg0].zone6Position;
}

static u8 TerrainFieldForCard(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_SPELL)
    return FIELD_ARENA;

  SetCardInfo(cardId);
  if (gCardInfo.spellEffect < SPELL_EFFECT_FOREST || gCardInfo.spellEffect > SPELL_EFFECT_YAMI)
    return FIELD_ARENA;

  return gCardInfo.spellEffect - SPELL_EFFECT_FOREST + FIELD_FOREST;
}

static u16 AiFindActionIndex(u16 action, u8 zone1, u8 zone2)
{
  u16 i;
  u16 start = 0;

  /* ponytail: gAED58 is sorted by action; skip earlier action blocks. */
  while (start < AI_ACTION_TABLE_COUNT && gAED58[start].action < action)
    start++;

  for (i = start; i < AI_ACTION_TABLE_COUNT && gAED58[i].action == action; i++) {
    if (gAED58[i].zone1Position != zone1)
      continue;
    if (zone2 != 0 && gAED58[i].zone2Position != zone2)
      continue;
    return i;
  }

  return 0;
}

/* PG24 MUST_ATTACK (Berserk Gorilla): the AI ends its turn only when no must-attack monster can still attack, so when the AI
 * would end (action 0), this returns the attack for the first pending monster: a direct attack when the opponent has no
 * monster, else an attack on the first opposing monster (face-down ones with the face-down action). 0 when nothing is pending. */
static u16 AiForceMustAttackAction(void)
{
  u8 col;
  u8 oppCol;
  u16 actionIndex;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][col];

    if (!EffectBattlePhase_MustAttackCanAttack(zone))
      continue;
    for (oppCol = 0; oppCol < MAX_ZONES_IN_ROW; oppCol++) {
      struct DuelCard *target = gTurnZones[INACTIVE_DUELIST_MONSTER_ROW][oppCol];
      u16 action;

      if (target == NULL || target->id == CARD_NONE)
        continue;
      action = (target->isDefending && !target->isFaceUp) ? AI_ACTION_ATTACK_FACE_DOWN_NO_TRAP
                                                          : AI_ACTION_ATTACK_FACE_UP_NO_TRAP;
      actionIndex = AiFindActionIndex(action, ZONE_POSITION(ACTIVE_DUELIST_MONSTER_ROW, col),
                                      ZONE_POSITION(INACTIVE_DUELIST_MONSTER_ROW, oppCol));
      if (actionIndex != 0)
        return actionIndex;
    }
    actionIndex = AiFindActionIndex(AI_ACTION_DIRECT_ATTACK_NO_TRAP, ZONE_POSITION(ACTIVE_DUELIST_MONSTER_ROW, col), 0);
    if (actionIndex != 0)
      return actionIndex;
  }
  return 0;
}

static u8 BackrowHasTerrainSpellWaiting(u8 targetField)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[ACTIVE_DUELIST_BACKROW][col];

    if (zone->id == CARD_NONE)
      continue;
    if (TerrainFieldForCard(zone->id) == targetField)
      return TRUE;
  }

  return FALSE;
}

static u16 AiForceTerrainFieldSpellAction(void)
{
  u8 col;
  u8 handCol;
  u8 backrowCol;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    u8 targetField = TerrainFieldForCard(gTurnZones[ACTIVE_DUELIST_BACKROW][col]->id);
    u16 actionIndex;

    if (targetField == FIELD_ARENA || gDuel.field == targetField)
      continue;
    if (Duel_IsCardActivationBlocked(gTurnZones[ACTIVE_DUELIST_BACKROW][col]->id))
      continue;

    actionIndex = AiFindActionIndex(
        AI_ACTION_ACTIVATE_NORMAL_SPELL_NO_TRAP,
        ZONE_POSITION(ACTIVE_DUELIST_BACKROW, col),
        0);
    if (actionIndex != 0)
      return actionIndex;
  }

  for (handCol = 0; handCol < MAX_ZONES_IN_ROW; handCol++) {
    u8 targetField = TerrainFieldForCard(gTurnZones[ACTIVE_DUELIST_HAND][handCol]->id);

    if (targetField == FIELD_ARENA || gDuel.field == targetField)
      continue;
    if (BackrowHasTerrainSpellWaiting(targetField))
      continue;

    for (backrowCol = 0; backrowCol < MAX_ZONES_IN_ROW; backrowCol++) {
      u16 actionIndex;

      if (gTurnZones[ACTIVE_DUELIST_BACKROW][backrowCol]->id != CARD_NONE)
        continue;

      actionIndex = AiFindActionIndex(
          AI_ACTION_PLACE_NORMAL_SPELL,
          ZONE_POSITION(ACTIVE_DUELIST_HAND, handCol),
          ZONE_POSITION(ACTIVE_DUELIST_BACKROW, backrowCol));
      if (actionIndex != 0)
        return actionIndex;
    }
  }

  return 0;
}

/* ponytail: place priority outranks activate, so fast_ai can set Raigeki then idle.
 * Force-flip set normals with live targets (same idea as terrain force above).
 * Accepted design (TMA2): a manual Trap (TRAP_MANUAL_ACTIVATE) is forced here like a set normal Spell. Its scored priority
 * stays AI_PRIORITY_DISABLE (spellEffect 2 -> sub_80125B8), exactly as skeleton Spells score, so the AI activates it through
 * this forced path and not through the priority table. AiIsManualTrapReady is the only gate for a Trap. */
static u16 AiForceSetNormalSpellActivation(void)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[ACTIVE_DUELIST_BACKROW][col];
    u16 actionIndex;

    if (zone->id == CARD_NONE)
      continue;
    if (GetTypeGroup(zone->id) == TYPE_GROUP_TRAP) {
      /* TRAP_MANUAL_ACTIVATE: a face-down manual Trap whose gate passes, as a set normal Spell. */
      if (!AiIsManualTrapReady(zone))
        continue;
    } else {
      if (GetTypeGroup(zone->id) != TYPE_GROUP_SPELL)
        continue;
      if (GetSpellType(zone->id) != SPELL_TYPE_NORMAL)
        continue;
      if (!AiSpellZoneCanActivate(zone))
        continue;
    }

    actionIndex = AiFindActionIndex(
        AI_ACTION_ACTIVATE_NORMAL_SPELL_NO_TRAP,
        ZONE_POSITION(ACTIVE_DUELIST_BACKROW, col),
        0);
    if (actionIndex != 0)
      return actionIndex;

    actionIndex = AiFindActionIndex(
        AI_ACTION_ACTIVATE_NORMAL_SPELL_WITH_TRAP,
        ZONE_POSITION(ACTIVE_DUELIST_BACKROW, col),
        0);
    if (actionIndex != 0)
      return actionIndex;
  }

  return 0;
}

extern u8 gAiSimInBatch;

extern struct AiActionPriorityTable *gUnk_8DFF6A4;

void UpdateDuelGfxExceptField(void);
void TryActivatingPermanentEffects(void);

void AiSimulateAllCandidateActions(void)
{
  u16 i;
  u8 prune = gRuntimeConfig.fast_ai;
  u8 fullSims = 0;
  u8 budget = prune ? AiSimFullSimBudget() : 0xFF;
  u16 pending[48];
  u8 pendingCount = 0;
  u8 pendingHigh[48];
  u8 highCount = 0;

  if (prune)
    AiSimScanBoard();

  AiSimBatchGraveyardSave();
  gAiSimInBatch = TRUE;
  gHideEffectText = 1;

  AiClearCommandData();
  CallThumbVoid(0x0800F108);

  for (i = 0; i < AI_ACTION_TABLE_COUNT; i++) {
    u16 action;

    if (prune && AiSimQuickReject(i))
      continue;
    /* DT6 (Soul Levy, "You can only control 1"): a Set from hand the uniqueness rule refuses is not a candidate. */
    if (EffectUnique_AiSetBlocked(i))
      continue;
    AiInitCommandData(i);
    if (CallThumbU8(0x0801A08C) != 1)
      continue;

    if (prune && AiSimTryRecordLightAttack(i))
      continue;

    if (!prune) {
      sub_800EE24__Replacement();
      CallThumbVoid(0x0800F1EC);
      CallThumbVoid(0x0800E0F8);
      TryActivatingPermanentEffects();
      CallThumbVoid(0x0800F248);
      sub_800EE94__Replacement();
      continue;
    }

    /* Queue non-attack full sims; high-impact first later. */
    action = gAED58[i].action;
    if (pendingCount < 48) {
      if (IsAiHighImpactAction(action) || IsAiActivateSpellAction(action))
        pendingHigh[highCount++] = (u8)pendingCount;
      pending[pendingCount++] = i;
    }
  }

  /* Skip non-attack sims when a light-scored attack already hit lethal. */
  if (prune && !AiSimFoundLethal()) {
    u8 p;

    /* High-impact first, then the rest, until budget. */
    for (p = 0; p < highCount && fullSims < budget; p++) {
      i = pending[pendingHigh[p]];
      AiInitCommandData(i);
      sub_800EE24__Replacement();
      CallThumbVoid(0x0800F1EC);
      CallThumbVoid(0x0800E0F8);
      if (AiSimFieldNeedsPermanentRescan())
        TryActivatingPermanentEffects();
      CallThumbVoid(0x0800F248);
      if (*(u32 *)((u8 *)gUnk_8DFF6A4 + 0x2298) >= AI_PRIORITY_LETHAL_MIN) {
        AiSimMarkLethalFound();
        sub_800EE94__Replacement();
        fullSims++;
        break;
      }
      sub_800EE94__Replacement();
      fullSims++;
      pending[pendingHigh[p]] = 0xFFFF;
    }
    for (p = 0; p < pendingCount && fullSims < budget && !AiSimFoundLethal(); p++) {
      if (pending[p] == 0xFFFF)
        continue;
      i = pending[p];
      AiInitCommandData(i);
      sub_800EE24__Replacement();
      CallThumbVoid(0x0800F1EC);
      CallThumbVoid(0x0800E0F8);
      if (AiSimFieldNeedsPermanentRescan())
        TryActivatingPermanentEffects();
      CallThumbVoid(0x0800F248);
      if (*(u32 *)((u8 *)gUnk_8DFF6A4 + 0x2298) >= AI_PRIORITY_LETHAL_MIN)
        AiSimMarkLethalFound();
      sub_800EE94__Replacement();
      fullSims++;
    }
  }

  gAiSimInBatch = FALSE;
  gHideEffectText = 0;
  if (!prune)
    UpdateDuelGfxExceptField();
  AiSimBatchGraveyardRestore();
}

void AiResimulateAllActions(void)
{
  gHideEffectText = 1;
  AiSimulateAllCandidateActions();
  gHideEffectText = 0;
}

LYN_REPLACE_CHECK(sub_800EF0C);
u16 sub_800EF0C__Replacement(void) {
  u16 action;

  if (gForceActiveTurnEnd) {
    gForceActiveTurnEnd = FALSE;
    return 0;
  }

  if (gAiResimulateAfterCallOfTheHaunted) {
    CallOfTheHauntedUnlockAiAttackerAfterTrap();
    AiResimulateAllActions();
    gAiResimulateAfterCallOfTheHaunted = FALSE;
  }

  action = AiForceTerrainFieldSpellAction();
  if (action == 0)
    action = AiForceSetNormalSpellActivation();
  if (action == 0)
    action = AiDecision_PickAction();
  if (action == 0)
    action = AiForceMustAttackAction();
  if (action == 0)
    DebugRuleset_TryEnforceMustPlayMonsterRule();

  return action;
}
