#include "global.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_cell_gb.h"
#include "extra_attack_unk4.h"
#include "the_dark_door.h"

/* EXTRA_ATTACK_MONSTERS_ONLY: the second attack is unlocked only while the opponent controls a monster (so the second
 * attack has a monster to target, and never a direct attack). Checked here, after the first attack. */
static u8 OpponentControlsMonsterOf(const struct DuelCard *attacker)
{
  u8 fixedRow;
  u8 col;

  if (!Duel_FindFixedMonsterZone((struct DuelCard *)attacker, &fixedRow, &col))
    return FALSE;
  return Duel_CountMonstersOnFixedRow(fixedRow == PLAYER_MONSTER_ROW ? OPPONENT_MONSTER_ROW : PLAYER_MONSTER_ROW) != 0;
}

/* BUG1: the second attack is granted only by an EXTRA_ATTACK RULE or by an effect's per-cell grant (EFFECT_CELL_EXTRA_ATTACK,
 * effect_cell_gb.c). DuelCard.unk4 = 2 is not a grant: InitMonsterZone and the other Special Summon paths set it for every
 * Special Summon (and for control switches, Brain Control, and counters), so reading it here gave every Special Summoned monster a
 * second attack. */
void TryUnlockUnk4MarkedExtraAttack(struct DuelCard *attacker)
{
  if (attacker == NULL)
    return;
  if (Effect_ZoneHasRule(attacker, EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY)) {
    if (!OpponentControlsMonsterOf(attacker))
      return;
  } else if (!EffectCellGb_ExtraAttackGranted(attacker) && !Effect_ZoneHasRule(attacker, EFFECT_RULE_EXTRA_ATTACK)) {
    return;
  }
  if (IsTheDarkDoorActiveOnField())
    return;

  if (attacker->effectUsedThisTurn == FALSE) {
    attacker->effectUsedThisTurn = TRUE;
    attacker->isLocked = FALSE;
  }
}

void TryMarkBuiltInExtraAttackOnPlacement(struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return;

  /* GB2: Dimacari's double attack is the EXTRA_ATTACK RULE (while self_summoned_by_gb), not a placement grant. */
  if (zone->id == ANCIENT_GEAR_GOLEM_ULTIMATE_POUND)
    EffectCellGb_GrantExtraAttack(zone);

  /* Augusta second attack is stamped from Fusion materials in OnFusionSummoned. */
}
