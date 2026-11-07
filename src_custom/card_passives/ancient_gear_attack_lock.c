#include "global.h"
#include "ancient_gear_attack_lock.h"
#include "constants/card_ids.h"
#include "effect.h"

u8 AncientGear_AttackerBlocksOppSpellTrap(const struct DuelCard *attacker)
{
  if (attacker == NULL)
    return FALSE;

  /* B1: Ancient Gear Soldier carries the RULE flag (effect_attack_lock.c) and no longer needs the card switch below. */
  if (Effect_ZoneHasRule(attacker, EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP))
    return TRUE;

  switch (attacker->id) {
  case ANCIENT_GEAR_BEAST:
  case ANCIENT_GEAR_KNIGHT:
  case ANCIENT_GEAR_ENGINEER:
  case ANCIENT_GEAR_GADJILTRON_DRAGON:
  case ANCIENT_GEAR_GOLEM_ULTIMATE_POUND:
    return TRUE;
  default:
    return FALSE;
  }
}
