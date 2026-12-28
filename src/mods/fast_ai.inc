/* Fast AI (old mods' fast_ai). Included by src/duel/ai.c, which owns the action table.
 *
 * The retail think tries all 0x3B2 actions and simulates every legal one. This
 * keeps the retail scoring and cuts the number of simulations:
 *  - summons and sets only try one destination zone, the one retail picks on a tie;
 *  - direct and face-down attacks are scored without running them (retail's
 *    after-action step does not look at the board for these);
 *  - face-up attacks are always simulated;
 *  - at most FAST_AI_SIM_BUDGET other actions are simulated, tributes, rituals
 *    and spells first, and none once a winning attack is found. */

#define FAST_AI_SIM_BUDGET 16
#define FAST_AI_QUEUE_SIZE 64
#define FAST_AI_LETHAL 0x7FFFFFF0

static u8 FastAiFirstEmptyCol(u8 row)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++)
    if (gTurnZones[row][col]->id == CARD_NONE)
      break;
  return col;
}

/* Same action as another one, just into a different empty zone. */
static u8 FastAiIsSpareDestination(void)
{
  switch (sAI_Command.action) {
  case AI_ACTION_0_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_0_TRIBUTE_SUMMON:
  case AI_ACTION_PLACE_NON_DESTINY_BOARD_TRAP:
  case AI_ACTION_PLACE_DESTINY_BOARD_TRAP:
  case AI_ACTION_PLACE_EQUIP_SPELL:
  case AI_ACTION_PLACE_NORMAL_SPELL:
  case AI_ACTION_PLACE_RITUAL_SPELL:
    return (sAI_Command.zone2Position & 0xF)
        != FastAiFirstEmptyCol(sAI_Command.zone2Position >> 4);
  }
  return 0;
}

static u8 FastAiIsHighImpact(u16 action)
{
  switch (action) {
  case AI_ACTION_1_TRIBUTE_SUMMON:
  case AI_ACTION_2_TRIBUTE_SUMMON:
  case AI_ACTION_3_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_1_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_2_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_3_TRIBUTE_SUMMON:
  case AI_ACTION_ACTIVATE_RITUAL_SPELL:
  case AI_ACTION_ACTIVATE_NORMAL_SPELL_NO_TRAP:
  case AI_ACTION_ACTIVATE_NORMAL_SPELL_WITH_TRAP:
    return 1;
  }
  return 0;
}

/* Returns 1 if the current action was scored without simulating it. */
static u8 FastAiScoreUnsimulated(void)
{
  u8 direct = 0;

  switch (sAI_Command.action) {
  case AI_ACTION_DIRECT_ATTACK_NO_TRAP:
  case AI_ACTION_PERM_CARD_DIRECT_ATTACK_NO_TRAP:
  case AI_ACTION_DIRECT_ATTACK_WITH_TRAP:
  case AI_ACTION_PERM_CARD_DIRECT_ATTACK_WITH_TRAP:
    direct = 1;
    break;
  case AI_ACTION_ATTACK_FACE_DOWN_NO_TRAP:
  case AI_ACTION_36: /* perm card, face down */
  case AI_ACTION_ATTACK_FACE_DOWN_WITH_TRAP:
  case AI_ACTION_37:
    break;
  default:
    return 0;
  }
  SetInitialAiPriorityForCurrentAction();
  if (direct && gAiData->currentPriority != AI_PRIORITY_DISABLE) {
    /* gCardInfo still holds the attacker. */
    if (gCardInfo.atk >= gDuelLifePoints[INACTIVE_DUELIST]
        && (sAI_Command.action == AI_ACTION_DIRECT_ATTACK_NO_TRAP
            || sAI_Command.action == AI_ACTION_PERM_CARD_DIRECT_ATTACK_NO_TRAP))
      gAiData->currentPriority = 0x7FFFFFFF;
  }
  gAiData->priorityActions[gAiData->priorityActionCount].priority = gAiData->currentPriority;
  gAiData->priorityActionCount++;
  return 1;
}

static void FastAiSimulate(u16 index)
{
  InitAICommandData(index);
  SaveDuelDataForAiTestExecution();
  SetInitialAiPriorityForCurrentAction();
  TestExecuteAiAction();
  TryActivatingPermanentEffects();
  UpdateAiPriorityAfterCurrentAction();
  RestoreDuelDataAfterAiTestExecution();
}

static u8 FastAiFoundLethal(void)
{
  u16 i;

  for (i = 0; i < gAiData->priorityActionCount; i++) {
    u32 priority = gAiData->priorityActions[i].priority;

    if (priority >= FAST_AI_LETHAL && priority != AI_PRIORITY_DISABLE)
      return 1;
  }
  return 0;
}

static void FastAiSimulateCandidates(void)
{
  u16 queue[FAST_AI_QUEUE_SIZE];
  u8 queued = 0;
  u8 sims = 0;
  u8 pass;
  u16 i;

  for (i = 0; i < 0x3B2; i++) {
    InitAICommandData(i);
    if (FastAiIsSpareDestination() || CheckInitialAiActionForCurrentAction() != 1)
      continue;
    if (FastAiScoreUnsimulated())
      continue;
    switch (sAI_Command.action) {
    case AI_ACTION_ATTACK_FACE_UP_NO_TRAP:
    case AI_ACTION_PERM_CARD_ATTACK_FACE_UP_NO_TRAP:
    case AI_ACTION_ATTACK_FACE_UP_WITH_TRAP:
    case AI_ACTION_PERM_CARD_ATTACK_FACE_UP_WITH_TRAP:
      FastAiSimulate(i);
      break;
    default:
      if (queued < FAST_AI_QUEUE_SIZE)
        queue[queued++] = i;
      break;
    }
  }

  for (pass = 0; pass < 2; pass++) {
    u8 next;

    for (next = 0; next < queued && sims < FAST_AI_SIM_BUDGET; next++) {
      InitAICommandData(queue[next]);
      if (FastAiIsHighImpact(sAI_Command.action) == pass)
        continue;
      if (FastAiFoundLethal())
        return;
      FastAiSimulate(queue[next]);
      sims++;
    }
  }
}
