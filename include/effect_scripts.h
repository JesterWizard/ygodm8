#ifndef GUARD_EFFECT_SCRIPTS_H
#define GUARD_EFFECT_SCRIPTS_H

#include "global.h"
#include "effect_system.h"

/* Phase 4: ordered op-sequence scripts (2A C tables).
 * See documentation/effect-data-system.md.
 */

enum EffectScriptStepOp {
  EFFECT_SCRIPT_END = 0,
  EFFECT_SCRIPT_SHOW_TEXT,
  EFFECT_SCRIPT_DRAW,
  EFFECT_SCRIPT_CHANGE_LP,
  EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_ROW,
  EFFECT_SCRIPT_DESTROY_ACTIVATING_SPELL,
  EFFECT_SCRIPT_OPT_REQUIRE,
  EFFECT_SCRIPT_OPT_MARK,
  /* a0 = EffectCondId; fail closed if no match on field. */
  EFFECT_SCRIPT_REQUIRE_COND,
  /* a0 = EffectCondId; destroy first match (AI / no-pick targeting). */
  EFFECT_SCRIPT_DESTROY_FIRST_BY_COND,
  /* s0 = burn damage (positive). Own-trap path via Duel_TryResolveBurnSpellThroughTraps. */
  EFFECT_SCRIPT_BURN_THROUGH_TRAPS,
  /* s0 = heal amount (positive). Own-trap path via Duel_TryResolveHealSpellThroughTraps. */
  EFFECT_SCRIPT_HEAL_THROUGH_TRAPS,
  /* Raigeki-style: trap gate, wipe inactive monster row, text, destroy self. */
  EFFECT_SCRIPT_DESTROY_INACTIVE_MONSTERS_THROUGH_TRAPS,
  /* a0 = duelist, s0 = cardId symbol, a2 = updateGfx. */
  EFFECT_SCRIPT_SEARCH_DECK_BY_ID,
  /* a0 = turnRow, a1 = monster type, a2 = updateGfx. */
  EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_OF_TYPE,
  /* a0 = turnRow, a1 = graveyardDuelist, a2 = updateGfx. */
  EFFECT_SCRIPT_DESTROY_ALL_IN_TURN_ROW,
  /* s0 = amount. Opp loses / you gain LP (Goblin Thief). */
  EFFECT_SCRIPT_STEAL_LP_THROUGH_TRAPS,
  /* s0 = opponent heal. Draw 1 + give opp LP (Upstart Goblin). */
  EFFECT_SCRIPT_UPSTART_THROUGH_TRAPS,
  /* s0 = heal both duelists (Rain of Mercy). */
  EFFECT_SCRIPT_BOTH_PLAYERS_HEAL_THROUGH_TRAPS,
  /* a0 = duelist, a2 = updateGfx. Skip gods (Final Destiny). */
  EFFECT_SCRIPT_DESTROY_ALL_HAND_EXCEPT_GODS,
  /* a0 = turnRow, s0 = min final ATK, a2 = updateGfx (Crush Card). */
  EFFECT_SCRIPT_DESTROY_MONSTERS_FINAL_ATK_GTE,
  /* a0 = turnRow, a2 = updateGfx (Beckon to Darkness). */
  EFFECT_SCRIPT_DESTROY_HIGHEST_ATK_IN_ROW,
  /* s0 = LP per opp hand card (Restructer Revolution). */
  EFFECT_SCRIPT_BURN_PER_OPP_HAND_CARD,
  /* a0 = turnRow — set isFaceUp on occupied monster zones. */
  EFFECT_SCRIPT_FACE_UP_MONSTERS_IN_ROW,
  /* a0 = duelist — set isFaceUp on hand cards. */
  EFFECT_SCRIPT_FACE_UP_HAND,
  /* a0 = turnRow, a1 = times to DecrementPermStage. */
  EFFECT_SCRIPT_DECREMENT_PERM_STAGE_ROW,
  /* a0 = turnRow — ResetPermStage when PermStage < 0. */
  EFFECT_SCRIPT_RESET_NEGATIVE_PERM_STAGE_ROW,
  /* Stop Defense body (no args). */
  EFFECT_SCRIPT_APPLY_STOP_DEFENSE,
  /* Place activating spell face-up continuous (Duel_ActivateContinuousZone).
   * a0: 0=leave unk4/stage, 1=set unk4=a1, 2=ResetPermStage. */
  EFFECT_SCRIPT_ACTIVATE_CONTINUOUS_ZONE,
  /* Mill own deck until remaining size matches opponent (That Grass). */
  EFFECT_SCRIPT_MILL_DECK_DIFFERENCE_TO_OPP,
  /* Thunder Crash: trap gate, wipe active monsters, burn s0 LP per destroyed. */
  EFFECT_SCRIPT_DESTROY_ACTIVE_MONSTERS_BURN_PER_THROUGH_TRAPS,
  /* Skeleton ops (effect_skeleton.h): a0 = EffectWho, targets relative to run->controller.
   * SK_DRAW: a2 = count. SK_CHANGE_LP: s0 = delta. SK_MILL / SK_DISCARD: a2 = count. */
  EFFECT_SCRIPT_SK_DRAW,
  EFFECT_SCRIPT_SK_CHANGE_LP,
  EFFECT_SCRIPT_SK_MILL,
  EFFECT_SCRIPT_SK_DISCARD,
  /* a1 = EffectZone (MONSTERS / SPELL_TRAP / FIELD), a2 = count or EFFECT_COUNT_ALL. */
  EFFECT_SCRIPT_SK_DESTROY,
  /* MONSTERS only; a2 = count or EFFECT_COUNT_ALL. */
  EFFECT_SCRIPT_SK_RETURN_TO_HAND,
  /* a1 = EffectZone (MONSTERS / SPELL_TRAP / FIELD / GRAVEYARD), a2 = count or ALL. */
  EFFECT_SCRIPT_SK_BANISH,
  /* Controller's deck to hand; a2 = count. */
  EFFECT_SCRIPT_SK_SEARCH,
  /* Controller's graveyard to hand; a2 = count. */
  EFFECT_SCRIPT_SK_ADD_FROM_GY,
  /* a1 = EffectZone (HAND / DECK / GRAVEYARD) the card comes from; a2 = count. Controller side. */
  EFFECT_SCRIPT_SK_SPECIAL_SUMMON,
  /* a0 = who, a1 = 0 perm / 1 temp / 2 this card perm / 3 this card temp,
   * a2 = count or ALL, s0 = stages (+/-). */
  EFFECT_SCRIPT_SK_STAGE,
  /* a0 = who to count, a1 = EffectZone to count (MONSTERS..GRAVEYARD),
   * s0 = temp stages gained by this card per matching card counted. */
  EFFECT_SCRIPT_SK_STAGE_PER_COUNT,
  /* a0 = who. Records each monster zone of who that matches the filter (fixed row, column, card id)
   * in gEffectDelayedDestroyIds; EffectSkeleton_RunDelayedDestroys destroys the ones still holding
   * that card at the end phase. Never blocks an activation. */
  EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE,
  /* Owning card (run->source) only. a2 = count, a1 = max counters (0 = no max, 1..127), s0 = perm stages
   * per counter actually added. Never blocks. Counters live in effect_counters.c (effect_skeleton.h). */
  EFFECT_SCRIPT_SK_ADD_COUNTER,
  /* Owning card (run->source) only. a2 = count (the gate needs at least that many), s0 = perm stages
   * removed per counter removed. */
  EFFECT_SCRIPT_SK_REMOVE_COUNTER,
  /* Target-bound rule (SK_BIND): a0 = who, a1 = EFFECT_STEP_PICK (the human picks, else automatic), a2 =
   * EFFECT_BIND_DESTROY_SELF or 0, s0 = index of the EFFECT_RULE_* mask (sEffectStepRuleMasks), filter. Binds one monster to the owning spell (run->source).
   * With no binding (cancelled or no target) the owning spell is destroyed. Only in an ACTIVATE SPELL entry with
   * stays_on_field. Records via EffectBind_Record (effect_bind.c). */
  EFFECT_SCRIPT_SK_BIND,
  /* No args. Destroy the spell / trap that resolved (run->source) via Duel_DestroyZone.
   * Appended by the generator to ACTIVATE SPELL / TRAP trigger entries (not stays_on_field). */
  EFFECT_SCRIPT_SK_DESTROY_SELF,
  /* No args. Marks the Trap as the one that negates the declared attack. Only in TRAP_ON_ATTACK trigger entries.
   * The attack is cancelled by its caller when the attack window opens (effect_trap_window.h), so the op itself
   * does nothing. Kept before SK_NEGATE so SK_NEGATE stays the last op (the skeleton range check). */
  EFFECT_SCRIPT_SK_NEGATE_ATTACK,
  /* Cost: tribute one monster the controller controls (a0 = EFFECT_WHO_SELF, a1 = EFFECT_STEP_PICK or 0, a2 = 1,
   * filter). Sent to the graveyard, not destroyed. The gate needs a matching monster. */
  EFFECT_SCRIPT_SK_TRIBUTE,
  /* No args. Sends the owning card (run->source) from the field to its controller's graveyard, without the destroy
   * events (ON_DESTROY). The gate needs the owning card on the field. */
  EFFECT_SCRIPT_SK_SEND_SELF_TO_GY,
  /* Gate only; does nothing at resolve. a0 = who (EFFECT_WHO_SELF / OPP; BOTH with CARD_ON_FIELD only), a1 = EFFECT_REQ_* (effect_skeleton.h),
   * s0 = the value (a card id for EFFECT_REQ_CARD_ON_FIELD). One C step per condition; the gate AND-s them. */
  EFFECT_SCRIPT_SK_REQUIRE,
  /* Changes the battle position of face-up field monsters of who (a0), up to a2 per duelist (EFFECT_COUNT_ALL = every
   * one). a1 = EFFECT_POS_* (effect_skeleton.h); a1 | EFFECT_STEP_PICK lets the human pick one with the cursor. Gods are
   * skipped; a monster already in the asked position is not a target. Allowed in PERMANENT entries (TOGGLE is not). */
  EFFECT_SCRIPT_SK_CHANGE_POSITION,
  /* Summons a2 (1..5) copies of the token card s0 to the monster row of who (a0 = SELF or OPP) in the position a1
   * (EFFECT_POS_ATTACK / DEFENSE). Stops when the row runs out of zones. Not allowed in PERMANENT entries. */
  EFFECT_SCRIPT_SK_TOKEN,
  /* No args. EffectEvent_RequestActivationNegate(). Only in ON_OPP_ACTIVATE trigger entries. */
  EFFECT_SCRIPT_SK_NEGATE,
  /* Doubles or halves the final ATK of face-up monsters (a1 = EFFECT_ATK_*, a2 = count). ATTACKER form: the attacker, once per
   * source (effect_atk_scale.c). Lasts while the monster stays (ATTACKER: while the source stays too). */
  EFFECT_SCRIPT_SK_ATK_SCALE,
  /* Coin toss: a1 + 1 steps after it run on heads and a0 steps run on tails (the heads steps are skipped on tails). Tails 0
   * and heads 1 is the old one-step coin. effect_scripts.c (EffectScript_RunAsCancellable) and the gate in effect_skeleton_triggers.c. */
  EFFECT_SCRIPT_SK_COIN,
  /* Puts cards from a duelist's hand on top of that duelist's Deck, then shuffles it (a0 = who, a2 = count, filter; zone HAND
   * only). Automatic choice, the first matching card by column. effect_skeleton_ops.c. */
  EFFECT_SCRIPT_SK_RETURN_TO_DECK,
  /* LP change per counted card: a0 = who (SELF / OPP, whose LP changes), a1 = zone (EFFECT_ZONE_*), a2 = count_who (EFFECT_WHO_*,
   * whose cards are counted), s0 = each (signed LP per card), filter. Zero counted is NO_TARGET. Gate: a row fires only with
   * at least one counted card. effect_skeleton_ops.c. Appended last: never insert it before another op. */
  EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT,
  /* Fusion Summon from the materials in a1 (EFFECT_FUSION_FROM_* mask: HAND, FIELD, GRAVEYARD), s0 = EFFECT_FUSION_SEND (sent to
   * the GY) or EFFECT_FUSION_BANISH, filter on the Fusion result. Only in an ACTIVATE SPELL entry (no stays_on_field).
   * effect_skeleton_fusion.c. Appended last: never insert it before another op. */
  EFFECT_SCRIPT_SK_FUSION_SUMMON,
  /* Equip Spell (ACTIVATE SPELL, stays_on_field, the only step): a0 = who (the monster's owner), a1 = EFFECT_STEP_PICK or 0,
   * a2 = stat stages (0..5), s0 = index of the EFFECT_RULE_* mask (sEffectStepRuleMasks) the monster has while equipped, filter on the target monster.
   * effect_skeleton_equip.c. B2 appends SK_EQUIP after SK_FUSION_SUMMON: never insert it before another op. */
  EFFECT_SCRIPT_SK_EQUIP,
  /* Skip the next Draw Phase(s) of a duelist: a0 = who (SELF or OPP, the controller's side), a2 = count (1..3).
   * Adds a2 to the duelist's counter (EffectSkipDraw_Add, effect_skip_draw.c). No target; not written in the AI batch sim.
   * effect_skeleton_ops.c. Appended after SK_EQUIP: never insert it before another op. */
  EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE,
  /* Take control of opponent monsters (a0 = EFFECT_WHO_OPP, a1 = EFFECT_STEP_PICK or 0, a2 = count 1..254 or EFFECT_COUNT_ALL,
   * s0 = EFFECT_TAKE_PERMANENT or EFFECT_TAKE_END_OF_TURN, filter). Targets face-up switchable monsters (not gods, not
   * IsImmuneToControlSwitch). Runs in effect_skeleton_ops.c; the End Phase return is effect_skeleton_control.c. Appended after
   * SK_SKIP_DRAW_PHASE: never insert it before another op. */
  EFFECT_SCRIPT_SK_TAKE_CONTROL,
  /* Swap control of one monster of the controller with one monster of the other duelist. s0 = EFFECT_SWAP_SELF (the owning
   * card) or EFFECT_SWAP_PICK (the human picks one of the controller's face-up monsters); a0 = EFFECT_WHO_OPP, a1 =
   * EFFECT_STEP_PICK (the human picks the opponent's monster, else automatic), filter on that monster. Runs in
   * effect_skeleton_ops.c through Duel_SwapControlZones. Appended after SK_TAKE_CONTROL. */
  EFFECT_SCRIPT_SK_SWAP_CONTROL,
  /* Cost of a GY_IGNITION entry: banish the owning card from its own Graveyard (run->gyFixed / run->gyIndex, the position the
   * guard found). No arguments. Fails (no target) when the card is no longer there or Necrovalley / Gravekeeper's Inscription
   * blocks the banish. Runs in effect_skeleton_ops.c (Duel_BanishGraveyardAtFixed). Appended after SK_SWAP_CONTROL. */
  EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY,
  /* Changes the ATK and/or DEF of face-up monsters by a signed amount (layout: effect_skeleton.h, SK_STAT_DELTA). SCAN
   * (PERMANENT entries) is re-applied by every permanent scan; LASTING stays on the monster's cell until it leaves the field.
   * Runs in effect_skeleton_ops.c (StatDeltaOp), stores in effect_stat_delta.c. Appended after SK_BANISH_SELF_FROM_GY. */
  EFFECT_SCRIPT_SK_STAT_DELTA,
  /* Copies or swaps the original ATK / DEF of monsters (layout and modes: effect_skeleton.h, SK_STAT_COPY). Runs in
   * effect_skeleton_ops.c (StatCopyOp) and stores in effect_stat_delta.c. Appended after SK_STAT_DELTA: never insert it before. */
  EFFECT_SCRIPT_SK_STAT_COPY,
  /* Grants one extra Normal Summon or Set this turn to its controller (the Double Summon mechanism, code_803F02C_hooks.c
   * EnableDoubleSummonForTurn). No arguments. Runs in effect_skeleton_ops.c. Appended after SK_STAT_COPY. */
  EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON,
  /* Cost of a HAND_IGNITION entry (the card activates from its owner's hand): discard the owning card from the hand to the
   * Graveyard (run->source, the hand zone the guard found). No arguments; the first step, at most one. Runs in
   * effect_skeleton_ops.c (DiscardSelfFromHand), through the discard path (EFFECT_EVENT_SENT_BY_EFFECT). Appended after
   * SK_EXTRA_NORMAL_SUMMON: never insert it before. */
  EFFECT_SCRIPT_SK_DISCARD_SELF,
  /* No arguments (PG18, Negate Attack): ends the Battle Phase of the turn duelist for the rest of the turn (effect_battle_phase.c);
   * no attack declaration by that duelist is allowed after it. Its gate always passes. Appended after SK_DISCARD_SELF. */
  EFFECT_SCRIPT_SK_END_BATTLE_PHASE,
  /* a2 = turns (1..255; the activation turn is the 1st): starts a countdown for the controller, who wins the Duel when it ends
   * (effect_countdown.c). Only in an ACTIVATE SPELL entry (PG18, Final Countdown). Appended after SK_END_BATTLE_PHASE. */
  EFFECT_SCRIPT_SK_WIN_COUNTDOWN,
  /* PG20 (Dust Tornado): a Set from the controller's hand to an empty Spell & Trap zone, filter the card matched. The human
   * picks the card (a cancel declines the Set); the AI sets the first matching card by column. Only in an ACTIVATE entry
   * (SK_SET_FROM_HAND, effect_skeleton_hand.c). Appended after SK_WIN_COUNTDOWN: never insert it before. */
  EFFECT_SCRIPT_SK_SET_FROM_HAND,
  /* PG20 (Exchange): both hands are revealed; the controller takes one card of the opponent's hand and the opponent takes one
   * of the controller's, both moved at once (effect_skeleton_hand.c). No arguments. Appended after SK_SET_FROM_HAND. */
  EFFECT_SCRIPT_SK_HAND_EXCHANGE,
  /* PG20 (Painful Choice): a2 = 5 cards. The controller picks a2 Deck cards (the Deck menu; the AI takes its best), the opponent
   * picks one of them (the picker menu, or the AI its worst), that one goes to the controller's hand and the rest to the
   * Graveyard (effect_skeleton_deck_pick.c). Appended after SK_HAND_EXCHANGE. */
  EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK,
  /* PG21 (Graceful Dice): rolls one six-sided die into the run (EffectRunCtx.die, 1..6) and announces it. No arguments. Its
   * result is read by a DIE amount (from DIE) of SK_STAT_DELTA and SK_CHANGE_LP. effect_skeleton_dice.c. Appended after
   * SK_DECK_SELECT_OPP_PICK: never insert it before another op. */
  EFFECT_SCRIPT_SK_ROLL_DIE,
  /* PG21 (Dice Jar): the dice contest. Both duelists roll (reroll ties); the loser takes the winner's roll x 500, or 6000 on a
   * 6. No arguments. effect_skeleton_dice.c. Appended after SK_ROLL_DIE. */
  EFFECT_SCRIPT_SK_DICE_DUEL,
  /* PG21 (Sasuke Samurai #2): locks the rules in s0 (an EffectStep_RuleMask index, NO_SPELLS / NO_TRAPS) for both duelists until the
   * turn boundary (effect_timed_locks.c). Appended after SK_DICE_DUEL. */
  EFFECT_SCRIPT_SK_TIMED_LOCK,
  /* PG25 (Magical Merchant, Monster Gate): excavates the top of the controller's Deck until a card matches the filter; the match goes
   * to the hand (a1 = EFFECT_EXCAVATE_HAND) or is Special Summoned (EFFECT_EXCAVATE_SUMMON), the cards above it to the GY.
   * effect_skeleton_ops.c (ExcavateUntilOp). Appended after SK_TIMED_LOCK: never insert it before another op. */
  EFFECT_SCRIPT_SK_EXCAVATE_UNTIL,
  /* PG26 (Self-Destruct Button): sets the LP of who to 0 (amount 0 only; both duelists for BOTH, controller first). Both are
   * changed even when the first one ends the Duel. effect_skeleton_ops.c (SetLpOp). Appended after SK_EXCAVATE_UNTIL. */
  EFFECT_SCRIPT_SK_SET_LP,
  /* PG28 (Reasoning): the duelist named by who (OPP only) declares a Level from 1 to 12 and the run keeps it (EffectRunCtx.declared).
   * The human declares with the Left / Right / A picker when it is the opponent of an activator and the text is shown; the AI, and
   * the human in a hidden text, get a random Level (effect_skeleton_declare.c). Appended after SK_SET_LP. */
  EFFECT_SCRIPT_SK_DECLARE_LEVEL,
  /* PG28 (Vampire Baby, ON_BATTLE_DESTROYS): remembers the battle-destroyed card (the event's card) for the controller's Battle Phase
   * end (effect_battle_phase.c, EffectBattlePhase_RememberKill). No keys; the row needs a target (the event card). Appended after
   * SK_DECLARE_LEVEL. */
  EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL,
  /* PG29 (An Owl of Luck, A Cat of Ill Omen, ON_FLIP): the controller picks a card matching the filter from its Deck and places it on
   * top of the Deck, or adds it to its hand with or_hand_if (effect_skeleton_deck_top.c). Appended after SK_NOTE_BATTLE_KILL. */
  EFFECT_SCRIPT_SK_DECK_TO_TOP,
  /* PG29 (Weapon Change, ON_STANDBY): the controller picks one of its Warrior or Machine monsters (a1 EFFECT_STEP_PICK) and its ATK
   * and DEF are switched until the End Phase of the opponent (the swap is per board cell, effect_atk_def_swap.c). Appended after
   * SK_DECK_TO_TOP. */
  EFFECT_SCRIPT_SK_SWAP_ATK_DEF,
  /* PG30 (Charm of Shabti, HAND_IGNITION): the controller's monsters that match the filter get the rule mask (s0, a RULE mask of
   * sEffectStepRuleMasks, CANNOT_BE_DESTROYED_BY_BATTLE) until the turn boundary (effect_timed_grants.c). Appended after SK_SWAP_ATK_DEF. */
  EFFECT_SCRIPT_SK_TIMED_GRANT,
  /* PG31 (Exchange of the Spirit, TRAP): each duelist's Graveyard becomes its Deck and its undrawn Deck cards become its Graveyard,
   * then the new Deck is shuffled (effect_skeleton_deck_gy.c). Appended after SK_TIMED_GRANT. */
  EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD,
  /* PG32 (Mask of Dispel, ACTIVATE, SPELL): pick one face-up Spell Card on either side (not this card) and mark it for the Spell
   * that runs the step (effect_mark_target.c). Appended after SK_SWAP_DECK_GRAVEYARD. */
  EFFECT_SCRIPT_SK_MARK_TARGET,
  /* PG32 (Ground Collapse, ACTIVATE, SPELL): two empty Main Monster Zones are picked (both sides may be asked) and locked for both
   * players while this Spell is face-up (effect_zone_lock.c). Appended after SK_MARK_TARGET. */
  EFFECT_SCRIPT_SK_LOCK_ZONES,
  /* PG33 (Cost Down, ACTIVATE, SPELL): the controller's monsters in hand get a Level reduction (a2) for the rest of the turn
   * (effect_hand_level_delta.c, LevelDeltaHandTurnOp). Appended after SK_LOCK_ZONES. */
  EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN,
  /* PG37 (Levia-Dragon - Daedalus, an IGNITION cost): send one face-up card the controller controls (a monster or Spell & Trap,
   * filter) to the Graveyard. Appended after SK_LEVEL_DELTA_HAND_TURN (effect_skeleton_ops.c SendFieldCardToGraveyard). */
  EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY,
  /* PG38 (Chaos Emperor Dragon - Envoy of the End, an IGNITION cost): sends every card in both hands and monster / Spell & Trap
   * zones to its owner's Graveyard, except the owning card and God cards (effect_skeleton_ops.c, SendAllToGraveyard). Appended after
   * SK_SEND_FIELD_CARD_TO_GY: never insert it before another op. */
  EFFECT_SCRIPT_SK_SEND_ALL_TO_GY,
  /* PG40 (De-Fusion, ACTIVATE SPELL): pick 1 Fusion Monster on either side and return it to its owner's Extra Deck (LAST CARD).
   * Appended after SK_SEND_ALL_TO_GY (effect_skeleton_fusion_return.c). */
  EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK,
  /* PG40 (De-Fusion, after SK_RETURN_TO_EXTRA_DECK): Special Summons the Fusion Materials recorded for the LAST CARD from the
   * controller's Graveyard, only when all of them are there (effect_skeleton_fusion_return.c). Appended after SK_RETURN_TO_EXTRA_DECK. */
  EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS,
  /* PG42 (Guardian Eatos, an IGNITION cost): sends one Equip Spell the controller controls that is equipped to this monster to the
   * Graveyard (effect_skeleton_ops.c SendLinkedEquipToGraveyard). Appended after SK_SPECIAL_SUMMON_MATERIALS. */
  EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY,
  /* PG42 (Deck Destruction Virus): the timed draw watch on the opponent (effect_timed_watch.c): a0 = who OPP, s0 = the turns, a2 = the
   * ATK at or below which a drawn monster goes to the Graveyard. Appended after SK_SEND_LINKED_EQUIP_TO_GY: never insert it before. */
  EFFECT_SCRIPT_SK_TIMED_WATCH,
  /* PG43 (Imperial Order, ON_STANDBY): the controller pays a0 = SELF's amount in s0 LP when its LP covers it, else the owning card is
   * destroyed (no prompt). effect_skeleton_ops.c (PayOrDestroySelfOp). Appended after SK_TIMED_WATCH: never insert it before. */
  EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,
  /* PG44 (Pandemonium, ACTIVATE): the Field Spell revert after the other Field Spells are destroyed (the legacy
   * ResetActiveFieldTerrain): the field goes back to the Arena (effect_skeleton_ops.c, RevertFieldOp). Appended after
   * SK_PAY_OR_DESTROY_SELF: never insert it before. */
  EFFECT_SCRIPT_SK_REVERT_FIELD,
  /* PG44 (Double Spell, ACTIVATE): the controller picks a Spell in the opponent's Graveyard, it is placed in this Spell zone and its
   * effect is run as if the controller used it (effect_copy_spell.c, EffectSkeleton_CopySpellFromOppGy). Appended after SK_REVERT_FIELD. */
  EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,
  /* GB1 (Gladiator Beast tag-out): shuffles the owning monster into its owner's Deck (PutCardOnTopOfDeck, the legacy ReturnCardToDeckTop
   * and shuffle). Appended after SK_COPY_SPELL_FROM_OPP_GY. */
  EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,
  /* B3 (Thunder End Dragon, IGNITION cost): detach one Xyz Material from the owning monster to its Graveyard (xyz_duel.c).
   * Appended after SK_RETURN_SELF_TO_DECK: never insert it before. */
  EFFECT_SCRIPT_SK_DETACH_MATERIAL,
  /* B3 (Snake Rain): the controller picks count (exact) matching cards of its Deck and sends them to its Graveyard
   * (effect_skeleton_ops.c SendFromDeck). Appended after SK_DETACH_MATERIAL. */
  EFFECT_SCRIPT_SK_SEND_FROM_DECK,
  /* INF5 (Set from the Deck): the controller picks one Spell or Trap of its undrawn Deck that matches the filter and Sets it
   * face-down in an empty backrow zone (effect_skeleton_ops.c SetFromDeck). Appended after SK_SEND_FROM_DECK: never insert it before. */
  EFFECT_SCRIPT_SK_SET_FROM_DECK,
  /* INF12 (Poison of the Old Man): the controller picks one of two branches. The first branch is a1 + 1 steps after it, the
   * second branch a0 steps after the first (the steps of the branch not picked are skipped, as SK_COIN). a2 = the branch the
   * AI takes (1 or 2). The human is asked with the two-option prompt (effect_optional.c, EffectChoice_PickBranch). Only in an
   * ACTIVATE SPELL entry. Runs in effect_scripts.c; the gate is in effect_skeleton_triggers.c. Appended after SK_SET_FROM_DECK. */
  EFFECT_SCRIPT_SK_CHOICE,
  /* INF17 (Ace of Sword): pick a face-up monster that Spells may target and record it as LAST CARD (its final ATK), no action. Appended
   * after SK_CHOICE. DT4 (Blowback Dragon): a1 = EFFECT_ZONE_FIELD (with EFFECT_STEP_PICK) picks any card of who, monster or Spell/Trap,
   * face-up or not, and records it as LAST CARD with its zone; a1 = EFFECT_ZONE_MONSTERS (the default) keeps the INF17 pick. */
  EFFECT_SCRIPT_SK_SELECT,
  /* DT9 (Cyber Kirin, an IGNITION cost after SK_TRIBUTE this_card): the controller takes no effect damage for the rest of the turn
   * (effect_no_effect_damage.c, NoEffectDamageThisTurnOp). Appended after SK_SELECT: never insert it before another op. */
  EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN
};

