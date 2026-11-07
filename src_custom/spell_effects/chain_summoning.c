#include "global.h"
#include "common-chax.h"
#include "chain_summoning.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel_helpers.h"
#include "spell_effects.h"

void EnableDoubleSummonForTurn(void);
void UnlockCardsInRow(unsigned char turnRow);

extern u8 gChainSummoningExtraPending;

u8 ChainSummoning_CanActivateForChain(u8 linkCount, u8 sameNameOnChain)
{
  if (linkCount < CHAIN_SUMMONING_MIN_LINK)
    return FALSE;

  if (sameNameOnChain)
    return FALSE;

  return TRUE;
}

void ChainSummoning_GrantExtraNormalSummons(void)
{
  /* Parent: ChainSummoning_TryUnlockAfterNormalSummon in code_8043EF4_hooks. */
  gChainSummoningExtraPending = CHAIN_SUMMONING_EXTRA_NORMAL_SUMMONS;

  if (gTurnDuelistBattleState[ACTIVE_DUELIST]->summoningBlocked)
    UnlockCardsInRow(ACTIVE_DUELIST_HAND);
}

u8 ChainSummoning_ExtraSummonsRemaining(void)
{
  return gChainSummoningExtraPending;
}

u8 ChainSummoning_TryUnlockAfterNormalSummon(void)
{
  if (gChainSummoningExtraPending == 0)
    return FALSE;

  gChainSummoningExtraPending--;

  if (gChainSummoningExtraPending > 0
      && gTurnDuelistBattleState[ACTIVE_DUELIST]->summoningBlocked)
    UnlockCardsInRow(ACTIVE_DUELIST_HAND);

  return TRUE;
}

void ChainSummoning_ResetTurnState(void)
{
  gChainSummoningExtraPending = 0;
}

u8 CanActivateCHAIN_SUMMONING(void)
{
  return ChainSummoning_CanActivateForChain(CHAIN_SUMMONING_MIN_LINK, FALSE);
}

static void CHAIN_SUMMONING_ResolveBody(void)
{
  struct DuelCard *spellZone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ShowEffectText(CHAIN_SUMMONING);

  if (IsDuelOver() == TRUE)
    return;

  ChainSummoning_GrantExtraNormalSummons();

  Duel_DestroyZone(spellZone, ACTIVE_DUELIST, TRUE);
}

APPEND_TEXT void EffectCHAIN_SUMMONING(void)
{
  if (!CanActivateCHAIN_SUMMONING()) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  if (Duel_TryResolveSpellThroughTraps(CHAIN_SUMMONING, CHAIN_SUMMONING_ResolveBody)
      == DUEL_ACTION_BLOCKED)
    return;
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void CHAIN_SUMMONING_SelfCheck(void)
{
  if (ChainSummoning_CanActivateForChain(2, FALSE))
    while (1)
      ;
  if (!ChainSummoning_CanActivateForChain(3, FALSE))
    while (1)
      ;
  if (ChainSummoning_CanActivateForChain(3, TRUE))
    while (1)
      ;
  if (CHAIN_SUMMONING_EXTRA_NORMAL_SUMMONS != 2)
    while (1)
      ;
}
#endif

/* Per-duel reset of the EWRAM state moved from APPEND_DATA (asm/ram_map_ewram.s). Called from
 * InitBoard__Replacement (code_803F02C_hooks.c). Values are the old declared initialisers. */
void ChainSummoning_ResetDuelState(void)
{
  gChainSummoningExtraPending = 0;
}
