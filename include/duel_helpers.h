#ifndef GUARD_DUEL_HELPERS_H
#define GUARD_DUEL_HELPERS_H

#include "global.h"
#include "duel.h"
#include "exchange_hand_selection.h"

enum DuelActionResult {
  DUEL_ACTION_OK,
  DUEL_ACTION_DUEL_OVER,
  DUEL_ACTION_NO_TARGET,
  DUEL_ACTION_NO_ZONE,
  DUEL_ACTION_BLOCKED,
  DUEL_ACTION_INVALID,
  /* The player cancelled a skeleton target pick. Only an ACTIVATED (IGNITION) script stops on it;
   * EffectOp_RunScript reports it, and nothing is activated or marked. */
  DUEL_ACTION_CANCELLED,
};

enum DuelSummonMode {
  DUEL_SUMMON_SPECIAL_FACE_UP_ATK,
  DUEL_SUMMON_SPECIAL_FACE_UP_DEF,
  DUEL_SUMMON_NORMAL_FACE_UP_ATK,
  DUEL_SUMMON_NORMAL_SET,
  /* Special Summoned face-down in Defense Position (a Set). A special summon: SummonModeIsSpecial is TRUE for it. */
  DUEL_SUMMON_SPECIAL_SET,
};

/* DuelSummonOpts.summonKind: how a special summon was made, for ON_SUMMON's summon_mode (EFFECT_SUMMON_* in
 * include/effect_events.h). NONE is every ordinary Special Summon; FUSION and SYNCHRO are set by their callers. */
enum DuelSummonKind {
  DUEL_SUMMON_KIND_NONE,
  DUEL_SUMMON_KIND_FUSION,
  DUEL_SUMMON_KIND_SYNCHRO,
};

struct DuelSummonOpts {
  u8 updateGfx;
  enum DuelSummonMode mode;
  u8 markSpecialSummon;
  u8 lockMonster;
  u8 summonKind; /* enum DuelSummonKind */
  /* The zone a Special Summon came from: EFFECT_SUMMON_FROM_* (effect_events.h), set by the Duel_SpecialSummon* helper that
   * takes the monster. 0 for a Normal Summon and for a summon with no known source (ON_SUMMON's summon_from matches none). */
  u8 summonFrom;
  /* GB1: the monster is Special Summoned by the effect of a Gladiator Beast (the legacy TAG_SS zone mark, set in PlaceMonsterFromId
   * before the ON_SUMMON event, so a self_summoned_by_gb row sees it). FALSE for every other summon. */
  u8 summonByGb;
};

typedef u8 (*MonsterZonePredicate)(struct DuelCard *zone);
typedef u8 (*DuelZoneStatApplier)(struct DuelCard *zone);

struct DuelSummonOpts Duel_DefaultSpecialSummonOpts(u8 updateGfx);
struct DuelSummonOpts Duel_DefaultNormalSummonOpts(u8 updateGfx);
u8 Duel_CardCannotBeSpecialSummoned(u16 cardId);
u8 Duel_BlocksExtraDeckSpecialSummon(u16 cardId);

u8 Duel_CountCardsInHand(struct DuelCard **handRow);
enum DuelActionResult Duel_DrawCards(u8 duelist, u8 count, u8 updateGfx);
enum DuelActionResult Duel_DrawCardsUntilHandSize(u8 turnDuelist, u8 targetHandSize, u8 updateGfx);
enum DuelActionResult Duel_MillTopDeckCards(u8 duelist, u8 count, u8 updateGfx);
/* DT3: a mill whose cards carry extra cause bits (EFFECT_EVENT_SENT_BY_OPPONENT for an opponent's effect). */
enum DuelActionResult Duel_MillTopDeckCardsCaused(u8 duelist, u8 count, u8 updateGfx, u8 causeFlags);

enum DuelActionResult Duel_DestroyZone(struct DuelCard *zone, u8 graveyardDuelist, u8 updateGfx);

#define DECKMENU_SAVE() do { \
  u32 _i; \
  for (_i = 0; _i < sizeof(gDeckMenu); _i++) \
    ((u8 *)&savedDeckMenu)[_i] = ((u8 *)&gDeckMenu)[_i]; \
} while(0)

