#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "dynamic_equip.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"

/* SK_EQUIP: an Equip Spell (ACTIVATE SPELL, stays_on_field, one step). The target is picked in effect_skeleton_ops.c
 * (EquipOneTarget with PickOneField: the cursor for the player, the first match for the AI; a cancel or no target
 * destroys the Spell, as SK_BIND). This file is the act on the chosen monster: the link and the stages.
 *
 * The link lives in gDynamicEquipLinks (dynamic_equip.c): it ends when the Spell or the monster leaves the field, and its
 * stages are kept by CountStagesForSpell, which reads the generated sEffectEquipRows row (the same amount as the step).
 * The rules are read by EffectEquip_ZoneHasRule (dynamic_equip.c) through the same row. No static state: custom code has
 * no writable RAM. */

enum DuelActionResult EffectSkeleton_EquipTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                 struct DuelCard *target)
{
  struct DuelCard *spellZone;
  u8 stages;

  if (step == NULL || run == NULL || target == NULL || target->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  spellZone = run->source;
  if (spellZone == NULL || spellZone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  stages = (u8)step->a2;
  /* Linked first: a link that cannot be made (no fixed cell) gives no stages either. */
  if (!RegisterDynamicEquip(spellZone, target, spellZone->id, stages))
    return DUEL_ACTION_NO_TARGET;
  ApplyDynamicEquipStages(target, stages);
  Duel_ActivateContinuousZone(spellZone);
  NotifyDynamicEquipFieldChanged();
  return DUEL_ACTION_OK;
}
