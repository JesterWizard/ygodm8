#ifndef GUARD_EFFECT_EVENTS_H
#define GUARD_EFFECT_EVENTS_H

#include "global.h"

/* Effect event bus + generic OPT (Phase 3+).
 * See documentation/effect-data-system.md.
 */

enum EffectEventId {
  EFFECT_EVENT_ON_SUMMON = 0,
  EFFECT_EVENT_ON_DESTROY,
  EFFECT_EVENT_ON_BATTLE_DESTROY,
  EFFECT_EVENT_ON_DAMAGE_CALC,
  EFFECT_EVENT_ON_TURN_STANDBY,
  EFFECT_EVENT_ON_LEAVE_FIELD,
  /* Monster row composition changed (NotifyFixedMonsterRowChanged). */
  EFFECT_EVENT_ON_FIELD_CHANGE,
  /* Life Points changed: controller = who gained/lost; param = |delta| (clamped u16). */
  EFFECT_EVENT_ON_LP_GAIN,
  EFFECT_EVENT_ON_LP_LOSS,
  /* Spell/trap/monster effect about to resolve (lightweight chain surface). */
  EFFECT_EVENT_ON_CARD_ACTIVATE,
  /* Battle damage was dealt (CheckGraveyardAndLoserFlags, battle_damage_hooks.c), once per duelist who lost LP:
   * controller = the damaged duelist (fixed); param = the damage (clamped u16); cardId / zone = the monster that
   * dealt it. flags: EFFECT_EVENT_BATTLE_DIRECT when the damaged side had no monster. Not emitted in the AI sim. */
  EFFECT_EVENT_ON_BATTLE_DAMAGE,
  /* A battle destroyed a monster and the other side's monster survived: controller = the battle winner's duelist
   * (fixed); cardId / zone = the winner. Not emitted when both monsters were destroyed. */
  EFFECT_EVENT_ON_BATTLE_DESTROYS,
  /* A card was sent to the Graveyard (EffectEvent_EmitSentToGraveyard, from ClearZone; EffectEvent_EmitSentToGraveyardId for a
   * Deck mill): controller = the card's owner (fixed); cardId = the card; zone = the card's zone (still holding it) or NULL for
   * a mill; fixedRow / col = its fixed zone (none for a mill). ev.flags: EFFECT_EVENT_SENT_FROM_* (where it was) and
   * EFFECT_EVENT_SENT_BY_* (why, when known). Not for a copy to or from a hand slot, a banish, a return to the Deck or hand, or a
   * move (those clear their zone with EffectEvent_ClearZoneNoSend). Not emitted in the AI simulation. */
  EFFECT_EVENT_ON_SENT_TO_GY,
  /* An attack was declared (the attack flow, after the attack window): cardId / zone / fixedRow / col = the attack target
   * (the defender; cardId CARD_NONE and zone NULL for a direct attack); controller = the defender's duelist (fixed). The
   * attacker is the attack window's origin (gTrapEffectData). Not emitted in the AI simulation. */
  EFFECT_EVENT_ON_ATTACK_DECLARED,
  /* A monster was attacked: cardId / zone / fixedRow / col = the defender (this monster); controller = its duelist (fixed).
   * Emitted twice per attack: before the battle (flags 0) and after it (flags EFFECT_EVENT_ATTACK_AFTER_DAMAGE). */
  EFFECT_EVENT_ON_ATTACKED,
  /* A face-down (Set) monster was turned face-up: cardId / zone / fixedRow / col = the monster; controller = its duelist (fixed).
   * Emitted once per flip, after the flip (EffectEvent_EmitFlipped). Not in the AI simulation. */
  EFFECT_EVENT_ON_FLIP,
  /* A player drew cards: one event per draw action, after the cards reached the hand (EffectEvent_EmitDraw). Emitted by
   * Duel_DrawCards / Duel_DrawCardsUntilHandSize, the Draw Phase draw (duel_main_hooks.c) and Tethys (tethys_goddess_of_light.c).
   * controller = the drawing duelist (fixed); param = cards drawn; cardId CARD_NONE, zone NULL. flags: EFFECT_EVENT_DRAW_IN_DRAW_PHASE.
   * Not emitted in the AI simulation. */
  EFFECT_EVENT_ON_DRAW,
  /* A card was added from the controller's Deck to its hand by a card effect (EffectEvent_EmitAddedFromDeck, from
   * Duel_AddDeckCardToHand: a search, SK_SEARCH, or a legacy add; a normal draw is ON_DRAW, not this): controller = the
   * duelist whose Deck it came from (fixed); cardId = the card (now in the hand); zone NULL; param 0. Not in the AI simulation.
   * Appended after ON_DRAW: never insert it before another event. */
  EFFECT_EVENT_ON_ADDED_FROM_DECK,
  /* A monster that was in a battle (monster against monster, ids 1, 2 and 5) and is still on the field after damage
   * calculation (PG23, battle_damage_hooks.c EmitBattledEvents). One event per surviving participant: cardId / zone / fixedRow /
   * col = the OTHER monster (the event card; zone NULL when the battle destroyed it), controller = its fixed duelist,
   * param = its battle ATK, partnerRow / partnerCol = the surviving monster (the owner of the row). flags: the
   * EFFECT_EVENT_BATTLED_* bits. Not emitted in the AI simulation. Appended after ON_ADDED_FROM_DECK: never insert it before. */
  EFFECT_EVENT_ON_BATTLED,
  /* PG28 (Vampire Baby): the turn duelist's Battle Phase ended, i.e. its turn's main and battle loop returned (duel_main_hooks.c).
   * controller = the turn duelist (fixed); cardId CARD_NONE, zone NULL. Not emitted in the AI simulation. Appended after ON_BATTLED:
   * never insert it before another event. */
  EFFECT_EVENT_ON_END_OF_BATTLE_PHASE,
  /* PG30 (Morale Boost): an Equip Spell was registered on its monster (RegisterDynamicEquip, dynamic_equip.c; the skeleton SK_EQUIP and
   * the legacy equips both reach it): controller = the Spell's controller (fixed); cardId = the Spell; zone = its Spell zone. Emitted
   * for a Trap that equips too (Tyrant Wing); the trigger's guard takes Spells only. Appended after ON_END_OF_BATTLE_PHASE. */
  EFFECT_EVENT_ON_EQUIP,
  /* PG30: an Equip Spell left its monster (DiscardDynamicEquipLink, OnDynamicEquipZoneAboutToClear): same payload as ON_EQUIP. */
  EFFECT_EVENT_ON_EQUIP_LEAVE,
  /* PG42 (Forced Requisition): cards were discarded from a hand by one action (a card effect, a cost, or the End Phase hand
   * limit): controller = the discarding duelist (fixed); param = the number discarded by that action (1..255). cardId CARD_NONE,
   * zone NULL. Emitted once per action (EffectEvent_EmitDiscard), not per card. Not in the AI simulation. Appended after
   * ON_EQUIP_LEAVE: never insert it before another event. */
  EFFECT_EVENT_ON_DISCARD,
  EFFECT_EVENT_COUNT
};

