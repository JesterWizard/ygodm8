#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "crimson_blader.h"
#include "duel_helpers.h"

#define FLAG_GRAVEYARD_PLAYER 1
#define FLAG_GRAVEYARD_OPPONENT 2

struct CrimsonBladerActionData {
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

extern struct CrimsonBladerActionData sActionData;

/* Locked fixed duelist cannot NS/SS Lv5+ on their next turn. 0xFF = none. */
extern u8 gCrimsonLockFixed;
extern u8 gCrimsonLockArmed;

void ApplyCrimsonBladerBattleEffect(void)
{
  if (sActionData.playerCardId == CRIMSON_BLADER
      && (sActionData.flags & FLAG_GRAVEYARD_OPPONENT)) {
    gCrimsonLockFixed = DUEL_OPPONENT;
    gCrimsonLockArmed = FALSE;
    Duel_ShowEffectTextTyped(CRIMSON_BLADER, 2);
    return;
  }
  if (sActionData.opponentCardId == CRIMSON_BLADER
      && (sActionData.flags & FLAG_GRAVEYARD_PLAYER)) {
    gCrimsonLockFixed = DUEL_PLAYER;
    gCrimsonLockArmed = FALSE;
    Duel_ShowEffectTextTyped(CRIMSON_BLADER, 2);
  }
}

u8 CrimsonBlader_BlocksLevel5PlusSummon(u8 turnDuelist, u16 cardId)
{
  u8 fixed;

  if (gCrimsonLockFixed > DUEL_OPPONENT || cardId == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  if (gCardData_NEW[cardId].level < 5)
    return FALSE;

  fixed = gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER]
      ? DUEL_PLAYER
      : DUEL_OPPONENT;
  if (fixed != gCrimsonLockFixed)
    return FALSE;
  /* Active during the locked player's turn once it begins. */
  if (!gCrimsonLockArmed)
    return FALSE;
  return TRUE;
}

void CrimsonBlader_ClearOnTurnBoundary(void)
{
  u8 ending = WhoseTurn() == DUEL_PLAYER ? DUEL_PLAYER : DUEL_OPPONENT;

  if (gCrimsonLockFixed > DUEL_OPPONENT)
    return;

  if (!gCrimsonLockArmed) {
    /* Arm when the locked player's turn is about to start (boundary into it). */
    if (ending != gCrimsonLockFixed)
      gCrimsonLockArmed = TRUE;
    return;
  }

  /* Clear after the locked player's turn ends. */
  if (ending == gCrimsonLockFixed) {
    gCrimsonLockFixed = 0xFF;
    gCrimsonLockArmed = FALSE;
  }
}

unsigned char CanActivateCRIMSON_BLADER(void)
{
  if (gMonEffect.id != CRIMSON_BLADER)
    return FALSE;

  /* Battle-destroy summon lock via ApplyCrimsonBladerBattleEffect. */
  return FALSE;
}

void ActivateCRIMSON_BLADEREffect(void)
{
  Duel_ShowEffectTextTyped(CRIMSON_BLADER, 2);
}

/* Per-duel reset of the batch B EWRAM state (asm/ram_map_ewram.s). Called from InitBoard__Replacement. */
void CrimsonBlader_ResetDuelState(void)
{
  gCrimsonLockFixed = 0xFF;
  gCrimsonLockArmed = FALSE;
}
