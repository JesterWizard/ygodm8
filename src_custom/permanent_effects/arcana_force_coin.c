#include "global.h"
#include "common-chax.h"
#include "arcana_force_coin.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel_helpers.h"
#include "duel_prompt.h"
#include "light_barrier.h"
#include "ai_sim.h"

void sub_8041C94(u8 *text, u16 cardId, u16 cardId2, u16 a, u16 b);
void ResetCardEffectTextData(void);
void SetCardInfo(u16 cardId);

static const u8 sCoinHeadsText[] APPEND_RODATA = "#2#0Coin result: Heads!#1";
static const u8 sCoinTailsText[] APPEND_RODATA = "#2#0Coin result: Tails!#1";

void ArcanaForce_AnnounceCoinResult(u16 cardId, u8 heads)
{
  if (gHideEffectText || cardId == CARD_NONE)
    return;

  ResetCardEffectTextData();
  gCardEffectTextData.cardId = cardId;
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94((u8 *)(heads ? sCoinHeadsText : sCoinTailsText), cardId, 0, 0, 0);
  SetCardInfo(cardId);
  PlayMusic(SFX_SPELL_ACTIVATION_END);
}

static const char sArcanaForceArchetypeName[] APPEND_RODATA = "Arcana Force";
static const u8 sLightBarrierSummonCoinPrompt[] APPEND_RODATA = "Light Barrier: choose the result.#0  Heads#0  Tails";

u8 ArcanaForce_IsArcanaForceCard(u16 cardId)
{
  if (cardId == CARD_NONE)
    return FALSE;
  return Duel_CardNameContains(cardId, sArcanaForceArchetypeName);
}

/* The side the AI (and a hidden prompt) takes for a summon coin under Light Barrier: Tails only where Tails is the better
 * result for the controller. Fool: Heads negates your own effects that target it. Hangman: Heads destroys your own monster
 * and burns you for its ATK. Every other card's Heads is the favourable side. */
static u8 SummonCoinAiFavoursTails(u16 cardId)
{
  return cardId == ARCANA_FORCE_0_THE_FOOL || cardId == ARCANA_FORCE_XII_THE_HANGMAN;
}

u8 ArcanaForce_SummonCoinHeads(u8 controllerFixed, u16 cardId)
{
  u8 hideEffectText;
  u8 answer;

  if (!LightBarrier_AllowsArcanaForceCoinChoice(controllerFixed))
    return RandRangeU8(0, 1) == 1;

  /* The player's own choice on the player's turn, outside an AI batch simulation. gHideEffectText is not used as the
   * test: the permanent scan sets it while the legacy summon coins run (turn_off_visual_scanner, permanent_effect_hooks.c),
   * and the choice must still be shown then. The prompt is shown with the flag cleared and the flag is restored. */
  if (controllerFixed == DUEL_PLAYER && !gAiSimInBatch && WhoseTurn() == DUEL_PLAYER) {
    hideEffectText = gHideEffectText;
    gHideEffectText = FALSE;
    answer = Duel_PromptTwoOption(sLightBarrierSummonCoinPrompt, cardId, FALSE);
    gHideEffectText = hideEffectText;
    return answer == 0;
  }

  return !SummonCoinAiFavoursTails(cardId);
}

u8 ArcanaForce_SkeletonSummonCoinHeads(u8 controllerFixed, u16 cardId)
{
  u8 heads = ArcanaForce_SummonCoinHeads(controllerFixed, cardId);

  ArcanaForce_AnnounceCoinResult(cardId, heads);
  return heads;
}

void ArcanaForce_SetCoin(struct DuelCard *zone, u8 heads)
{
  if (zone == NULL)
    return;

  zone->unk4 = heads ? ARCANA_FORCE_COIN_HEADS : ARCANA_FORCE_COIN_TAILS;
  ArcanaForce_AnnounceCoinResult(zone->id, heads);
}