/* EFFECT_EVENT_ON_CARD_ACTIVATE flags */
#define EFFECT_EVENT_ACTIVATE_SPELL 0x01
#define EFFECT_EVENT_ACTIVATE_TRAP 0x02
#define EFFECT_EVENT_ACTIVATE_MONSTER 0x04

/* EFFECT_EVENT_ON_BATTLE_DAMAGE flags: the damaged duelist had no monster (the damage was direct). */
#define EFFECT_EVENT_BATTLE_DIRECT 0x01
/* EFFECT_EVENT_ON_ATTACKED flags: the event is emitted after the battle (damage calculation done). */
#define EFFECT_EVENT_ATTACK_AFTER_DAMAGE 0x02
/* EFFECT_EVENT_ON_SENT_TO_GY flags. FROM: the zone the card left (a mill is FROM_DECK). BY: the cause, when the sender knows it
 * (EffectEvent_SetSentToGyCause); a send with neither bit has no known cause. A row's "from" and "cause" keys (ON_SENT_TO_GY)
 * are these bits in the row's summonMode byte: from in the low three bits, cause in 0x30 (tools/generate_effect_scripts.py). */
#define EFFECT_EVENT_SENT_FROM_FIELD 0x01
#define EFFECT_EVENT_SENT_FROM_HAND  0x02
#define EFFECT_EVENT_SENT_FROM_DECK  0x04
#define EFFECT_EVENT_SENT_BY_BATTLE  0x10
#define EFFECT_EVENT_SENT_BY_EFFECT  0x20
/* INF10: a destruction (Duel_DestroyZone, or a battle destroy as well as EFFECT_EVENT_SENT_BY_BATTLE). Set with the cause bits by the
 * destroying sender only: a tribute, a discard or a cost is BY_EFFECT alone, so it does not carry this bit. */
