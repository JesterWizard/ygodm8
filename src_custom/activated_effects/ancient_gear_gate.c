#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* INF18 (Ancient Gear, HAND_IGNITION): the activation gate. The legacy hand Special Summon (code_8043EF4_hooks.c, the hand branch of
 * the player) was player-only, and the AI never used it (the legacy monster-effect gate returned FALSE). The row keeps that: only
 * the player's turn counts, so the AI's hand ignition (HandIgnition_AiTryOne) never offers it. The "control an Ancient Gear" test
 * is the row's SK_REQUIRE (own_monster, name contains "Ancient Gear", face-up or face-down, as the legacy ControlsAncientGearMonster);
 * the Archlord Kristya lock and the empty monster zone are checked by the SK_SPECIAL_SUMMON step. */
u8 CanActivateANCIENT_GEAR(void)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER])
    return FALSE;
  return TRUE;
}
