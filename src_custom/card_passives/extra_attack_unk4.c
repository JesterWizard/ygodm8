#include "global.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "extra_attack_unk4.h"
#include "helios_trice_megistus.h"
#include "morphtronic_boomboxen.h"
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

void TryUnlockUnk4MarkedExtraAttack(struct DuelCard *attacker)
{
  if (attacker == NULL)
    return;
  if (Effect_ZoneHasRule(attacker, EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY)) {
    if (!OpponentControlsMonsterOf(attacker))
      return;
  } else if (attacker->unk4 < 2 && !Effect_ZoneHasRule(attacker, EFFECT_RULE_EXTRA_ATTACK)) {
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

  if (zone->id == GLADIATOR_BEAST_DIMACARI || zone->id == ARMITYLE_THE_CHAOS_PHANTASM
      || zone->id == CHAOS_ANCIENT_GEAR_GIANT
      || zone->id == ANCIENT_GEAR_GOLEM_ULTIMATE_POUND)
    zone->unk4 = 2;

  /* Augusta second attack is stamped from Fusion materials in OnFusionSummoned. */
  HeliosTriceMegistus_MaybeMarkExtraAttackOnPlacement(zone);
  MorphtronicBoomboxen_MaybeMarkExtraAttackOnPlacement(zone);
}