#define EFFECT_EVENT_SENT_BY_DESTROY 0x08
#define EFFECT_EVENT_SENT_FROM_MASK  0x07
/* PG30: summonMode bit of a TRAP_ON_CARD_SENT_TO_GY row with "to_opp_gy": true (the send went to the GY of the copy's opponent). */
#define EFFECT_EVENT_SENT_TO_OPP_GY_ROW 0x40
/* INF10: summonMode bits of a TRAP_ON_CARD_SENT_TO_GY row. OWN_GY (own_gy true): the sent card was the copy's controller's own card
 * (the copies are read on that duelist's backrow). DESTROYED (cause "DESTROYED"): the send carries EFFECT_EVENT_SENT_BY_DESTROY. */
#define EFFECT_EVENT_SENT_TRAP_OWN_GY_ROW      0x80
#define EFFECT_EVENT_SENT_TRAP_DESTROYED_ROW   0x08
#define EFFECT_EVENT_SENT_BY_MASK    0x38
/* DT6 (Statue of the Wicked): the send was from the field and the card was face-down (a Set Trap or Spell, or a face-down monster)
 * when it left. Set in ev.flags by EffectEvent_EmitSentToGraveyard (read before ClearZone clears the zone). A row's "was_face_down"
 * (ON_SENT_TO_GY) is the summonMode bit EFFECT_SENT_WAS_FACE_DOWN_ROW, the same bit value. */
#define EFFECT_EVENT_SENT_WAS_FACE_DOWN 0x80
#define EFFECT_SENT_WAS_FACE_DOWN_ROW   0x80
/* DT3: the cause "OPP_EFFECT" (a row's "cause", summonMode bit 0x40 of an ON_SENT_TO_GY row; the same bit in ev.flags). The send
 * was made by an effect of the duelist opposite the card's owner (Despair from the Dark). Set by the skeleton senders only (a
 * discard, a Deck mill, a pick) when the run's controller is not the owner; a cost or an own send never sets it. */
#define EFFECT_EVENT_SENT_BY_OPPONENT 0x40
#define EFFECT_EVENT_SENT_BY_OPP_MASK (EFFECT_EVENT_SENT_BY_MASK | EFFECT_EVENT_SENT_BY_OPPONENT)
/* INF10: EFFECT_EVENT_ON_BATTLE_DESTROY flag: the destroyed monster was the defender (the other side's monster attacked it). Set by
 * battle_damage_hooks.c. A row's "as_defender" (ON_BATTLE_DESTROYED) is summonMode bit EFFECT_EVENT_ROW_AS_DEFENDER. */