#define DECKMENU_RESTORE() do { \
  u32 _i; \
  for (_i = 0; _i < sizeof(gDeckMenu); _i++) \
    ((u8 *)&gDeckMenu)[_i] = ((u8 *)&savedDeckMenu)[_i]; \
} while(0)
void Duel_DestroyMaskedMonstersInFixedRow(u8 fixedRow, u8 colMask, u8 graveyardDuelist, u8 updateGfx);
enum DuelActionResult Duel_DestroyAllMonstersMatching(u8 turnRow, MonsterZonePredicate pred,
                                                       u8 updateGfx);
enum DuelActionResult Duel_DestroyAllMonstersOfType(u8 turnRow, u8 monsterType, u8 updateGfx);
enum DuelActionResult Duel_DestroyAllInTurnRow(u8 turnRow, u8 graveyardDuelist, u8 updateGfx);
/* Crush Card: final ATK (field+stage) >= atkMin; skip gods. */
enum DuelActionResult Duel_DestroyMonstersInRowWithFinalAtkGte(u8 turnRow, u16 atkMin,
                                                              u8 updateGfx);
/* Beckon to Darkness: one highest-ATK non-god in row. */
enum DuelActionResult Duel_DestroyHighestAtkMonsterInRow(u8 turnRow, u8 updateGfx);

enum DuelActionResult Duel_DiscardFromHand(u8 duelist, u8 count, HandCardPredicate pred,
                                           u8 updateGfx);
enum DuelActionResult Duel_DiscardRandomFromHand(u8 duelist, u8 count, u8 updateGfx);
s8 Duel_PickRandomHandZone(u8 turnDuelist);
enum DuelActionResult Duel_DestroyAllHandCards(u8 duelist, u8 updateGfx);
/* Final Destiny hand wipe — match vanilla IsGodCard skip. */
enum DuelActionResult Duel_DestroyAllHandCardsExceptGods(u8 duelist, u8 updateGfx);
/* DT9: LP cost marker (gLpCostDepth, asm/ram_map_ewram.s, transient). A cost is an LP payment the card's text asks for ("pay N LP"),
 * never effect damage. Duel_PayLpCost is Duel_ChangeLp with the marker set; Duel_BeginLpCost / Duel_EndLpCost wrap a whole payment. */
extern u8 gLpCostDepth;
void Duel_BeginLpCost(void);
void Duel_EndLpCost(void);
enum DuelActionResult Duel_PayLpCost(u8 targetDuelist, s32 delta, u8 updateGfx);
enum DuelActionResult Duel_ChangeLp(u8 targetDuelist, s32 delta, u8 updateGfx);
/* Restructer Revolution: burn (opp hand count * perCard). */
enum DuelActionResult Duel_BurnPerOpponentHandCard(u16 perCard, u8 updateGfx);

void Duel_FaceUpMonstersInTurnRow(u8 turnRow);
void Duel_FaceUpHandCards(u8 duelist);
void Duel_DecrementPermStageInTurnRow(u8 turnRow, u8 times);
void Duel_ResetNegativePermStagesInTurnRow(u8 turnRow);
/* Stop Defense: block opp defense + force ATK face-up on opp monsters. */
void Duel_ApplyStopDefense(void);

void Duel_IncrementPermStageOnDuelistMonsters(u8 turnDuelist);
void Duel_RefreshMonsterStatOverlays(void);
u8 Duel_ShouldActivateTurnEffect(u16 cardId, u8 requireDefending, u8 requireAttacking);

u16 Duel_ClampStat(u32 stat);
/* ATK/DEF after stage modifier (matches vanilla GetStageModifiedStat). */
u16 Duel_StageModifiedStat(u16 stat, s8 stage);
u16 Duel_StatFromCount(u32 count, u16 perUnit, u32 base);
u8 Duel_CardHasMonsterType(u16 cardId, u8 monsterType);
u8 Duel_CardNameContains(u16 cardId, const char *needle);
u8 Duel_CardsShareName(u16 a, u16 b);
u16 Duel_GetEffectiveCardId(struct DuelCard *zone);
/* Card whose printed Level/stats "this card" refers to (host when effects are copied). */
u16 Duel_EffectHostCardId(struct DuelCard *zone);
/* Effect card currently active on the zone (copied effect id, else zone->id). */
u16 Duel_ZoneEffectCardId(struct DuelCard *zone);
/* DT7: the card id a field zone shows for a card-id filter: the name rules only (Dark Magician the Magician of Black Magic / of Black
 * Chaos / the Dragon Knight name themselves Dark Magician on the field). Copy identities are not applied here. */
