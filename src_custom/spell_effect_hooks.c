#include "global.h"
#include "common-chax.h"
#include "configs/runtime.h"
#include "constants/card_ids.h"
#include "constants/spell_effects.h"
#include "custom_field_spell.h"
#include "spell_effects.h"
#include "royal_decree.h"
#include "duel_helpers.h"
#include "effect_system.h"
#include "effect.h"
#include "effect_cost_rules.h"
#include "effect_events.h"
#include "cyber_slash_harpie_lady.h"
#include "field_barrier.h"
#include "secret_village_of_the_spellcasters.h"
#include "world_suppression.h"
#include "kishido_spirit.h"
#include "spell_economics.h"
#include "monster_reborn.h"
#include "generated/spell_effect_dispatch_decls.inc"
void ApplyMahaVailoEquipBonus(struct DuelCard* zone);
extern const u8 gCardSelectableOnce_Hook[];

void ActivateSpellEffect(void);
void ActivateTrapEffect(u16 lp);
unsigned IsTrapTriggered(void);

static void SetupSpellTrapOrigin(void)
{
  u8 spellRow;
  u8 spellCol;

  if (GetSpellType(gSpellEffectData.id) == SPELL_TYPE_EQUIP) {
    spellRow = gSpellEffectData.row2;
    spellCol = gSpellEffectData.col2;
  } else {
    spellRow = gSpellEffectData.row1;
    spellCol = gSpellEffectData.col1;
  }

  gTrapEffectData.originRow = spellRow;
  gTrapEffectData.originCol = spellCol;
  gTrapEffectData.originCardId = gSpellEffectData.id;
}

static u8 SpellHandlesOwnTrapResponse(u16 spellId, u8 spellEffect)
{
  if (GetSpellType(spellId) == SPELL_TYPE_EQUIP)
    return TRUE;

  switch (spellId) {
    case GOBLIN_THIEF:
    case METEOR_OF_DESTRUCTION:
    case H_HEATED_HEART:
    case ELEGANT_EGOTIST:
    case DIFFUSION_WAVE_MOTION:
    case CREATURE_SWAP:
    case THUNDER_CRASH:
    case RAIN_OF_MERCY:
    case UPSTART_GOBLIN:
    case R_RIGHTEOUS_JUSTICE:
      return TRUE;
    default:
      break;
  }

  switch (spellEffect) {
    case SPELL_EFFECT_MOOYAN_CURRY:
    case SPELL_EFFECT_RED_MEDICINE:
    case SPELL_EFFECT_GOBLINS_SECRET_REMEDY:
    case SPELL_EFFECT_SOUL_OF_THE_PURE:
    case SPELL_EFFECT_DIAN_KETO_THE_CURE_MASTER:
    case SPELL_EFFECT_SPARKS:
    case SPELL_EFFECT_HINOTAMA:
    case SPELL_EFFECT_FINAL_FLAME:
    case SPELL_EFFECT_OOKAZI:
    case SPELL_EFFECT_TREMENDOUS_FIRE:
    case SPELL_EFFECT_DARK_HOLE:
    case SPELL_EFFECT_RAIGEKI:
      return TRUE;
    default:
      return FALSE;
  }
}

static u8 TryResolveSpellActivationThroughTraps(u16 spellId)
{
  return Duel_TryResolveSpellThroughTraps(spellId, NULL) != DUEL_ACTION_BLOCKED;
}