#define EFFECT_EVENT_BATTLE_DESTROYED_AS_DEFENDER 0x04
#define EFFECT_EVENT_ROW_AS_DEFENDER              0x01
/* EFFECT_EVENT_ON_LP_LOSS / ON_LP_GAIN flags: the change was an effect's (a card effect's damage or gain, or a cost paid
 * through Duel_ChangeLp), not battle damage. Set for the loss of an effect damage action (ids 8 and 9). */
#define EFFECT_EVENT_LP_EFFECT 0x01
/* EFFECT_EVENT_ON_DRAW flags: the draw was the Draw Phase normal draw (a draw outside it does not have this bit). */
#define EFFECT_EVENT_DRAW_IN_DRAW_PHASE 0x01

#define EFFECT_EVENT_MAX_SUBSCRIBERS 32
#define EFFECT_OPT_MAX_CARDS 48

struct EffectEvent {
  u8 type;
  u16 cardId;
  u8 fixedRow;
  u8 col;
  u8 controller;
  u8 flags;
  u16 param; /* LP |delta|, or misc */
  struct DuelCard *zone;
  /* ON_BATTLED only (EffectEvent_EmitBattled): the surviving monster's fixed row / column (the owner of the row). Other
   * events leave them unset. */
  u8 partnerRow;
  u8 partnerCol;
};

typedef void (*EffectEventHandler)(const struct EffectEvent *ev);

void EffectEvent_Subscribe(u8 eventId, EffectEventHandler handler);
void EffectEvent_Emit(const struct EffectEvent *ev);
void EffectEvent_EmitSimple(u8 eventId, u16 cardId, struct DuelCard *zone);
/* INF10: EFFECT_EVENT_ON_BATTLE_DESTROY with EFFECT_EVENT_BATTLE_DESTROYED_AS_DEFENDER when asDefender is TRUE (battle_damage_hooks.c). */
void EffectEvent_EmitBattleDestroyed(u16 cardId, struct DuelCard *zone, u8 asDefender);
/* ON_SUMMON with the summon mode in ev.flags: EFFECT_SUMMON_* bits, OR'd. The mode is read by
 * EffectCond_SkelSelfSummoned and EffectCond_SkelOppSummon (summon_mode in the manifest). */
#define EFFECT_SUMMON_NORMAL  0x01 /* a Normal Summon, Tribute Summons included */
#define EFFECT_SUMMON_TRIBUTE 0x02 /* a Tribute Summon (with NORMAL) */
#define EFFECT_SUMMON_SPECIAL 0x04 /* a Special Summon */
#define EFFECT_SUMMON_FUSION  0x08 /* a Fusion Summon (with SPECIAL) */
#define EFFECT_SUMMON_SYNCHRO 0x10 /* a Synchro Summon (with SPECIAL) */
/* ON_FLIP ev.flags: the flip was the player's Flip Summon (EffectEvent_EmitFlipSummon). An ON_FLIP row without "flip_summon"
 * fires for any flip. */
#define EFFECT_EVENT_FLIP_SUMMON 0x01
/* The summonMode byte of an ON_SUMMON row (include/effect_scripts.h): the mode bits above in 0x1F. The "tributes" count of
 * an ON_SUMMON row sits in 0xC0 (1..3 << 6; 0 = any). Only the mode bits are compared with ev.flags. */
#define EFFECT_SUMMON_MODE_MASK      0x1F
/* The zone a SPECIAL summon came from (ON_SUMMON's summon_from), OR-ed into ev.flags next to the mode bits. 0 = unknown, which
 * matches no summon_from row. Set only for a Special Summon (DuelSummonOpts.summonFrom, duel_helpers.c). */
#define EFFECT_SUMMON_FROM_HAND      0x20
#define EFFECT_SUMMON_FROM_DECK      0x40
#define EFFECT_SUMMON_FROM_GRAVEYARD 0x80
#define EFFECT_SUMMON_FROM_MASK      0xE0
/* The summonMode byte's 0xC0 bits: on an ON_SUMMON row, the exact tribute count ("tributes", with TRIBUTE); on an
 * ON_MY_SUMMON row, the minimum ("tributes_min", >= N, with TRIBUTE). The two share the bits, one meaning per trigger. The
 * same byte's 0xE0 source bits (summon_from) are never set with a tribute count: summon_from is SPECIAL only. */