u16 Duel_ZoneNameCardId(struct DuelCard *zone);
/* True if zone is effectCardId, or a host that has copied effectCardId's effects. */
u8 Duel_ZoneHasEffectOfCard(struct DuelCard *zone, u16 effectCardId);
/* Additive ATK from a copied passive/continuous effect (0 if none registered). */
u16 Duel_CopiedPassiveAtkBonus(struct DuelCard *hostZone, u16 effectCardId);
/* Temporarily treat a copy-host zone as its effect card for handler dispatch. */
u16 Duel_BeginCopiedEffectIdentity(struct DuelCard *zone);
void Duel_EndCopiedEffectIdentity(struct DuelCard *zone, u16 savedHostId);
u8 Duel_IsAmazonessCard(u16 cardId);
u8 Duel_IsElementalHeroCard(u16 cardId);
u8 Duel_IsFiendZone(struct DuelCard *zone);
u8 Duel_FindFixedMonsterZone(struct DuelCard *zone, u8 *fixedRow, u8 *col);
u8 Duel_FindFixedZone(struct DuelCard *zone, u8 *fixedRow, u8 *col);
u8 Duel_FindTurnMonsterZone(struct DuelCard *zone, u8 *turnRow, u8 *col);
u8 Duel_CountMonstersOnFixedRow(u8 fixedRow);
u8 Duel_OpponentMonsterRowForZone(struct DuelCard *zone);
u8 Duel_CountFixedMonstersMatching(MonsterZonePredicate pred);
u8 Duel_TurnRowHasOtherMonsterMatching(u8 turnRow, u8 exceptCol, MonsterZonePredicate pred);
void Duel_WriteCardInfoStats(u16 cardId, u16 atk, u16 def);
u8 Duel_ApplyStatModViaZoneApplier(struct StatMod *ptr, u16 cardId,
                                   DuelZoneStatApplier applyZone);
u8 Duel_TryApplyDynamicZoneStats(struct DuelCard *zone);
u8 Duel_TryApplyDynamicStatMod(struct StatMod *ptr);
u8 Duel_CanBeAttackedUnlessControllerHasOther(struct DuelCard *zone, u16 cardId,
                                              MonsterZonePredicate otherPred);
u8 Duel_CanAttackMonsterZone(struct DuelCard *zone);
struct DuelCard *Duel_GetForcedAttackTarget(u8 defenderDuelist);
/* MUST_BE_ATTACKED: the monster of defenderDuelist that the opponent must attack (NULL if none). */
struct DuelCard *Duel_GetMustBeAttackedTarget(u8 defenderDuelist);
u8 Duel_MonsterMayBeAttacked(struct DuelCard *zone);
u8 Duel_ForcedAttackBlocksDirect(u8 defenderDuelist);

u8 CanMonsterBeDestroyedByBattle(u16 cardId, u8 duelist, u16 battleAtk, u16 opponentBattleAtk);
/* As CanMonsterBeDestroyedByBattle, and FALSE for a zone that a grant or binding gives CANNOT_BE_DESTROYED_BY_BATTLE. */
u8 CanZoneBeDestroyedByBattle(const struct DuelCard *zone, u16 cardId, u8 duelist, u16 battleAtk, u16 opponentBattleAtk);
void Duel_ApplyBattleDestroyProtection(void);
void Duel_RemapMutualDestroyBattleAnim(u8 playerDestroy, u8 opponentDestroy);

void Duel_ActivateContinuousZone(struct DuelCard *zone);
enum DuelActionResult Duel_ActivateContinuousTrapPreamble(struct DuelCard *zone, u16 trapId);
void Duel_TryActivateBackrowTrapOnTurnStart(u16 trapId,
                                            void (*activateBody)(struct DuelCard *));