LYN_REPLACE_CHECK(ActivateSpellEffect);
static void ActivateSpellEffect__Body(void)
{
  struct DuelCard *zone;
  u8 manualTrap;

  if (gSpellEffectData.row1 == ACTIVE_DUELIST_HAND) {
    if (!TryPayHandPlayLpCost())
      return;
  }

  ResetCardEffectTextData();
  SetCardEffectTextType(1);
  SetCardInfo(gSpellEffectData.id);
  SetupSpellTrapOrigin();
  /* A manual Trap (TRAP_MANUAL_ACTIVATE) got its trap-response window at Duel_TryResolveTrapThroughTraps below. */
  manualTrap = GetTypeGroup(gSpellEffectData.id) == TYPE_GROUP_TRAP && Effect_HasManualTrap(gSpellEffectData.id);

  if (Duel_IsCardActivationBlocked(gSpellEffectData.id)) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  if ((GetTypeGroup(gSpellEffectData.id) == TYPE_GROUP_SPELL
       || GetTypeGroup(gSpellEffectData.id) == TYPE_GROUP_RITUAL)
      && SecretVillage_BlocksSpellActivation(
          gTurnDuelistBattleState[WhoseTurn()] == &gDuel.duelistbattleState[DUEL_PLAYER]
              ? DUEL_PLAYER
              : DUEL_OPPONENT)) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];
  if (zone != NULL && !zone->isLocked
      && FieldBarrier_IsFieldSpellCard(gSpellEffectData.id)
      && FieldBarrier_BlocksNewFieldSpellActivation(WhoseTurn())) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  if (gSpellEffectData.id == MONSTER_REBORN && !CanActivateMonsterReborn()) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  if (MagiciansRightHand_ShouldNegateSpell(WhoseTurn())) {
    MagiciansRightHand_MarkSpellNegationUsed(WhoseTurn());
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  if (Duel_IsCardActivationBlocked(gSpellEffectData.id)) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return;
  }

  if (GetTypeGroup(gSpellEffectData.id) == TYPE_GROUP_TRAP) {
    TryActivateRoyalDecreeOnTrapChain();
    if (Duel_IsCardActivationBlocked(gSpellEffectData.id)) {
      if (!gHideEffectText)
        PlayMusic(SFX_FORBIDDEN);
      return;
    }
    if (Duel_TryResolveTrapThroughTraps(gSpellEffectData.id) == DUEL_ACTION_BLOCKED)
      return;
  }

  if (!manualTrap && !SpellHandlesOwnTrapResponse(gSpellEffectData.id, gCardInfo.spellEffect)) {
    if (!TryResolveSpellActivationThroughTraps(gSpellEffectData.id))
      return;
  }

  if (IsWorldSuppressionNegatingFieldSpell(gSpellEffectData.id)) {
    struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

    Duel_ShowEffectText(gSpellEffectData.id);
    if (zone != NULL)
      Duel_DestroyZone(zone, ACTIVE_DUELIST, TRUE);
    return;
  }

  if (gCardSelectableOnce_Hook[gSpellEffectData.id] && gSpellEffectData.row1 == ACTIVE_DUELIST_HAND) {
    u8 controllerBackrow = (WhoseTurn() == DUEL_PLAYER) ? PLAYER_BACKROW : OPPONENT_BACKROW;
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      struct DuelCard *zone = gFixedZones[controllerBackrow][i];
      if (zone != NULL && zone->id == gSpellEffectData.id && zone->isFaceUp == TRUE) {
        if (!gHideEffectText)
          PlayMusic(SFX_FORBIDDEN);
        return;
      }
    }
  }

  {
    u8 activateFlags = EFFECT_EVENT_ACTIVATE_SPELL;
    struct DuelCard *actZone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

    if (GetTypeGroup(gSpellEffectData.id) == TYPE_GROUP_TRAP)
      activateFlags = EFFECT_EVENT_ACTIVATE_TRAP;

    EffectEvent_EmitCardActivate(gSpellEffectData.id, actZone, activateFlags);
    if (EffectEvent_ConsumeActivationNegate()) {
      if (!gHideEffectText)
        PlayMusic(SFX_FORBIDDEN);
      if (actZone != NULL && actZone->id == gSpellEffectData.id)
        Duel_DestroyZone(actZone, ACTIVE_DUELIST, TRUE);
      return;
    }
    /* PG43: a Set Imperial Order turns face-up in response to this activation (its TRAP_ON_OPP_SPELL row, above). Once it stands,
     * no Spell can be activated (IsCardActivationBlockedById), so the activation is refused here, as the legacy chain did before it. */
    if (Duel_IsCardActivationBlocked(gSpellEffectData.id)) {
      if (!gHideEffectText)
        PlayMusic(SFX_FORBIDDEN);
      return;
    }
  }

  if (TryActivateCustomFieldSpell(gSpellEffectData.id))
    return;

  if (TryActivateVanillaFieldSpell(gSpellEffectData.id, gCardInfo.spellEffect))
    return;

  if (gCardInfo.spellEffect >= SPELL_EFFECT_FOREST
      && gCardInfo.spellEffect <= SPELL_EFFECT_YAMI) {
    gSpellEffects[gCardInfo.spellEffect]();
    return;
  }

  if (manualTrap) {
    u8 manualResult = Effect_TryActivateManualTrap(gSpellEffectData.id,
                                                   gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1]);

    if (manualResult == EFFECT_DISPATCH_HANDLED || manualResult == EFFECT_DISPATCH_CANCELLED)
      return;
  }

  /* SPELL_IGNITION Spell (PG31, Wave-Motion Cannon): a charged copy runs its ignition row; otherwise this is the placement, which
   * charges the copy (legacy PlaceWaveMotionCannon: face-up and locked), and the ACTIVATE row below runs with no steps. */
  if (gSpellEffectData.row1 != ACTIVE_DUELIST_HAND && Effect_HasSpellIgnition(gSpellEffectData.id)) {
    struct DuelCard *ignitionZone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

    if (Effect_SpellIgnitionCharged(ignitionZone)) {
      Effect_TryActivateSpellIgnition(gSpellEffectData.id, ignitionZone);
      return;
    }
    if (ignitionZone != NULL)
      Duel_ActivateContinuousZone(ignitionZone);
  }

  if (EffectDispatch_TryActivate(gSpellEffectData.id, EFFECT_KIND_SPELL) == EFFECT_DISPATCH_HANDLED)
    return;

  switch (gSpellEffectData.id) {
#include "generated/spell_effect_dispatch_cases.inc"
    default:
      gSpellEffects[gCardInfo.spellEffect]();
      if (GetSpellType(gSpellEffectData.id) == SPELL_TYPE_EQUIP
          && gTurnZones[gSpellEffectData.row2][gSpellEffectData.col2]->id == CARD_NONE)
        ApplyMahaVailoEquipBonus(gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1]);
      return;
  }
}

void ActivateSpellEffect__Replacement(void)
{
  Duel_BeginSpellEffectResolve();
  ActivateSpellEffect__Body();
  Duel_EndSpellEffectResolve();
  TryResolvePendingCyberSlashBounce();
  Duel_RefreshMonsterStatOverlays();
}
