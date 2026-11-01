#include "global.h"
#include "effect_events.h"
#include "common-chax.h"
#include "duel_helpers.h"

/* Only the summon procedure lives here. The stat stage (per Dragon in the GY) is the
 * PERMANENT skeleton entry in tools/effect_scripts_manifest.json. */
extern const u8 gActivationDescription_BlueEyesShiningDragon_Popup2[];

static void ShowBlueEyesShiningDragonActivationText(void) {
  u8 hideEffectText = gHideEffectText;

  gHideEffectText = FALSE;
  ResetCardEffectTextData();
  gCardEffectTextData.cardId = BLUE_EYES_SHINING_DRAGON;
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94((u8 *)gActivationDescription_BlueEyesShiningDragon_Popup2, BLUE_EYES_SHINING_DRAGON, 0, 0, 0);
  SetCardInfo(BLUE_EYES_SHINING_DRAGON);
  PlayMusic(SFX_SPELL_ACTIVATION_END);
  gHideEffectText = hideEffectText;
}

static u8 BlueEyesShiningDragonOnField(void) {
  return RowHasCardMatch(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW], BLUE_EYES_SHINING_DRAGON)
      || RowHasCardMatch(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW], BLUE_EYES_SHINING_DRAGON);
}

// in-place BEUD zone replacement; Duel_SpecialSummon* only fills empty zones
static void InitLockedSpecialSummonZone(struct DuelCard *zone, struct DuelSummonOpts opts) {
  ResetPermStage(zone);
  ResetTempStage(zone);
  zone->unkTwo = 0;
  zone->unkThree = 0;
  zone->willChangeSides = 0;
  zone->effectExhausted = 0;
  zone->effectUsedThisTurn = 0;
  zone->isFaceUp = TRUE;
  zone->isDefending = FALSE;
  zone->isLocked = opts.lockMonster;
  zone->unk4 = opts.markSpecialSummon ? 2 : 0;
}

static u8 TryAutoSummonBlueEyesShiningDragonForDuelist(u8 duelist) {
  u8 monsterRow = duelist == ACTIVE_DUELIST
      ? ACTIVE_DUELIST_MONSTER_ROW
      : INACTIVE_DUELIST_MONSTER_ROW;
  s8 beudCol;
  s8 shiningHandCol;
  struct DuelCard *summonZone;
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(FALSE);

  if (!RowHasCardMatch(gTurnZones[monsterRow], BLUE_EYES_ULTIMATE_DRAGON))
    return FALSE;

  if (!RowHasCardMatch(gTurnHands[duelist], BLUE_EYES_SHINING_DRAGON))
    return FALSE;

  beudCol = GetFirstCardMatchZoneId(gTurnZones[monsterRow], BLUE_EYES_ULTIMATE_DRAGON);
  shiningHandCol = GetFirstCardMatchZoneId(gTurnHands[duelist], BLUE_EYES_SHINING_DRAGON);

  if (beudCol < 0 || shiningHandCol < 0)
    return FALSE;

  opts.lockMonster = TRUE;
  ShowBlueEyesShiningDragonActivationText();

  summonZone = gTurnZones[monsterRow][beudCol];
  ClearZoneAndSendMonToGraveyard2(summonZone, duelist);
  summonZone->id = BLUE_EYES_SHINING_DRAGON;
  InitLockedSpecialSummonZone(summonZone, opts);
  EffectEvent_ClearZoneNoSend(gTurnHands[duelist][shiningHandCol]);

  return TRUE;
}

u8 TryAutoSummonBlueEyesShiningDragon(void) {
  if (IsDuelOver() == TRUE)
    return FALSE;

  if (BlueEyesShiningDragonOnField())
    return FALSE;

  if (TryAutoSummonBlueEyesShiningDragonForDuelist(ACTIVE_DUELIST))
    return TRUE;

  if (TryAutoSummonBlueEyesShiningDragonForDuelist(INACTIVE_DUELIST))
    return TRUE;

  return FALSE;
}
