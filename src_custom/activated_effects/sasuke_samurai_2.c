#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_skeleton.h"
#include "sasuke_samurai_2.h"

/* PG21: Sasuke Samurai #2 is a skeleton IGNITION row (tools/effect_scripts_manifest.json): SK_REQUIRE 800 LP, SK_CHANGE_LP -800,
 * then SK_TIMED_LOCK (NO_SPELLS and NO_TRAPS, both players) until the End Phase. The lock lives in effect_timed_locks.c and is
 * cleared at the turn boundary. The name below is kept because the activation checks read it: TRUE while the Trap lock holds. */
u8 SasukeSamurai2_AreInactiveBackrowTrapsBlocked(void)
{
  return EffectTimedLocks_Has(EFFECT_RULE_NO_TRAPS);
}
