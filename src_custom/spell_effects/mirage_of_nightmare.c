#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "spell_effects.h"

/* Mirage of Nightmare: the activation only. The opponent's Standby draw (draw until 4, once per turn) is the ON_END_PHASE
 * skeleton entry in tools/effect_scripts_manifest.json (SK_DRAW to_hand_size 4), which runs on the face-up copy. */

static void MIRAGE_OF_NIGHTMARE_ResolveBody(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);
  Duel_ShowEffectText(MIRAGE_OF_NIGHTMARE);
}

APPEND_TEXT void EffectMIRAGE_OF_NIGHTMARE(void)
{
  if (Duel_TryResolveSpellThroughTraps(MIRAGE_OF_NIGHTMARE, MIRAGE_OF_NIGHTMARE_ResolveBody)
      == DUEL_ACTION_BLOCKED)
    return;
}