#define EFFECT_SUMMON_TRIBUTES_MASK  0xC0
#define EFFECT_SUMMON_TRIBUTES_SHIFT 6
void EffectEvent_EmitSummon(u16 cardId, struct DuelCard *zone, u8 modeBits);
/* ON_LP_GAIN / ON_LP_LOSS for an LP change CheckLoserFlags has just applied (code_803F02C_hooks.c): controller = the
 * fixed duelist whose LP changed; delta = the change (positive gain, negative loss); flags = EFFECT_EVENT_LP_EFFECT for an
 * effect loss. Not emitted in the AI simulation. */
void EffectEvent_EmitLpChange(u8 fixedDuelist, s32 delta, u8 flags);
/* ON_DRAW for one draw action of drawerFixedDuelist (count cards reached its hand). Nothing when count is 0, and not in the
 * AI simulation. flags: EFFECT_EVENT_DRAW_IN_DRAW_PHASE for the Draw Phase normal draw. PG28: that draw also names the card it
 * noted (EffectEvent_NoteDrawPhaseCard): cardId and zone (its hand zone); otherwise cardId CARD_NONE and zone NULL. */
void EffectEvent_EmitDraw(u8 drawerFixedDuelist, u8 count, u8 flags);
/* PG28: the Draw Phase normal draw window (gDrawPhaseNormalDrawActive). Begin clears the note; End only closes the window, so the
 * Draw Phase event that follows it can read the note. */
extern u8 gDrawPhaseNormalDrawActive;
void BeginDrawPhaseNormalDraws(void);
void EndDrawPhaseNormalDraws(void);
/* PG28: the draw code notes the hand card of a Draw Phase normal draw (fixed duelist, hand slot) while the window is open. */
void EffectEvent_NoteDrawPhaseCard(u8 fixedDuelist, u8 handSlot);
/* ON_ADDED_FROM_DECK (see the event enum): the card reached the hand from the duelist's Deck. Not in the AI simulation. */
void EffectEvent_EmitAddedFromDeck(u8 fixedDuelist, u16 cardId);
/* Depth of skeleton ON_DRAW trigger runs (EffectOp_RunScript), and the card whose run is at that depth. The TRAP_ON_OPP_DRAW /
 * TRAP_ON_MY_DRAW guards refuse at depth 2 or more, and when the trigger's own card is gDrawEventSourceCard. */
extern u8 gDrawEventDepth;
extern u16 gDrawEventSourceCard;
/* Depth of skeleton LP trigger runs (EffectOp_RunScript), and the card whose run is at the current depth. The ON_LP_GAIN and
 * ON_EFFECT_DAMAGE guards refuse at depth 2 or more, and when the trigger's own card is gLpEventSourceCard. */
extern u8 gLpEventDepth;
extern u16 gLpEventSourceCard;
void EffectEvent_EmitCardActivate(u16 cardId, struct DuelCard *zone, u8 activateFlags);
/* PG30 (Morale Boost): an Equip Spell was registered on / left its monster. fixedDuelist = the Spell's controller (fixed). */
void EffectEvent_EmitEquip(u16 cardId, struct DuelCard *zone, u8 fixedDuelist);
void EffectEvent_EmitEquipLeave(u16 cardId, struct DuelCard *zone, u8 fixedDuelist);
/* PG42: ON_DISCARD for one discard action of fixedDuelist that moved count cards from its hand to its Graveyard (see the
 * event enum). Nothing when count is 0, or in the AI simulation. */
