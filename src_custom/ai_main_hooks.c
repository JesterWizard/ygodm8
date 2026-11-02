#include "global.h"
#include "common-chax.h"
#include "ai_sim.h"
#include "configs/runtime.h"
#include "duel.h"
#include "elemental_hero_core.h"
#include "elemental_hero_ice_edge.h"
#include "expanded_graveyard.h"
#include "gy_ignition.h"
#include "hand_ignition.h"
#include "graveyard_effects.h"
#include "permanent_effect.h"
#include "yubel.h"
#include "hamon_lord_of_striking_thunder.h"
#include "red_dragon_archfiend.h"

void TryActivatingTurnEffects(void);
void TryAttackVoicing(void);
void sub_801B66C(void);
void sub_8040EF0(void);
void UpdateDuelGfxExceptField(void);
void PlayActionSoundEffect(void);
void CheckWinConditionFINAL(void);
void CheckWinConditionExodia(void);

extern u8 gHideEffectText;

u16 sub_800EF0C__Replacement(void);
void sub_800E0D4__Replacement(void);

void AI_Main(void);

/* After a Graveyard ignition (gy_ignition.c): the board refresh the action path makes after each action. */
static void AiRefreshAfterGyIgnition(void)
{
  if (GraveyardExpand_IsEnabled()) {
    GraveyardExpand_SyncAllLegacyTops();
    if (!gRuntimeConfig.fast_ai)
      GraveyardExpand_RefreshDisplay();
  }
  UpdateDuelGfxExceptField();
  CheckWinConditionFINAL();
  CheckWinConditionExodia();
  TryActivatingPermanentEffects();
}

LYN_REPLACE_CHECK(AI_Main);
void AI_Main__Replacement(void)
{
  TryActivatingTurnEffects();
  if (IsDuelOver() == TRUE)
    return;
  TryActivatingPermanentEffects();
  if (IsDuelOver() == TRUE)
    return;

  while (IsDuelOver() != TRUE) {
    u16 temp;

    /* A Graveyard ignition (GY_IGNITION), at most one per decision step, before the candidate simulation, so the choice sees the
     * board after it. Each one removes a Graveyard card, so the loop still ends. The rest of the step is unchanged. */
    if (GyIgnition_AiTryOne()) {
      AiRefreshAfterGyIgnition();
      continue;
    }
    /* A hand ignition (HAND_IGNITION, hand_ignition.c): the same step, for a card of the active duelist's hand. */
    if (HandIgnition_AiTryOne()) {
      AiRefreshAfterGyIgnition();
      continue;
    }

    AiSimulateAllCandidateActions();
    GraveyardExpand_ClearOpponentAfterSimIfFirstTurn();

    temp = sub_800EF0C__Replacement();
    if (temp == 0)
      break;

    AiInitCommandData(temp);
    TryAttackVoicing();
    sub_800E0D4__Replacement();

    if (GraveyardExpand_IsEnabled()) {
      GraveyardExpand_SyncAllLegacyTops();
      /* ponytail: RefreshDisplay rebuilds GY tiles every action — skip on fast_ai. */
      if (!gRuntimeConfig.fast_ai)
        GraveyardExpand_RefreshDisplay();
    }

    if (gUnk2023EA0.unk18) {
      sub_801B66C();
      sub_8040EF0();
    } else {
      UpdateDuelGfxExceptField();
    }

    FinishGraveyardDrawBattleResolve();
    ResolveElementalHeroCoreBattledEffect();
    ResolveElementalHeroIceEdgeBattleEffect();
    ResolveYubelAttackedReflectEffect();
    PlayActionSoundEffect();
    CheckWinConditionFINAL();
    CheckWinConditionExodia();

    if (gRuntimeConfig.fast_ai) {
      /* Cheap permanent path: hide text => aiSim branch (no double GFX rebuild). */
      gHideEffectText = 1;
      TryActivatingPermanentEffects();
      gHideEffectText = 0;
    } else {
      TryActivatingPermanentEffects();
    }
  }

  ResolveYubelEndPhaseEffectsAtTurnEnd();
  TryApplyRedDragonArchfiendEndPhaseEffect();
}