u16 Duel_GetZoneFinalAtk(struct DuelCard *zone);
u16 Duel_GetZoneFinalDef(struct DuelCard *zone);
u8 Duel_FixedMonsterRowForDuelist(u8 fixedDuelist);
u8 Duel_FixedDuelistForMonsterRow(u8 fixedRow);
u8 Duel_TurnMonsterRowForDuelist(u8 turnDuelist);
u8 Duel_TurnDuelistForFixedDuelist(u8 fixedDuelist);
/* Fixed duelist (DUEL_PLAYER / DUEL_OPPONENT) of a turn duelist (ACTIVE_DUELIST / INACTIVE_DUELIST). */
u8 Duel_FixedDuelistForTurnDuelist(u8 turnDuelist);
u8 Duel_TurnDuelistMatchingWhoseTurn(u8 fixedDuelist);
u8 Duel_CountMonstersOnTurnRow(u8 turnRow);
u8 Duel_IsFixedMonsterRow(u8 fixedRow);
u8 Duel_IsTurnMonsterRow(u8 turnRow);
u8 Duel_FixedMonsterRowToTurnMonsterRow(u8 fixedRow);
u8 Duel_FixedMonsterRowHasMultipleMonsterTypes(u8 fixedRow);
u8 Duel_GetLeftmostMonsterTypeOnFixedRow(u8 fixedRow);
enum DuelActionResult Duel_EnforceSingleMonsterTypeOnFixedRow(u8 fixedRow, u8 updateGfx);
void Duel_EnforceSingleMonsterTypeOnBothMonsterRows(u8 updateGfx);
void Duel_NotifyFixedMonsterRowChanged(u8 fixedRow);
void Duel_NotifyMonsterZoneChanged(struct DuelCard *zone);
/* Control change (duel_helpers.c). Duel_TakeControlZone moves src to the first empty monster zone of newTurnDuelist and returns
 * the new zone, or NULL when src is empty or that row is full. Duel_SwapControlZones swaps two zones (no announcement). */
struct DuelCard *Duel_TakeControlZone(struct DuelCard *src, u8 newTurnDuelist);
void Duel_SwapControlZones(struct DuelCard *zoneA, struct DuelCard *zoneB);
void Duel_CheckRivalryOfWarlordsAfterFieldChange(void);
u8 Duel_IsMonsterZoneTarget(u16 cardId);
u8 Duel_CardIsMonster(u16 cardId);
struct DuelCard *Duel_FindFixedZoneById(u8 fixedRow, u16 cardId, u8 requireFaceUp);
struct DuelCard *Duel_FindBackrowCard(u8 fixedDuelist, u16 cardId, u8 requireFaceUp);
struct DuelCard *Duel_FindBackrowCardOnField(u16 cardId, u8 requireFaceUp);
u8 Duel_IsBackrowCardOnField(u16 cardId, u8 requireFaceUp);

/* One face-up backrow snapshot for ApplyFieldZoneStats overlay storms.
 * Begin/End nest; FindBackrow* with requireFaceUp uses the snapshot while active. */
void Duel_BeginFaceUpBackrowCache(void);
void Duel_EndFaceUpBackrowCache(void);
u8 Duel_FixedMonsterSlotBit(const struct DuelCard *zone);
u8 Duel_ZoneIsHandSlot(const struct DuelCard *zone);
enum DuelActionResult Duel_ChangeLpSuppressingEffectText(u8 turnDuelist, s32 delta, u8 updateGfx);
enum DuelActionResult Duel_ChangeLpWithPrefaceText(u8 turnDuelist, s32 delta, u16 cardId,
                                                   u8 textType, u8 updateGfx);
enum DuelActionResult Duel_ResolveBurnSpell(u16 spellId, s32 damage, u8 destroySpellGfx);
enum DuelActionResult Duel_ResolveHealSpell(u16 spellId, s32 heal, u8 destroySpellGfx);
/* Trap gate + burn/heal body without ROM-backed callback statics (APPEND_DATA). */
enum DuelActionResult Duel_TryResolveBurnSpellThroughTraps(u16 spellId, s32 damage);
enum DuelActionResult Duel_TryResolveHealSpellThroughTraps(u16 spellId, s32 heal);
enum DuelActionResult Duel_TryResolveStealLpThroughTraps(u16 spellId, s32 amount);
enum DuelActionResult Duel_TryResolveUpstartThroughTraps(u16 spellId, s32 opponentHeal);
enum DuelActionResult Duel_TryResolveBothPlayersHealThroughTraps(u16 spellId, s32 heal);
enum DuelActionResult Duel_TryResolveDestroyInactiveMonstersThroughTraps(u16 spellId);
/* Thunder Crash-style: wipe active monster row, burn per destroyed. */
enum DuelActionResult Duel_TryResolveDestroyActiveMonstersBurnPerThroughTraps(u16 spellId,
                                                                              u16 damagePer);
/* That Grass Looks Greener: mill until remaining deck == opponent's. */
enum DuelActionResult Duel_MillDeckDifferenceToMatchOpponent(u8 updateGfx);
void Duel_ShowTrapResponseText(u16 trapId, u16 originCardId);

