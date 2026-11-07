#include "global.h"
#include "effect_normal_summon.h"
#include "common-chax.h"
#include "ai_actions.h"
#include "ai_decision.h"
#include "call_of_the_haunted.h"
#include "configs/runtime.h"
#include "mask_of_restrict.h"
#include "summon_tribute.h"
#include "great_maju_garzett.h"
#include "the_tyrant_neptune.h"
#include "tribute_summon_marks.h"
#include "elemental_hero_necroshade.h"
#include "ancient_gear_castle.h"
#include "ancient_gear_factory.h"
#include "big_evolution_pill.h"
#include "summon_animations.h"
#include "constants/card_ids.h"
#include "effect_events.h"
#include "tribute.h"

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
extern void (*g8DFF600[])(void);
void sub_803FD14(void);
void UpdateDuelGfxExceptField(void);
void sub_800E0D4(void);
void WaitForVBlank(void);
u16 RandRangeU16(u16 min, u16 max);

u16 RandRangeU16(u16 min, u16 max);
u8 DoubleCostonCoversDarkTributeSummon(u16 summonCardId, u16 tributeCardId);

static void RecordPendingAiTributeSummonCard(void)
{
  u8 handRow;
  u8 handCol;
  u16 handCardId;

  if (!IsAiTributeSummonAction(sAI_Command.action))
    return;

  handRow = sAI_Command.zone1Position >> 4;
  handCol = sAI_Command.zone1Position & 0xF;
  handCardId = gTurnZones[handRow][handCol]->id;
  SetPendingTributeSummonCardId(handCardId);
}

static u8 AiUsesDoubleCostonForOneTributeDarkSummon(void)
{
  u8 handRow;
  u8 handCol;
  u8 tributeRow;
  u8 tributeCol;
  u16 handCardId;
  u16 tributeCardId;

  if (sAI_Command.action != AI_ACTION_1_TRIBUTE_SUMMON
      && sAI_Command.action != AI_ACTION_PERM_CARD_1_TRIBUTE_SUMMON)
    return FALSE;

  handRow = sAI_Command.zone1Position >> 4;
  handCol = sAI_Command.zone1Position & 0xF;
  tributeRow = sAI_Command.zone2Position >> 4;
  tributeCol = sAI_Command.zone2Position & 0xF;
  handCardId = gTurnZones[handRow][handCol]->id;
  tributeCardId = gTurnZones[tributeRow][tributeCol]->id;

  return DoubleCostonCoversDarkTributeSummon(handCardId, tributeCardId);
}

static u8 TryBlockAiTributeSummonAction(void)
{
  if (!IsAiTributeSummonAction(sAI_Command.action))
    return FALSE;

  if (!TryBlockTributeWithMaskOfRestrict())
    return FALSE;

  AiMemory_NotifyBlockedTribute();
  PlayMusic(SFX_TRAP_TRIGGERED);
  UpdateDuelGfxExceptField();
  return TRUE;
}

static void RecordAiSummonTributeCount(void)
{
  if (AiUsesDoubleCostonForOneTributeDarkSummon()) {
    SetPendingSummonTributeCount(2);
    return;
  }

  switch (sAI_Command.action) {
  case AI_ACTION_0_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_0_TRIBUTE_SUMMON:
    SetPendingSummonTributeCount(0);
    return;
  case AI_ACTION_1_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_1_TRIBUTE_SUMMON:
    SetPendingSummonTributeCount(1);
    return;
  case AI_ACTION_2_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_2_TRIBUTE_SUMMON:
    SetPendingSummonTributeCount(2);
    return;
  case AI_ACTION_3_TRIBUTE_SUMMON:
  case AI_ACTION_PERM_CARD_3_TRIBUTE_SUMMON:
    SetPendingSummonTributeCount(3);
    return;
  default:
    return;
  }
}

/* The AI's tribute cards (sub_800E1C4 and the N-tribute handlers in src/duel/ai.c): zone2 is the first tribute, zone3 the
 * second, zone4 the third. Double Coston's one-card payment records 2 units. Read before the vanilla action clears them. */
static void RecordAiTributeSummonTributes(void)
{
  u8 pos;
  u8 count;
  u8 i;
  u16 cardId;

  if (!IsAiTributeSummonAction(sAI_Command.action))
    return;

  TributeSummonRecord_Reset();
  count = GetPendingSummonTributeCount();
  if (AiUsesDoubleCostonForOneTributeDarkSummon()) {
    pos = sAI_Command.zone2Position;
    cardId = gTurnZones[pos >> 4][pos & 0xF]->id;
    TributeSummonRecord_Add(cardId, count);
    return;
  }
  for (i = 0; i < count && i < TRIBUTE_SUMMON_RECORD_MAX; i++) {
    pos = (i == 0) ? sAI_Command.zone2Position : (i == 1) ? sAI_Command.zone3Position : sAI_Command.zone4Position;
    cardId = gTurnZones[pos >> 4][pos & 0xF]->id;
    TributeSummonRecord_Add(cardId, 1);
  }
}