/* card.h enum ordinals remapped by card_enums.h for FISH/REPTILE — use for wipes. */
#define EFFECT_TYPE_FISH_VANILLA 13


/* Metadata categories for Phase 5 AI (stable tags; sparse for now). */
enum EffectMetaCategory {
  EFFECT_META_NONE = 0,
  EFFECT_META_DRAW,
  EFFECT_META_DESTROY,
  EFFECT_META_BURN,
  EFFECT_META_SEARCH,
  EFFECT_META_HEAL
};

struct EffectScriptStep {
  u8 op;
  u8 a0; /* duelist / turnRow / unused */
  u8 a1; /* count / updateGfx high uses */
  u8 a2; /* updateGfx */
  s32 s0; /* LP delta; also the token id (u16 cast); SK_BIND / SK_EQUIP: index of the RULE mask in sEffectStepRuleMasks */
  u16 filter; /* index into sEffectFilters; 0 = match anything (skeleton ops only) */
  /* INF3: SK_STAT_DELTA "per" (SCAN): the filter index the counted cards match ("per": {"filter"}); 0 = match anything.
   * Trailing so the rows without it stay valid (zero). The generator writes it only for a per row with a filter or exclude_self. */
  u16 perFilter;
};

struct EffectScriptMeta {
  u8 category;
  u8 timing; /* reserved */
  u8 flags; /* reserved */
};