void Duel_ShowEffectText(u16 cardId);
void Duel_ShowEffectTextTyped(u16 cardId, u8 textType);
/* Popup for one of a card's manifest effect_texts (see card_effect_texts.h). */
void Duel_ShowCardEffectText(u16 cardId, u16 effectTextId);

enum DuelActionResult Duel_TryResolveSpellThroughTraps(u16 spellId, void (*resolveBody)(void));
enum DuelActionResult Duel_TryResolveSpellThroughTrapsEx(u16 spellId, u16 trapLp,
                                                         void (*resolveBody)(void));
enum DuelActionResult Duel_TryResolveTrapThroughTraps(u16 trapId);

s16 Duel_FindDeckCardIndex(u8 duelist, u16 cardId);
enum DuelActionResult Duel_RemoveDeckCardAt(u8 duelist, u8 index, u8 updateGfx);
void Duel_ShuffleDeckFromDrawn(u8 duelist);
enum DuelActionResult Duel_AddDeckCardToHand(u8 duelist, u16 cardId, u8 updateGfx);
/* INF14b: first empty hand slot of duelist over the expanded hand, or -1 when the hand is full. */
s8 Duel_FirstEmptyHandSlot(u8 duelist);
/* Face-down card into the first empty hand slot (no deck or graveyard change). */
enum DuelActionResult Duel_AddCardIdToHand(u8 duelist, u16 cardId, u8 updateGfx);

enum DuelActionResult Duel_SpecialSummonFromHand(u8 duelist, u16 cardId, HandCardPredicate pred,
                                                 struct DuelSummonOpts opts);
enum DuelActionResult Duel_SpecialSummonFromHandZone(u8 duelist, s8 handZone,
                                                     struct DuelSummonOpts opts);
/* As above, with the hand (or Deck) of handDuelist and the field of summonDuelist (turn-relative). The same
 * duelist for both is the plain call. */
enum DuelActionResult Duel_SpecialSummonFromHandZoneFor(u8 handDuelist, u8 summonDuelist, s8 handZone,
                                                        struct DuelSummonOpts opts);
enum DuelActionResult Duel_SpecialSummonFromGrave(u8 duelist, u16 cardId, struct DuelSummonOpts opts);
enum DuelActionResult Duel_SpecialSummonFromDeck(u8 duelist, u16 cardId, struct DuelSummonOpts opts);
enum DuelActionResult Duel_SpecialSummonFromDeckFor(u8 deckDuelist, u8 summonDuelist, u16 cardId,
                                                    struct DuelSummonOpts opts);
enum DuelActionResult Duel_SpecialSummonMonsterId(u8 duelist, u16 monsterId,
                                                  struct DuelSummonOpts opts);

enum DuelActionResult Duel_NormalSummonFromHand(u8 duelist, u16 cardId, HandCardPredicate pred,
                                                struct DuelSummonOpts opts);

enum DuelActionResult Duel_ReturnMonsterZoneToOwnerHand(struct DuelCard *zone, u8 updateGfx);
enum DuelActionResult Duel_BanishZone(struct DuelCard *zone, u8 updateGfx);
u16 Duel_BanishGraveyardAtFixed(u8 fixedDuelist, u8 index);
u16 Duel_BanishGraveyardAtTurn(u8 turnDuelist, u8 index);
u16 Duel_BanishGraveyardTopTurn(u8 turnDuelist);

void Duel_BeginSpellEffectResolve(void);
void Duel_EndSpellEffectResolve(void);
u8 Duel_IsSpellEffectResolving(void);
/* INF23 (Elemental HERO Wildheart): a Trap card is resolving (ActivateTrapEffect and the Trap skeleton run). */
void Duel_BeginTrapEffectResolve(void);
void Duel_EndTrapEffectResolve(void);
u8 Duel_IsTrapEffectResolving(void);
/* INF23: TRUE when zone is a face-up monster with EFFECT_RULE_IMMUNE_TO_TRAPS (the zone flag only; no Trap resolution needed). */
u8 Duel_ZoneIsImmuneToTrapEffects(const struct DuelCard *zone);
/* INF23: TRUE when a Trap that is resolving may not destroy, return or banish zone (the flag with a Trap resolving). */
u8 Duel_TrapEffectBlockedOnZone(const struct DuelCard *zone);
void Duel_BeginMonsterEffectResolve(void);
void Duel_EndMonsterEffectResolve(void);
u8 Duel_IsMonsterEffectResolving(void);
/* Fixed duelist of the Spell whose effect is resolving (the turn duelist for legacy callers; see duel_helpers.c). */
u8 Duel_SpellEffectOwnerFixed(void);
/* TRUE when a Spell effect from spellOwnerFixed (DUEL_PLAYER / DUEL_OPPONENT) does not affect zone (legacy list, IMMUNE_TO_SPELLS,
 * IMMUNE_TO_OPP_SPELLS). */