void EffectEvent_EmitDiscard(u8 fixedDuelist, u8 count);
/* Battle events (battle_damage_hooks.c). damage is the final LP loss (clamped to u16). */
void EffectEvent_EmitBattleDamage(u8 damagedDuelist, s32 damage, u16 cardId, struct DuelCard *zone, u8 flags);
/* ON_BATTLE_DESTROYS: the winner (fixed duelist winnerDuelist, card cardId in zone) and the loser (card loserCardId, owned by
 * the fixed duelist loserDuelist; the loser is cleared before the event is emitted). loserDefense: the loser was in
 * Defense Position (EFFECT_EVENT_BATTLE_LOSER_DEFENSE). */
void EffectEvent_EmitBattleDestroys(u8 winnerDuelist, u16 cardId, struct DuelCard *zone, u16 loserCardId,
                                    u8 loserDuelist, u8 loserDefense);
/* ON_BATTLED (PG23, see the event enum): the other monster of a battle (eventCardId, eventZone, at eventRow / eventCol, NULL zone
 * when destroyed) as seen by the surviving monster at ownerRow / ownerCol. eventAtk is its battle ATK; flags the EFFECT_EVENT_BATTLED_*
 * bits. */
/* PG28: EFFECT_EVENT_ON_END_OF_BATTLE_PHASE for the turn duelist turnFixedDuelist (see the event enum). */
void EffectEvent_EmitEndOfBattlePhase(u8 turnFixedDuelist);
void EffectEvent_EmitBattled(u16 eventCardId, struct DuelCard *eventZone, u8 eventRow, u8 eventCol, u8 ownerRow, u8 ownerCol,
                             u8 flags, u16 eventAtk);
/* The surviving monster an ON_BATTLED event names (its zone, still holding the owner), or NULL for another event. */
struct DuelCard *EffectEvent_BattledPartnerZone(const struct EffectEvent *ev);
/* ON_BATTLE_DESTROYS flags (PG21): bit 0 is the loser's fixed duelist (as before); EFFECT_EVENT_BATTLE_LOSER_DEFENSE is set when
 * the loser was in Defense Position (face-up or a Set) when it was destroyed. Read by EffectCond_SkelBattleDestroys for a row with
 * "battle_position": "DEFENSE" (Andro Sphinx). */
#define EFFECT_EVENT_BATTLE_LOSER_DEFENSE 0x02
/* EFFECT_EVENT_ON_BATTLED flags (PG23), from the surviving monster's side: it was the attacked monster (the other side attacked
 * it); it was in Defense Position at the battle; the other monster was destroyed by the battle; the other monster's battle ATK
 * is lower than this monster's battle DEF (Des Kangaroo's compare). Read by EffectCond_SkelBattled (the row's summonMode bits). */
#define EFFECT_EVENT_BATTLED_SELF_ATTACKED    0x01
#define EFFECT_EVENT_BATTLED_SELF_DEFENSE     0x02
#define EFFECT_EVENT_BATTLED_OPP_DESTROYED    0x04
#define EFFECT_EVENT_BATTLED_OPP_ATK_LT_SELF_DEF 0x08
/* ON_SENT_TO_GY, from ClearZone (before the zone is cleared). The zone's fixed row gives FROM_FIELD or FROM_HAND (the
 * player's hand; an opponent's hand is not a fixed zone, so its cards report nothing). The pending cause (below) gives BY_*.
 * A copy to or from a hand slot (CopyCard) and a zone cleared with EffectEvent_ClearZoneNoSend report nothing. */
void EffectEvent_EmitSentToGraveyard(struct DuelCard *zone);
/* Sends a card from the Deck top (a mill, Duel_MillTopDeckCards) to fixedDuelist's Graveyard: no zone, so the event has no
 * zone and no fixed zone. flags: EFFECT_EVENT_SENT_FROM_DECK, and a BY_* bit. Not in the AI simulation. */
void EffectEvent_EmitSentToGraveyardId(u16 cardId, u8 fixedDuelist, u8 flags);
/* The cause of the next ClearZone's send (EFFECT_EVENT_SENT_BY_BATTLE or _BY_EFFECT; 0 clears it). Set around a sender
 * (battle, Duel_DestroyZone, a discard, SK_SEND_SELF_TO_GY) and read and cleared by EffectEvent_EmitSentToGraveyard. */