unsigned char ShouldActivateARCANA_FORCE_0_THE_FOOL(void);
void ActivateARCANA_FORCE_0_THE_FOOL(void);
unsigned char ShouldActivateARCANA_FORCE_I_THE_MAGICIAN(void);
void ActivateARCANA_FORCE_I_THE_MAGICIAN(void);
unsigned char ShouldActivateARCANA_FORCE_III_THE_EMPRESS(void);
void ActivateARCANA_FORCE_III_THE_EMPRESS(void);
unsigned char ShouldActivateARCANA_FORCE_VI_THE_LOVERS(void);
void ActivateARCANA_FORCE_VI_THE_LOVERS(void);
unsigned char ShouldActivateARCANA_FORCE_VII_THE_CHARIOT(void);
void ActivateARCANA_FORCE_VII_THE_CHARIOT(void);
unsigned char ShouldActivateARCANA_FORCE_VIII_THE_STRENGTH(void);
void ActivateARCANA_FORCE_VIII_THE_STRENGTH(void);
unsigned char ShouldActivateARCANA_FORCE_XIV_TEMPERANCE(void);
void ActivateARCANA_FORCE_XIV_TEMPERANCE(void);
unsigned char ShouldActivateARCANA_FORCE_XVIII_THE_MOON(void);
void ActivateARCANA_FORCE_XVIII_THE_MOON(void);
unsigned char ShouldActivateARCANA_FORCE_XXI_THE_WORLD(void);
void ActivateARCANA_FORCE_XXI_THE_WORLD(void);

void ArcanaForce_RunSummonCoinIfPending(struct DuelCard *zone, u16 cardId,
                                        void (*activate)(void))
{
  u8 turnRow;
  u8 col;

  if (zone == NULL || activate == NULL || zone->id != cardId)
    return;
  if (!ArcanaForce_CoinPending(zone))
    return;
  if (!Duel_FindTurnMonsterZone(zone, &turnRow, &col))
    return;

  gActiveEffect.cardId = cardId;
  gActiveEffect.turnRow = turnRow;
  gActiveEffect.col = col;
  activate();
}

void TryArcanaForceOnSummonCoinHooks(struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return;

  switch (zone->id) {
  case ARCANA_FORCE_0_THE_FOOL:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_0_THE_FOOL,
                                       ActivateARCANA_FORCE_0_THE_FOOL);
    break;
  case ARCANA_FORCE_I_THE_MAGICIAN:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_I_THE_MAGICIAN,
                                       ActivateARCANA_FORCE_I_THE_MAGICIAN);
    break;
  case ARCANA_FORCE_III_THE_EMPRESS:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_III_THE_EMPRESS,
                                       ActivateARCANA_FORCE_III_THE_EMPRESS);
    break;
  case ARCANA_FORCE_VI_THE_LOVERS:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_VI_THE_LOVERS,
                                       ActivateARCANA_FORCE_VI_THE_LOVERS);
    break;
  case ARCANA_FORCE_VII_THE_CHARIOT:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_VII_THE_CHARIOT,
                                       ActivateARCANA_FORCE_VII_THE_CHARIOT);
    break;
  case ARCANA_FORCE_VIII_THE_STRENGTH:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_VIII_THE_STRENGTH,
                                       ActivateARCANA_FORCE_VIII_THE_STRENGTH);
    break;
  case ARCANA_FORCE_XIV_TEMPERANCE:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_XIV_TEMPERANCE,
                                       ActivateARCANA_FORCE_XIV_TEMPERANCE);
    break;
  case ARCANA_FORCE_XVIII_THE_MOON:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_XVIII_THE_MOON,
                                       ActivateARCANA_FORCE_XVIII_THE_MOON);
    break;
  case ARCANA_FORCE_XXI_THE_WORLD:
    ArcanaForce_RunSummonCoinIfPending(zone, ARCANA_FORCE_XXI_THE_WORLD,
                                       ActivateARCANA_FORCE_XXI_THE_WORLD);
    break;
  default:
    break;
  }
}