u8 Duel_ZoneIsImmuneToSpellFrom(struct DuelCard *zone, u8 spellOwnerFixed);
/* As Duel_ZoneIsImmuneToSpellFrom with no known owner: IMMUNE_TO_OPP_SPELLS does not apply. */
u8 Duel_ZoneIsImmuneToSpellEffects(struct DuelCard *zone);
u8 Duel_SpellMayTargetMonsterZone(struct DuelCard *zone);
u8 Duel_IsAnyTrapActivationBlocked(void);
u8 Duel_IsCardActivationBlocked(u16 cardId);
/* As Duel_IsCardActivationBlocked, for the fixed duelist's own activations (trap responses): that duelist's name lock. */
u8 Duel_IsCardActivationBlockedFor(u8 fixedDuelist, u16 cardId);
/* TRUE when the fixed duelist's Traps are locked in the Battle Phase by OPP_NO_TRAPS_IN_BATTLE_PHASE (Mirage Dragon). */
u8 Duel_TrapsLockedInBattlePhaseFor(u8 fixedDuelist);
u8 Duel_DuelistActivationsProtectedFromNegation(u8 fixedDuelist);
/* True when gTrapEffectData.origin is a spell/trap activation protected from negation. */
u8 Duel_IsOriginActivationProtectedFromNegation(void);

// --- PickZone targeting helper ---
// Eliminates per-card headers, cursor constants, and code_8043EF4_hooks.c edits.
// Effects call Duel_SetupPickZone + Duel_EnterPickZoneTargeting instead of
// defining a DUEL_CURSOR constant and wiring A/B button dispatch.

#define DUEL_CURSOR_PICK_ZONE 200

typedef u8 (*PickZoneValidator)(u8 fixedRow, u8 fixedCol);
typedef void (*PickZoneResolver)(u8 fixedRow, u8 fixedCol);
typedef void (*PickZoneCanceller)(void);
typedef u8 (*PickZoneAiPicker)(u8 *outRow, u8 *outCol);

struct PickZoneState {
  PickZoneValidator validator;
  PickZoneResolver resolver;
  PickZoneCanceller canceller;
  PickZoneAiPicker aiPicker;
};

extern struct PickZoneState gPickZoneState;
// Set when targeting is (re-)entered; see Duel_HandlePickZoneA.
extern u8 gPickZoneReentered;

// Register targeting callbacks.
void Duel_SetupPickZone(PickZoneValidator validator,
                        PickZoneResolver resolver,
                        PickZoneCanceller canceller,
                        PickZoneAiPicker aiPicker);

// Enter targeting mode (finds first valid target, sets cursor).
// Requires gDuelCursor.destY/destX set to origin zone.
// Call AFTER Duel_SetupPickZone.
void Duel_EnterPickZoneTargeting(void);

// Like Duel_EnterPickZoneTargeting but scrolls from fromFixedRow (use PLAYER_HAND
// after Duel_DiscardFromHand — hand selection leaves the field BG on the hand row).
void Duel_EnterPickZoneTargetingFromRow(u8 fromFixedRow);

// Handle A-button press during DUEL_CURSOR_PICK_ZONE.
void Duel_HandlePickZoneA(void);

// Handle B-button press during DUEL_CURSOR_PICK_ZONE.
void Duel_HandlePickZoneB(void);

// Resolve effect for AI (uses registered callbacks).
void Duel_ResolvePickZoneForAi(void);

// Block until PickZone targeting finishes (player end-of-turn effects).
void Duel_RunPickZoneInputLoop(void);

void Duel_ClearPickZone(void);

void Sorl_MarkActivatedThisTurn(void);
void Sorl_TryDecrementAfterTurnEnd(void);

u8 Duel_ZoneCannotChangeBattlePosition(const struct DuelCard *zone);
/* Sets a monster's battle position (defending TRUE = Defense Position), marks it face-up and notifies the field.
 * The caller checks the zone (a monster, face-up for effects). Used by the skeleton position op and the
 * monster menu's effects, so the graphics and the field events are the same. */
void Duel_SetMonsterBattlePosition(struct DuelCard *zone, u8 defending);

#endif // GUARD_DUEL_HELPERS_H
