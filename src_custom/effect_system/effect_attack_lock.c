#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_attack_lock.h"

/* B1 (Ancient Gear Soldier): "If this card attacks, your opponent cannot activate any Spell/Trap Cards until the end of the Damage
 * Step." The RULE flag EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP (a self-only zone flag) marks the attacker. Its declaration begins the
 * lock (EffectAttackLock_Begin, before the attack window); the end of the Damage Step ends it (EffectEvent_AttackResolved, which every
 * attack flow reaches after damage). A turn boundary also ends it. Storage: gEffectAttackLock in EWRAM (asm/ram_map_ewram.s), AI-backed.
 *
 * Layout: [0] = 1 while the lock holds, [1] = fixed row of the attacker, [2] = fixed column of the attacker. */

#define ATTACK_LOCK_ACTIVE 0
#define ATTACK_LOCK_ROW 1
#define ATTACK_LOCK_COL 2

void EffectAttackLock_Begin(const struct DuelCard *attacker)
{
  u8 fixedRow;
  u8 fixedCol;

  gEffectAttackLock[ATTACK_LOCK_ACTIVE] = FALSE;
  if (attacker == NULL || attacker->id == CARD_NONE)
    return;
  if (!Effect_ZoneHasRule((struct DuelCard *)attacker, EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP))
    return;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)attacker, &fixedRow, &fixedCol))
    return;
  gEffectAttackLock[ATTACK_LOCK_ACTIVE] = TRUE;
  gEffectAttackLock[ATTACK_LOCK_ROW] = fixedRow;
  gEffectAttackLock[ATTACK_LOCK_COL] = fixedCol;
}

void EffectAttackLock_End(void)
{
  gEffectAttackLock[ATTACK_LOCK_ACTIVE] = FALSE;
}

void EffectAttackLock_ResetAll(void)
{
  gEffectAttackLock[ATTACK_LOCK_ACTIVE] = FALSE;
  gEffectAttackLock[ATTACK_LOCK_ROW] = 0;
  gEffectAttackLock[ATTACK_LOCK_COL] = 0;
}

/* TRUE while a locked attack is in its Damage Step and the attacker's controller is not fixedDuelist (so the card's controller's
 * opponent cannot activate Spells or Traps). The attacker must still hold the flag in its cell. */
u8 EffectAttackLock_BlocksDuelist(u8 fixedDuelist)
{
  u8 row;
  u8 col;
  struct DuelCard *attacker;
  u8 attackerDuelist;

  if (gEffectAttackLock[ATTACK_LOCK_ACTIVE] == FALSE)
    return FALSE;
  row = gEffectAttackLock[ATTACK_LOCK_ROW];
  col = gEffectAttackLock[ATTACK_LOCK_COL];
  if (!Duel_IsFixedMonsterRow(row) || col >= MAX_ZONES_IN_ROW)
    return FALSE;
  attacker = gFixedZones[row][col];
  if (attacker == NULL || attacker->id == CARD_NONE)
    return FALSE;
  if (!Effect_ZoneHasRule(attacker, EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP))
    return FALSE;
  attackerDuelist = Duel_FixedDuelistForMonsterRow(row);
  return attackerDuelist != fixedDuelist;
}