struct EffectScript {
  u16 cardId;
  u8 kind;
  u8 stepCount;
  const struct EffectScriptStep *steps;
  struct EffectScriptMeta meta;
  u8 (*canActivate)(void);
  void (*afterSteps)(void);
  /* Trigger rows with "event_filter" (TRAP_ON_CARD_SENT_TO_GY): the filter index that the event's card must match. 0 = any. */
  u16 eventFilter;
  /* Index into sEffectWhileConds (effect_registry.inc): the row runs only while it holds (Effect_WhileHolds). 0 = always. */
  u8 whileCond;
  /* ON_SUMMON / ON_OPP_SUMMON "summon_mode": the EFFECT_SUMMON_* bits the event's ev.flags must hold (any one of them).
   * 0 = any summon. ON_SENT_TO_GY reuses the byte for its "from" bits (EFFECT_EVENT_SENT_FROM_MASK) and "cause" bits
   * (EFFECT_EVENT_SENT_BY_MASK): each group present must hold one of its bits in ev.flags.
   * ON_SUMMON only, with "tributes": the exact tribute count (1..3) in 0xC0 (EFFECT_SUMMON_TRIBUTES_MASK). The row's
   * eventFilter then holds "tributed_filter" (one recorded tributed card must match it). */
  u8 summonMode;
};

const struct EffectScript *EffectScript_Find(u16 cardId, u8 kind);
const struct EffectScript *EffectScript_FindAny(u16 cardId);
/* Row at sEffectScripts[index], or NULL if index is out of range. */
const struct EffectScript *EffectScript_GetByIndex(u16 index);
u8 EffectScript_Run(const struct EffectScript *script);
/* Same as EffectScript_Run, with targets resolved relative to run->controller. */
struct EffectRunCtx;
u8 EffectScript_RunAs(const struct EffectScript *script, const struct EffectRunCtx *run);
/* As EffectScript_RunAs. *outCancelled (may be NULL) is TRUE when an ACTIVATED script stopped on a cancelled pick. */
u8 EffectScript_RunAsCancellable(const struct EffectScript *script, const struct EffectRunCtx *run,
                                 u8 *outCancelled);

/* Phase 5: category for AI/UI. Script table first; else sparse legacy map. */
u8 EffectMeta_GetCategory(u16 cardId);
u8 EffectMeta_HasConvertedScript(u16 cardId);

#endif /* GUARD_EFFECT_SCRIPTS_H */