static void AiTempoMaybeDelayBeforeAction(void)
{
  u8 i;
  u8 frames;

  if (gRuntimeConfig.enable_smarter_ai != TRUE)
    return;

  if (!AiAction_IsHighImpact(sAI_Command.action))
    return;

  frames = 8 + (RandRangeU16(0, 7));
  for (i = 0; i < frames; i++)
    WaitForVBlank();
}

/* The AI summon actions (sub_800E11C and friends in src/duel/ai.c) copy the hand card into the
 * monster zone directly and never emit EFFECT_EVENT_ON_SUMMON. Emit it once for the placed card.
 * The AI's target zone (zone2) is checked first so a second copy of the same card is not picked. */
static void EmitAiSummonOnSummon(u16 cardId)
{
  u8 row = sAI_Command.zone2Position >> 4;
  u8 col = sAI_Command.zone2Position & 0xF;
  struct DuelCard *zone = NULL;
  u8 i;

  if (cardId == CARD_NONE)
    return;

  if (row == ACTIVE_DUELIST_MONSTER_ROW && col < MAX_ZONES_IN_ROW
      && gTurnZones[row][col] != NULL && gTurnZones[row][col]->id == cardId)
    zone = gTurnZones[row][col];

  for (i = 0; zone == NULL && i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][i] != NULL
        && gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][i]->id == cardId)
      zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][i];
  }

  /* Every AI summon here is a Normal or Tribute Summon. RecordAiSummonTributeCount set the count for this action. */
  if (zone != NULL) {
    /* DT8a: a face-up summon from the hand is a Normal or Tribute Summon (the record is the active duelist's); a Set is not. */
    if (zone->isFaceUp)
      EffectNormalSummon_Mark();
    EffectEvent_EmitSummon(cardId, zone,
                           GetPendingSummonTributeCount() > 0 ? (EFFECT_SUMMON_NORMAL | EFFECT_SUMMON_TRIBUTE)
                                                               : EFFECT_SUMMON_NORMAL);
  }
}

LYN_REPLACE_CHECK(sub_800E0D4);
void sub_800E0D4__Replacement(void)
{
  if (TryBlockAiTributeSummonAction())
    return;

  AiTempoMaybeDelayBeforeAction();
  RecordPendingAiTributeSummonCard();
  RecordAiSummonTributeCount();
  RecordAiTributeSummonTributes();
  TryCaptureGreatMajuGarzettAiTribute();
  TryCaptureTheTyrantNeptuneAiTribute();
  sub_803FD14();
  {
    bool32 _summonAnim = FALSE;
    u16 aiSummonCardId = CARD_NONE;
    if (IsAiSummonAction(sAI_Command.action)) {
      u8 handRow = sAI_Command.zone1Position >> 4;
      u8 handCol = sAI_Command.zone1Position & 0xF;
      /* Recorded before the vanilla call moves the hand card out of its zone. */
      aiSummonCardId = gTurnZones[handRow][handCol]->id;
      _summonAnim = TryPlaySummonAnimation(aiSummonCardId);
    }
    g8DFF600[sAI_Command.action]();
    if (_summonAnim == TRUE)
      FinishSummonAnimation();
    /* Ritual summons go through the spell path (ActivateSpellEffect), not these copies. */
    if (sAI_Command.action != AI_ACTION_ACTIVATE_RITUAL_SPELL)
      EmitAiSummonOnSummon(aiSummonCardId);
  }
  if (IsAiTributeSummonAction(sAI_Command.action)) {
    TributeMark_MarkTributeSummonedMonster(GetPendingTributeSummonCardId());
    ElementalHeroNecroshade_TryConsumeOnNormalSummon(GetPendingTributeSummonCardId());
    AncientGearCastle_TryConsumeOnNormalSummon(GetPendingTributeSummonCardId());
    AncientGearFactory_TryConsumeOnNormalSummon(GetPendingTributeSummonCardId());
    BigEvolutionPill_TryConsumeOnNormalSummon(GetPendingTributeSummonCardId());
  }
  if (gAiResimulateAfterCallOfTheHaunted) {
    CallOfTheHauntedUnlockAiAttackerAfterTrap();
  } else {
    AiMemory_RecordExecutedAction();
  }
}
