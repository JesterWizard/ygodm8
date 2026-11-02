#include "global.h"
#include "common-chax.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"
#include "ai_sim.h"

/* PG21 dice. SK_ROLL_DIE rolls one six-sided die into the run (EffectRunCtx.die) and announces it ("Die result: N", the
 * coin announcement of arcana_force_coin.c). SK_DICE_DUEL is the Dice Jar contest: both duelists roll, ties roll again, the
 * loser takes the winner's roll x 500, or 6000 when the winner rolled a 6 (the legacy maths of dice_jar.c, unchanged).
 *
 * The announcement text is one static string per face: the popup text has no number formatting. */

static const u8 sDieResult1[] APPEND_RODATA = "#2#0Die result: 1#1";
static const u8 sDieResult2[] APPEND_RODATA = "#2#0Die result: 2#1";
static const u8 sDieResult3[] APPEND_RODATA = "#2#0Die result: 3#1";
static const u8 sDieResult4[] APPEND_RODATA = "#2#0Die result: 4#1";
static const u8 sDieResult5[] APPEND_RODATA = "#2#0Die result: 5#1";
static const u8 sDieResult6[] APPEND_RODATA = "#2#0Die result: 6#1";

static const u8 *DieResultText(u8 roll)
{
  switch (roll) {
  case 1:
    return sDieResult1;
  case 2:
    return sDieResult2;
  case 3:
    return sDieResult3;
  case 4:
    return sDieResult4;
  case 5:
    return sDieResult5;
  default:
    return sDieResult6;
  }
}

#define DICE_JAR_MAX_DAMAGE 6000
#define DICE_JAR_DAMAGE_PER_PIP 500
#define DIE_SIDES 6

/* Announces a roll of cardId's die (hidden in an AI simulation). */
static void AnnounceDieRoll(u16 cardId, u8 roll)
{
  if (gHideEffectText || cardId == CARD_NONE || roll < 1 || roll > DIE_SIDES)
    return;

  ResetCardEffectTextData();
  gCardEffectTextData.cardId = cardId;
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94((u8 *)DieResultText(roll), cardId, 0, 0, 0);
  SetCardInfo(cardId);
  PlayMusic(SFX_SPELL_ACTIVATION_END);
}

static u8 RollDieOnce(void)
{
  return (u8)RandRangeU8(1, DIE_SIDES);
}

enum DuelActionResult EffectSkeleton_RollDie(const struct EffectRunCtx *run)
{
  u8 roll;

  if (run == NULL || run->die == NULL)
    return DUEL_ACTION_NO_TARGET;
  roll = RollDieOnce();
  *run->die = roll;
  AnnounceDieRoll(run->cardId, roll);
  return DUEL_ACTION_OK;
}

static u16 DamageForWinnerRoll(u8 winnerRoll)
{
  if (winnerRoll == DIE_SIDES)
    return DICE_JAR_MAX_DAMAGE;
  return (u16)winnerRoll * DICE_JAR_DAMAGE_PER_PIP;
}

enum DuelActionResult EffectSkeleton_DiceDuel(const struct EffectRunCtx *run)
{
  u8 activeRoll;
  u8 inactiveRoll;
  u8 winnerRoll;
  u8 loserDuelist;

  do {
    activeRoll = RollDieOnce();
    AnnounceDieRoll(run->cardId, activeRoll);
    inactiveRoll = RollDieOnce();
    AnnounceDieRoll(run->cardId, inactiveRoll);
  } while (activeRoll == inactiveRoll);

  if (activeRoll < inactiveRoll) {
    loserDuelist = ACTIVE_DUELIST;
    winnerRoll = inactiveRoll;
  } else {
    loserDuelist = INACTIVE_DUELIST;
    winnerRoll = activeRoll;
  }

  if (Duel_ChangeLp(loserDuelist, -(s32)DamageForWinnerRoll(winnerRoll), TRUE) == DUEL_ACTION_DUEL_OVER)
    return DUEL_ACTION_DUEL_OVER;
  return DUEL_ACTION_OK;
}