void EffectEvent_SetSentToGyCause(u8 causeFlags);
/* DT6: a Special Summon that is not the first of one summon action (SK_TOKEN puts out a batch, one action). The ON_SUMMON event of
 * that monster is the same Special Summon, so the Soul Levy row (TRAP_ON_OPP_SUMMON, "a monster(s)") does not run for it. Set only
 * around the batch's later Duel_SpecialSummonMonsterId calls (effect_skeleton_ops.c). */
void EffectEvent_SetSummonBatchFollower(u8 follower);
u8 EffectEvent_IsSummonBatchFollower(void);
/* ClearZone of a card that does not go to the Graveyard (a return to the hand or Deck, a banish, a move, a control change).
 * The next ON_SENT_TO_GY is suppressed (the same flag CopyCard sets). */
void EffectEvent_ClearZoneNoSend(struct DuelCard *zone);
/* Attack flow (the four attack call sites, see documentation/effect-data-system.md "Attack triggers"). defender is NULL for a
 * direct attack. The attacker is the attack window's origin (gTrapEffectData), set before these are called. Nothing is
 * emitted in the AI simulation (gHideEffectText).
 * EffectEvent_EmitAttackDeclared: ON_ATTACK_DECLARED, then, for a monster target that still stands, ON_ATTACKED before the
 * battle. If the trigger destroyed the defender, the pending battle is voided (no battle damage).
 * EffectEvent_AttackResolved: after the battle (CheckGraveyardAndLoserFlags): ON_ATTACKED after damage for a monster target,
 * then the battle-only ATK changes end (EffectAtkScale_EndBattle). */
void EffectEvent_EmitAttackDeclared(struct DuelCard *defender);
void EffectEvent_AttackResolved(struct DuelCard *defender);
/* ON_FLIP, after a flip. wasSet is TRUE when the monster was a Set (face-down) before it was turned face-up, so the caller
 * computes it before it sets isFaceUp (zone->isDefending && !zone->isFaceUp). Nothing is emitted when wasSet is FALSE, or in the
 * AI simulation (gHideEffectText). */
void EffectEvent_EmitFlipped(struct DuelCard *zone, u8 wasSet);
/* ON_FLIP for the player's own Flip Summon (the Monster menu turns a face-down Defense monster face-up): the same event with
 * ev.flags EFFECT_EVENT_FLIP_SUMMON, which an ON_FLIP row with "flip_summon" needs (PG24, Stealth Bird). */
void EffectEvent_EmitFlipSummon(struct DuelCard *zone, u8 wasSet);
/* Sets zone face-up in a battle or trap flow (a Set defender is turned over), then EffectEvent_EmitFlipped for it. The callers'
 * other face-up work runs after this, as it did with the plain isFaceUp assignment. */
void EffectEvent_FlipFaceUp(struct DuelCard *zone);
/* TRUE when a ClearZone of dst must not report a send (the copy goes to or from a hand slot). Set by CopyCard. */
u8 EffectEvent_ShouldSuppressSentToGyOnCopy(const struct DuelCard *dst, const struct DuelCard *src);

/* Lazy-init: subscribe field-continuous checks to ON_FIELD_CHANGE. */
void EffectEvent_EnsureInit(void);

/* Turn-boundary: clear OPT bits and emit ON_TURN_STANDBY. */
void EffectEvent_OnTurnBoundary(void);

u8 EffectOpt_IsUsed(u16 cardId);
void EffectOpt_MarkUsed(u16 cardId);
void EffectOpt_ClearAll(void);

/* ON_CARD_ACTIVATE negate request (one-shot for current activation). */
void EffectEvent_RequestActivationNegate(void);
u8 EffectEvent_ConsumeActivationNegate(void);

#endif /* GUARD_EFFECT_EVENTS_H */
