/* The old mods' Duelist Kingdom rules: 2000 LP, no tributes, one attack a turn,
 * no direct attacks, and a duelist left without a monster at the end of their
 * own turn loses. */
#include "global.h"
#include "mods.h"
#include "debug_tools.h"

#if MOD_DEBUG_MENU

extern u8 gRulesetAttacked;

void DeclareLoser(unsigned char duelist);
unsigned char IsDuelOver(void);

bool32 IsDuelistKingdom(void) {
  /* Timed duels and tutorials are laid out for the game's own rules. */
  return gRuleset == RULESET_DUELIST_KINGDOM && gDuelType != DUEL_TYPE_LINK && !IsPuzzleDuel();
}

bool32 RulesetAllowsAttack(void) {
  return !IsDuelistKingdom() || !gRulesetAttacked;
}

bool32 RulesetAllowsDirectAttack(void) {
  return !IsDuelistKingdom();
}

void RulesetAttackMade(void) {
  gRulesetAttacked = TRUE;
}

void RulesetTurnStart(void) {
  gRulesetAttacked = FALSE;
}

void RulesetTurnEnd(void) {
  u32 row = WhoseTurn() == DUEL_PLAYER ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
  u32 i;

  if (!IsDuelistKingdom() || IsDuelOver() == TRUE)
    return;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gFixedZones[row][i]->id != CARD_NONE)
      return;
  DeclareLoser(WhoseTurn());
}

#endif
