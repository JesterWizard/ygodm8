#ifndef GUARD_EFFECT_SKELETON_H
#define GUARD_EFFECT_SKELETON_H

#include "global.h"
#include "duel_helpers.h"

/* Skeleton step ops (EFFECT_SCRIPT_SK_*): targets are relative to the controller of the
 * card that owns the effect, never to fixed rows. See src_custom/effect_system/effect_skeleton_ops.c.
 */

/* a0 of SK ops: which duelist(s), relative to the controller. */
enum EffectWho {
  EFFECT_WHO_SELF = 0,
  EFFECT_WHO_OPP = 1,
  EFFECT_WHO_BOTH = 2, /* controller, then opponent */
  /* SK_CHANGE_LP only: the duelist the event names (its activator). See EffectRunCtx.eventDuelist. */
  EFFECT_WHO_EVENT_CONTROLLER = 3,
  /* SK_CHANGE_LP only: the owner of the card the event names (ON_SENT_TO_GY). It is the event's duelist, the same
   * EffectRunCtx.eventDuelist that EVENT_CONTROLLER reads, kept apart so the manifest names what it means. */
  EFFECT_WHO_EVENT_OWNER = 4,
  /* PG21 (Ectoplasmer, ON_END_PHASE rows with "turn": "BOTH"): the duelist whose turn just ended (the turn-relative INACTIVE
   * duelist at the turn boundary, see EffectWhoTurnPlayer) and its opponent (ACTIVE). Only SK_CHANGE_LP and SK_TRIBUTE take
   * them, in such a row. Read by WhoDuelistAt, so the pick and the automatic paths follow the same duelist. */
  EFFECT_WHO_TURN_PLAYER = 5,
  EFFECT_WHO_OPP_OF_TURN_PLAYER = 6,
  /* PG32 (Mask of Dispel, ON_STANDBY): SK_CHANGE_LP only. The controller of the Spell that the Mask marked (the duelist whose
   * backrow holds the marked cell, EffectMarkTarget_ControllerOf). Read through EffectRunCtx.source (effect_mark_target.c). */
  EFFECT_WHO_MARKED_CONTROLLER = 7
};

/* a1 of SK_ATK_SCALE: DOUBLE adds the monster's current final ATK; HALF adds minus half of it (rounded down). ZERO (the ATTACKER
 * form only) takes the whole ATK away for this battle: EffectAtkScale_EndBattle undoes it after damage. */
enum EffectAtkFactor {
  EFFECT_ATK_DOUBLE = 0,
  EFFECT_ATK_HALF = 1,
  EFFECT_ATK_ZERO = 2,
  /* Adds the monster's current final DEF to its ATK (not the ATTACKER form). */
  EFFECT_ATK_ADD_DEF = 3
};

/* s0 of SK_ATK_SCALE ("destroy_at_end_phase": true): the monsters the step changed are destroyed at the End Phase. The step
 * records the exact zones it changed (EffectSkeleton_RecordDelayedDestroyZone), not a filter. */
#define EFFECT_ATK_DESTROY_AT_END_PHASE 1

/* a1 of zone-taking SK ops (and a1 of SK_SPECIAL_SUMMON as "from"). SK_SPECIAL_SUMMON takes a0 = to_who (the duelist whose
 * field gets the monster) and s0 = from_who (whose Deck / GY / hand it comes from), each EFFECT_WHO_SELF or EFFECT_WHO_OPP,
 * in the LOW byte of s0. The HIGH byte of s0 is the summon position (enum EffectSummonPosition, shift
 * EFFECT_SUMMON_POS_SHIFT); 0 = Attack Position, the default. Read both through SummonFromWhoOf / SummonPositionOf. */
enum EffectSummonPosition {
  EFFECT_SUMMON_POS_ATTACK = 0,
  EFFECT_SUMMON_POS_DEFENSE = 1,           /* face-up Defense Position */
  EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE = 2, /* face-down Defense Position (Set) */
  /* PG40 (Magical Scientist, SK_SPECIAL_SUMMON from EXTRA_DECK only): the player chooses Attack or Defense (the AI: Attack, as the
   * legacy). Read by SummonExtraDeck (effect_skeleton_extra.c). */
  EFFECT_SUMMON_POS_CHOICE = 3
};
#define EFFECT_SUMMON_POS_SHIFT 8
/* s0 bit 16 of SK_SPECIAL_SUMMON from EXTRA_DECK (PG40, Magical Scientist): the monster is recorded to return to its owner's Extra
 * Deck at the End Phase, and while recorded it cannot attack the opponent directly (effect_skeleton_delayed.c). The bit is above the
 * u16 that SummonFromWhoOf and SummonPositionOf read, so they do not see it. */
#define EFFECT_SUMMON_RETURN_EXTRA_AT_END 0x10000
/* s0 bit 17 of SK_SPECIAL_SUMMON from DECK (GB1, the Gladiator Beast tag-out): the monster is summoned "by the effect of a
 * Gladiator Beast" ("summon_tag": "GB"), so its zone is marked before its ON_SUMMON runs (duel_helpers.c, PlaceMonsterFromId). */
#define EFFECT_SUMMON_TAG_GB 0x20000
enum EffectZone {
  EFFECT_ZONE_MONSTERS = 0,
  EFFECT_ZONE_SPELL_TRAP,
  EFFECT_ZONE_FIELD, /* both rows */
  EFFECT_ZONE_HAND,
  EFFECT_ZONE_DECK,
  EFFECT_ZONE_GRAVEYARD,
  /* PG39: SK_SPECIAL_SUMMON sources only. BANISHED is the controller's removed-from-play list (Dimension Fusion; who BOTH makes
   * one step over both lists). EXTRA_DECK is the active Extra Deck of the player (Metamorphosis, as the legacy reads it). */
  EFFECT_ZONE_BANISHED,
  EFFECT_ZONE_EXTRA_DECK
};

/* a1 of SK_SPECIAL_SUMMON with "from" as a list of 2 or 3 zones: EFFECT_ZONE_MULTI_FLAG | the mask of the listed zones. Each
 * summon pass tries the zones in the order HAND, DECK, GRAVEYARD and takes the first one with a matching card; a zone whose own
 * gate blocks (El Shaddoll Anoyatyllis, Necrovalley, Gravekeeper's Inscription) is skipped. A single zone keeps its enum value.
 * The player does not choose the zone. The generator writes these (generate_effect_scripts.py, _summon_from_a1). */
#define EFFECT_ZONE_MULTI_FLAG       0x40
#define EFFECT_ZONE_MULTI_HAND       0x01
#define EFFECT_ZONE_MULTI_DECK       0x02
#define EFFECT_ZONE_MULTI_GRAVEYARD  0x04
/* PG39: the single-zone sources BANISHED and EXTRA_DECK, as the same mask bits (SummonZoneMaskOf). */
#define EFFECT_ZONE_MULTI_BANISHED   0x08
#define EFFECT_ZONE_MULTI_EXTRA      0x10
#define EFFECT_ZONE_MULTI_MASK       0x1F

/* a2 "count": every matching card. */
#define EFFECT_COUNT_ALL 0xFF
/* a2 of SK_SPECIAL_SUMMON with event_card (PG7): the summon takes the ON_BATTLE_DESTROYS event's card (the battle loser) from
 * the loser's Graveyard, its top entry only. 0 is no count (a count is 1..254 or ALL), so the marker cannot be a real count. */
#define EFFECT_COUNT_EVENT_CARD 0
/* a2 of SK_DRAW "count": "PRIOR" (PG13 Reload): the number of cards the run's latest card-acting step moved (EffectPriorCount.count).
 * 0 draws nothing. INF16: SK_SPECIAL_SUMMON takes it too (up to that many; no pick, one who). The generator refuses it elsewhere. */
#define EFFECT_COUNT_PRIOR 0xFE
/* DT8b: a1 of SK_SPECIAL_SUMMON_MATERIALS "source": "SYNCHRO_RECORD" (De-Synchro): the materials are the LAST CARD's Synchro record
 * (materials, materialCount, materialOwner), not the recipe of the card. 0 is the recipe (De-Fusion). */
#define EFFECT_MATERIALS_SYNCHRO_RECORD 0x01
/* a2 of SK_DISCARD "count": "EVENT" with pick and picker OPP (PG42, Forced Requisition): the number of cards the trigger's
 * ON_DISCARD event names (run->eventParam). The generator refuses a numeric SK_DISCARD count from this marker up. */
#define EFFECT_COUNT_EVENT 0xFC
/* a2 of SK_SPECIAL_SUMMON "remembered" (PG28, Vampire Baby, ON_END_OF_BATTLE_PHASE): the summon takes the card the controller's
 * Vampire Baby remembered (EffectBattlePhase_RememberedKill) from the other duelist's Graveyard, the last entry with that card id.
 * A real count is 1..254, so the marker cannot be one. */
#define EFFECT_COUNT_REMEMBERED_KILL 0xFD
/* INF17 a2 of SK_SPECIAL_SUMMON "count": "DISTINCT_NAMES_IN_GY" (Cocoon Party): one summon per distinct name among the cards of the
 * controller's Graveyard that match the step's perFilter ("count_filter"). The generator refuses a numeric count from 0xFB up on this op. */
#define EFFECT_COUNT_DISTINCT_GY 0xFB
/* DT4 a2 of SK_DESTROY "count": "FILTER_COUNT" with pick (R - Righteous Justice): the picks are one count, the number of the
 * controller's face-up monsters that match the step's perFilter ("count_filter"). Each pick destroys one matching Spell or Trap card,
 * one after another; the count is read once, before the first pick. The generator refuses a numeric SK_DESTROY count from 0xFA up. */
#define EFFECT_COUNT_FILTER 0xFA

/* a2 of SK_DISCARD "all" (PG20, Card Destruction and Royal Tribute): every matching card of the hand (filter), not a count. The
 * same value as a count ALL; SK_DISCARD takes no count ALL from the manifest, only "all": true. */
#define EFFECT_DISCARD_ALL EFFECT_COUNT_ALL
/* a1 bit of SK_DISCARD with "event_card": true (PG28, Drop Off): the discarded card is the card the trigger's event names (the
 * drawn card of the opponent's Draw Phase normal draw, EFFECT_EVENT_ON_DRAW), taken from the event's hand zone. who OPP only. */
#define EFFECT_DISCARD_EVENT_CARD 0x20
/* a1 bit of SK_DISCARD with "pick" (who SELF, count 1) and "ai": "FIRST_COLUMN" (INF14, Destiny Draw and Destiny HERO - Dunker):
 * the AI's automatic discard is the first matching hand card by column (the legacy AI). Clear, the AI takes the highest-ATK
 * matching monster (PG37, Armed Dragon LV5). The human's choice is unchanged. */
#define EFFECT_DISCARD_AI_FIRST_COLUMN 0x04

/* Opt-in human target picking ("pick": true in the manifest). OR-ed into a1 of SK_DESTROY,
 * SK_RETURN_TO_HAND, SK_BANISH (field zones) and SK_STAGE (perm / temp). Every read of a1 as
 * zone or mode must mask with EFFECT_STEP_A1_MASK first. See effect_skeleton_pick.c.
 */
#define EFFECT_STEP_PICK    0x80
#define EFFECT_STEP_A1_MASK 0x7F

/* a0 bit of SK_STAGE (PERM / TEMP only, no pick): also take face-down monsters. Set by the generator
 * from "include_face_down": true; the runtime clears it (EFFECT_STEP_A0_MASK) before reading who. */
#define EFFECT_STEP_FACE_DOWN 0x40
#define EFFECT_STEP_A0_MASK   0x3F

/* a0 bit of a field step that acts on the attacker ("target": "ATTACKER", TRAP_ON_ATTACK and TRAP_ON_DIRECT_DAMAGE_TAKEN
 * entries only): the zone is gTrapEffectData's origin monster (or the event's dealing monster), not a who. Checked before who is read, so a
 * step carrying it never reaches the who-based code. Set by the generator. */
#define EFFECT_STEP_ATTACKER 0x20

/* a0 bit of a field step that acts on the event's monster ("target": "EVENT", ON_OPP_SUMMON entries only): the zone is
 * the monster the event names (EffectRunCtx.eventZone), not a who. Checked before who is read, as ATTACKER is. */
#define EFFECT_STEP_EVENT 0x10
/* a0 bit of a field step that acts on the owning card's own zone ("this_card": true, SK_BANISH; PG23, Darkness-style self banish of
 * D.D. Warrior). Checked before who is read, like ATTACKER and EVENT. Bit 3 is clear of every who value (0..6). */
#define EFFECT_STEP_THIS_CARD 0x08

/* a1 of SK_CHANGE_POSITION and SK_TOKEN: the battle position. TOGGLE (SK_CHANGE_POSITION only) flips each monster.
 * SK_CHANGE_POSITION only, 3..5: FACE_DOWN_DEFENSE sets a face-up monster face-down in Defense (a Set), and FACE_UP_ATTACK /
 * FACE_UP_DEFENSE flip a face-down monster face-up into that position. Their targets are chosen in effect_skeleton_ops.c. */
enum EffectPosition {
  EFFECT_POS_ATTACK = 0,
  EFFECT_POS_DEFENSE = 1,
  EFFECT_POS_TOGGLE = 2,
  EFFECT_POS_FACE_DOWN_DEFENSE = 3,
  EFFECT_POS_FACE_UP_ATTACK = 4,
  EFFECT_POS_FACE_UP_DEFENSE = 5
};

/* DT6 (Reptilianne Spawn): an SK_TOKEN a1 bit, "all_or_nothing": true. The step needs a2 empty zones in who's monster row,
 * else it summons none (a1 & ~EFFECT_TOKEN_ALL_OR_NOTHING is the position). Not set on any other token step. */
#define EFFECT_TOKEN_ALL_OR_NOTHING 0x40
/* SK_TOKEN a1 bit: the monster arrives unlocked and counts as Special Summoned (White Dragon Ritual's Paladin, as
 * Ancient Lamp's La Jinn). */
#define EFFECT_TOKEN_READY 0x20

/* s0 of SK_BANISH (zone GRAVEYARD or field) and SK_DISCARD, with "exact": true (a cost, who SELF): the step does nothing
 * unless at least a2 matching cards exist. Without it the step takes what matches, up to a2. */
#define EFFECT_STEP_EXACT 1

/* s0 of SK_DESTROY with "optional_step": true (PG29, Magical Dimension "then you can destroy"): the controller may decline the
 * step before it runs, when it has a target (the human is asked Yes / No; the AI accepts, as the legacy card). The gate does not
 * need a target for this step. Read by EffectStep_IsOptional (effect_optional.c). */
#define EFFECT_STEP_OPTIONAL 1
/* DT3: s0 of SK_BANISH zone HAND with "random": true (Trishula, "The card in the hand is chosen at random"): one card of the
 * opponent's hand is banished, picked by Duel_PickRandomHandZone. Read by BanishRandomHandFor (effect_skeleton_ops.c). */
#define EFFECT_STEP_RANDOM 0x02
/* s0 of SK_DESTROY with "may_be_empty": true (PG37, Levia-Dragon - Daedalus "destroy all other cards"): the step does not need a
 * target for the row to fire (the gate passes); with no target the run goes on with NO_TARGET, as the legacy card did. */
#define EFFECT_STEP_MAY_BE_EMPTY 0x10
/* DT4: s0 of SK_DESTROY with "target": "LAST_CARD" (Blowback Dragon, "destroy that target"): the card LAST CARD holds (the SK_SELECT
 * pick, noted with its zone) is destroyed when it still stands in that zone. No zone, who or filter. 0x20 is clear of the other
 * SK_DESTROY s0 bits (EXACT and OPTIONAL are 1, RANDOM 0x02, MAY_BE_EMPTY 0x10). Read by DestroyLastCardTarget (effect_skeleton_ops.c). */
#define EFFECT_STEP_LAST_TARGET 0x20
/* DT4: s0 and a2 of SK_COIN with "tosses" (Blowback Dragon: 3 tosses, "heads_min" 2). s0 = the number of tosses (0 = one toss, the
 * legacy row); a2 = the heads needed for the heads branch (0 = one). With more than one toss the runner tosses that many coins, each
 * shown, and takes the heads branch when at least a2 land heads (effect_scripts.c). */

/* s0 of SK_TRIBUTE with "cancel_ends_row": true (PG29, Magical Dimension): a cancelled tribute pick on a Spell's ACTIVATE row ends
 * the row's steps before its last step (the Spell's own Graveyard send still runs). Read by EffectScript_RunAsCancellable. */
#define EFFECT_STEP_CANCEL_ENDS_ROW 2

/* a1 bit of SK_DISCARD and SK_RETURN_TO_DECK with "pick" on who OPP (PG8): the OPPONENT chooses its own card (picker OPP).
 * Clear, the controller chooses from the opponent's hand (picker SELF). Set with EFFECT_STEP_PICK. 0x40 is clear of the
 * EFFECT_ZONE_HAND value (3) that SK_RETURN_TO_DECK keeps in a1, and SK_DISCARD keeps no zone in a1. */
#define EFFECT_STEP_PICKER_OPP 0x40

/* a1 of SK_SEARCH: "lock_name" (generator: _skeleton_args). The card the search adds to the hand cannot be activated, nor its
 * effects, by the controller for the rest of the turn (effect_name_lock.c). The runtime reads it in SearchFromDeck. */
#define EFFECT_STEP_LOCK_NAME 0x01
/* INF17 a1 of SK_SEARCH "from": ["DECK", "GRAVEYARD"] (Illusion Magic, with pick): one count over both zones. The Deck matches are taken
 * first (the controller's Deck menu, a cancel ends the Deck part), then the Graveyard matches for the rest of the count (the Graveyard
 * menu, the same cancel). Necrovalley stops the Graveyard part only. SearchDeckThenGraveyard (effect_skeleton_ops.c). */
#define EFFECT_SEARCH_FROM_GY 0x02
/* a1 bits of SK_ADD_FROM_GY (INF14). IGNORE_NECROVALLEY ("ignore_necrovalley": true): the add is not refused by
 * Necrovalley_BlocksGraveyardMove (Gravekeeper's Stele: "cannot be negated by the effect of Necrovalley"). DISTINCT_NAMES
 * ("distinct_names": true, with pick): the second and later picks exclude the cards that share a name with a card already
 * picked (Oil: "with different names"). Both are read in AddChosenFromGraveyard / PickGraveyardIndex. */
#define EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY 0x04
#define EFFECT_ADD_FROM_GY_DISTINCT_NAMES     0x08
/* SK_SEND_FIELD_CARD_TO_GY a1 (PG37): "or_field" (a Umi field that the cost may revert, s0 = FIELD_*; see SendFieldCardToGraveyard). */
#define EFFECT_STEP_OR_FIELD  0x02

/* SK_STAT_DELTA layout (generator: _stat_delta_args; runtime: effect_skeleton_ops.c StatDeltaOp):
 *   a0 = who (EFFECT_WHO_SELF / OPP / BOTH) of the monsters changed; ignored with THIS_CARD.
 *   a1 = the stat (ATK, DEF or BOTH, bits 0-1) | LASTING (bit 2; clear = SCAN) | THIS_CARD (bit 3) | PER (bit 4) |
 *        PER_LEVEL (bit 5) | EQUIPPED (bit 6) | UNTIL_EOT (bit 7).
 *   a2 = with PER only: the counted duelist (a WHO value, bits 0-1) | the counted zone (EFFECT_ZONE_*, bits 2-4) |
 *        PER_FACE_UP (bit 5: the count takes face-up cards only).
 *   s0 = amount, signed (non-zero). filter = the step's filter index (the monsters changed; the counted cards with PER).
 * PER_LEVEL: the amount is multiplied by each matched monster's own printed Level (SCAN only; no PER, no THIS_CARD).
 * EQUIPPED: the target is the monster the source Equip Spell is linked to (dynamic_equip.c); no who, filter or THIS_CARD.
 * SCAN: a continuous delta, rebuilt by every permanent scan (PERMANENT entries only). LASTING: a one-shot delta that stays on
 * the monster's cell until it leaves the field (ClearZone). UNTIL_EOT (bit 7, not with LASTING): a one-shot delta that the
 * End Phase clears (EffectStatDelta_ClearEot, at the turn boundary); the store is gEffectEotAtkDelta / gEffectEotDefDelta. */
#define EFFECT_STAT_DELTA_ATK        0x01
#define EFFECT_STAT_DELTA_DEF        0x02
#define EFFECT_STAT_DELTA_BOTH       0x03
#define EFFECT_STAT_DELTA_STAT_MASK  0x03
#define EFFECT_STAT_DELTA_LASTING    0x04
#define EFFECT_STAT_DELTA_THIS_CARD  0x08
#define EFFECT_STAT_DELTA_PER        0x10
#define EFFECT_STAT_DELTA_PER_LEVEL  0x20
#define EFFECT_STAT_DELTA_EQUIPPED   0x40
#define EFFECT_STAT_DELTA_UNTIL_EOT  0x80
#define EFFECT_STAT_DELTA_PER_ZONE_SHIFT 2
#define EFFECT_STAT_DELTA_PER_WHO_MASK   0x03
#define EFFECT_STAT_DELTA_PER_FACE_UP    0x20
/* a2 of SK_STAT_DELTA with "amount": {"from": "DIE", "mul": N} (PG21, Graceful Dice; one-shot modes only): the change is s0 (mul,
 * signed) times the die result the run's SK_ROLL_DIE rolled (EffectRunCtx.die). No roll gives NO_TARGET. */
#define EFFECT_STAT_DELTA_AMOUNT_DIE     0x40
/* a2 bit 0x10 without PER (B3, Air Neos): "amount": {"from": "LP_DIFF"}. The change is the LP the source's controller is short of its
 * opponent (opponent LP minus its own, 0 when it is not lower). SCAN and this_card only; StatDeltaTotal reads it. */
#define EFFECT_STAT_DELTA_AMOUNT_LP_DIFF 0x10
/* B3 (Thunder End Dragon): the Xyz Materials SK_DETACH_MATERIAL detaches (the generator writes count 1 only). */
#define DETACH_MATERIAL_STEP_COUNT 1
/* a2 of SK_STAT_DELTA with "set_to" (PG24, Arsenal Bug; SCAN, this_card only): s0 is the value the stat becomes. The change is
 * s0 minus the card's printed ATK / DEF (effect_skeleton_ops.c StatDeltaSetTo), so the other SCAN changes still apply on top. */
#define EFFECT_STAT_DELTA_SET_TO         0x80
/* a2 bit with SET_TO (PG37, Maju Garzett): the value is the sum of the printed (original) ATK of the monsters the Tribute Summon
 * paid (the tribute record, summon_tribute.c), not s0. Only with SET_TO and no PER (the PER bits of a2 are not read then); the
 * step's s0 is a placeholder 1 (the generator writes it). A LASTING this_card change, read by StatDeltaTotal. */
#define EFFECT_STAT_DELTA_TRIBUTE_SUM    0x01
/* a2 bit 0x01 without SET_TO (PG42, Guardian Eatos): "amount": {"from": "PRIOR", "mul": N}. The change is s0 (mul, signed) times the
 * cards the run's latest card-acting step moved (EffectPriorCount.count). Zero moved is NO_TARGET. One-shot modes only. */
#define EFFECT_STAT_DELTA_AMOUNT_PRIOR   0x01
/* The largest |amount| the manifest may give (the generator); a PER total is clamped to s16 when it is stored (effect_stat_delta.c). */
#define EFFECT_STAT_DELTA_AMOUNT_MAX 5000
/* DT2 (Terra Firma): a2 = 0x01 | 0x02 (EFFECT_STAT_DELTA_AMOUNT_LAST_CARD) with "amount": {"from": "LAST_CARD", "stat": "ATK"}, one-shot
 * UNTIL_EOT or LASTING, this_card, no PER, PICK or SET_TO. The change is s0 (1) times the LAST CARD's final ATK, the ATK the monster had
 * on the field when its Tribute noted it (EffectLastCard.finalAtk). It reuses the PRIOR and TO_ZERO bits, which StatDeltaTotal and
 * StatDeltaOp test only after this combination is ruled out. */
#define EFFECT_STAT_DELTA_AMOUNT_LAST_CARD 0x03
/* DT2 (Great Tornado): a2 0x02 without PICK and without PER: "amount": {"from": "HALF_CURRENT"}. Each matched monster's ATK (stat ATK)
 * and/or DEF (stat DEF) changes by minus half of its own current final value (rounded down, as SK_ATK_SCALE HALF). LASTING only,
 * with who and filter (no pick, PER, this_card, equipped, set_to or other amount). With PICK the same bit is TO_ZERO. */
#define EFFECT_STAT_DELTA_AMOUNT_HALF_CURRENT 0x02
/* B1 a2 bits of SK_STAT_DELTA with "pick": true (Forbidden Lance, Reptilianne Medusa). PICK: one face-up monster of who that matches
 * filter is chosen (the cursor, else the automatic choice); it is kept in run->picked for the steps after it. One-shot modes only, no
 * PER, THIS_CARD or EQUIPPED. TO_ZERO: the change makes the chosen monster's ATK 0 (minus its current final ATK; ATK only, s0 is a
 * placeholder 1). Both bits sit in a2 bits the PER fields do not read without PER (PER zone is bits 2-4, read only with PER). */
#define EFFECT_STAT_DELTA_TO_ZERO 0x02
#define EFFECT_STAT_DELTA_PICK    0x04
/* a2 bit 0x08 of SK_STAT_DELTA mode UNTIL_OPP_TURN_END (B2, Aromage Bergamot): a one-shot change of the source monster (this_card
 * only, ON_LP_GAIN) that ends at the End Phase of the duelist that does not control its cell (EffectStatDelta_OnEndPhase; the store is
 * gEffectOppEndAtkDelta / gEffectOppEndDefDelta). It sits in the PER_ZONE bits (2-4), which are read only with PER, so the generator
 * refuses PER with it. */
#define EFFECT_STAT_DELTA_UNTIL_OPP_END 0x08
/* INF13 (Overflowing Treasure): a2 bit 0x20 without PER is "amount": {"from": "HAND_COUNT", "mul": N} (the PER_FACE_UP bit is read
 * only with PER). The change is s0 (mul, signed) times the cards in the hand of both duelists (the StatDeltaTotal PER count of the
 * HAND zone of BOTH). Only with PICK, one-shot (UNTIL_EOT): the generator writes it that way and StatDeltaOp refuses any other form. */
#define EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT 0x20
/* INF13 (Overflowing Treasure): a2 bit 0x08 with PICK (not UNTIL_OPP_END, which is read only without PICK): the pick candidates need
 * not be face-up (the legacy Spell also took a face-down monster of its controller). The generator writes it for "any_face": true. */
#define EFFECT_STAT_DELTA_PICK_ANY_FACE 0x08

/* SK_STAT_COPY layout (generator: _stat_copy_args; runtime: effect_skeleton_ops.c StatCopyOp): a1 = the mode below, a0 = the
 * duelist side the modes read (SWAP_ORIGINAL_ATK_DEF: who; SWAP_ORIGINAL_ATK_PICKED: SELF then OPP; HALVE_AND_GIVE: BOTH;
 * TO_SELF: OPP), filter = the step's filter index (the monsters matched, or the first pick), s0 = 0. Every change is UNTIL_EOT
 * (the store above) except TO_SELF, which is LASTING (it stays with the copying monster, as Copycat's copy does).
 * "original" is the card data ATK / DEF (gCardData_NEW); "current" is Duel_GetZoneFinalAtk. */
#define EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_DEF 0 /* every matched face-up monster: ATK and DEF switch to the original other one */
#define EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_PICKED 1 /* pick 1 of yours (filter), pick 2 of the opponent's: ATK originals switch */
#define EFFECT_STAT_COPY_HALVE_AND_GIVE 2 /* pick X, then Y (distinct, either side): X loses floor(current ATK / 2), Y gains it */
#define EFFECT_STAT_COPY_TO_SELF 3 /* pick 1 of the opponent's: the source monster's ATK / DEF become its originals */

/* s0 of SK_TAKE_CONTROL (until): the monster stays with its new controller, or goes back to the side it was taken from at
 * the End Phase (effect_skeleton_control.c). */
#define EFFECT_TAKE_PERMANENT 0
#define EFFECT_TAKE_END_OF_TURN 1
/* PG25: s0 bit of SK_TAKE_CONTROL ("direct_attack": true, END_OF_TURN only): the taken monster may attack the opponent directly while
 * it is controlled (Jowls of Dark Demise). The until is s0 & 0xFF. Read by EffectSkeleton_TakenMonsterAttacksDirectly. */
#define EFFECT_TAKE_DIRECT_ATTACK 0x100
/* PG25: bit of a control-return slot's owner byte (gEffectControlReturnOwners): the taken monster may attack directly. */
#define EFFECT_CONTROL_DIRECT_BIT 0x80
/* s0 of SK_SWAP_CONTROL: the monster on the controller's side is the owning card, or a monster the player picks. */
#define EFFECT_SWAP_SELF 0
#define EFFECT_SWAP_PICK 1

/* a1 of SK_STAGE: the stage mode. PERM / TEMP change stages on up to count monsters of who (the TEMP ones are wiped by
 * the permanent scan). SELF_PERM / SELF_TEMP change the owning card (who and count are not used). TURN / SELF_TURN are
 * TEMP stages that the permanent scan re-applies until the End Phase (effect_turn_stages.c): TURN is the monsters of
 * who, SELF_TURN the owning card. */
enum EffectStageMode {
  EFFECT_STAGE_PERM = 0,
  EFFECT_STAGE_TEMP = 1,
  EFFECT_STAGE_SELF_PERM = 2,
  EFFECT_STAGE_SELF_TEMP = 3,
  EFFECT_STAGE_TURN = 4,
  EFFECT_STAGE_SELF_TURN = 5
};

/* s0 of SK_STAGE with "amount": "PER_PRIOR_COUNT": the stage amount is the number of cards the run's latest card-acting step
 * moved (EffectPriorCount.count). 0 is the sentinel: the generator refuses an amount of 0, so no real amount is 0. A zero
 * prior count is NO_TARGET. */
#define EFFECT_STAGE_PRIOR_COUNT 0

/* Most candidates one pick can offer: both duelists, 5 monster + 5 backrow zones each. */
#define EFFECT_SKEL_PICK_MAX (MAX_ZONES_IN_ROW * 4)

/* a1 of SK_CHANGE_LP ("amount": "HALF", who SELF only, a cost): the duelist loses half the LP it has, rounded
 * down. s0 is unused with this a1. */
#define EFFECT_LP_HALF 1

/* a1 of SK_CHANGE_LP ("amount": {"from": "LAST_CARD", ...}): amount = s0 * stat, halved (rounded toward zero) when a2 has
 * EFFECT_LAST_DIV_2, read when the step runs from EffectRunCtx.last (see EffectLastCard). s0 = sign * mul (mul 1..1000, the
 * generator's value; a sign of -1 and mul 100 is -100). a2 = the stat (low bits, EFFECT_LAST_*) | EFFECT_LAST_DIV_2.
 * EFFECT_LAST_MUL_100 is the old encoding of mul 100 (a2 flag, s0 = sign); it is still read, and the generator never sets it.
 * No last card, or a non-monster last card, gives 0 and the step does nothing (NO_TARGET). */
#define EFFECT_LP_LAST_CARD 2
enum EffectLastStat {
  EFFECT_LAST_ATK = 0,
  EFFECT_LAST_DEF = 1,
  EFFECT_LAST_LEVEL = 2,
  /* PG26 (Mystik Wok): the controller chooses the tributed monster's final ATK or final DEF (a Duel_PromptTwoOption for the
   * player; the AI takes the higher). Only with sign 1 and mul 1, no div. */
  EFFECT_LAST_CHOOSE_ATK_DEF = 3
};
#define EFFECT_LAST_STAT_MASK 0x03
#define EFFECT_LAST_MUL_100   0x10
#define EFFECT_LAST_DIV_2     0x20
/* INF17 a2 of SK_CHANGE_LP LAST_CARD with stat ATK ("final": true, Ace of Sword): the LAST CARD's FINAL ATK (finalAtk, noted by SK_SELECT or a
 * tribute) instead of its base ATK. 0x08 is free in the LAST_CARD a2 (0x40 and 0x80 are the cost and prior flags). */
#define EFFECT_LAST_FINAL_ATK 0x08
/* INF20 a2 of SK_CHANGE_LP LAST_CARD ("stat": "MAX_ATK_DEF", Evil HERO Inferno Wing): the higher of the LAST CARD's printed ATK and DEF
 * (card data: the Graveyard holds no field stats). 0x04 is free in the LAST_CARD a2 (the stat is ATK when this is set). */
#define EFFECT_LAST_MAX_ATK_DEF 0x04

/* a1 of SK_CHANGE_LP ("amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1 | 1}, TRAP_ON_ATTACK only): amount = s0 (sign) *
 * the attacker's current final ATK (Duel_GetZoneFinalAtk), read when the step runs (AttackerZone). No attacker, or a zero
 * ATK, gives 0 and the step does nothing (NO_TARGET). */
#define EFFECT_LP_ATTACKER 3

/* a1 of SK_CHANGE_LP ("amount": {"from": "EVENT", "sign": -1 | 1, "mul": 1..1000}, ON_LP_GAIN and ON_EFFECT_DAMAGE only):
 * amount = s0 (sign * mul) * the event's LP change (EffectRunCtx.eventParam, the |delta| of the event). No event amount
 * (eventParam 0) gives 0 and the step does nothing (NO_TARGET). */
#define EFFECT_LP_EVENT 4

/* a1 of SK_CHANGE_LP ("amount": {"from": "DIE", "mul": 1..100, "sign": -1 | 1}, PG21): amount = s0 (sign * mul) * the die result
 * the run's latest SK_ROLL_DIE rolled (EffectRunCtx.die). No roll (0) gives 0 and the step does nothing (NO_TARGET). */
#define EFFECT_LP_DIE 5

/* a1 of SK_CHANGE_LP ("amount": {"from": "THIS_COUNTER", "sign": -1 | 1, "mul": 1..1000}, SPELL_IGNITION only, PG31): amount = s0
 * (sign * mul) * the owning Spell's counter (its permStage: the ON_STANDBY row adds one per own Standby Phase). A zero counter or
 * amount is NO_TARGET. */
#define EFFECT_LP_THIS_COUNTER 6

/* a1 of SK_CHANGE_LP ("amount": {"from": "PRIOR_OPP", "sign": -1 | 1, "mul": 1..1000}, who OPP, PG38): amount = s0 (sign * mul) *
 * the cards the run's latest card-acting step moved that the opponent owned (EffectPriorCount.countFor, per duelist). Zero is
 * NO_TARGET. Chaos Emperor Dragon - Envoy of the End: 300 per opponent-owned card sent to the Graveyard. */
#define EFFECT_LP_PRIOR_OPP 7

/* SK_TIMED_LOCK a1 (PG38): the lock is the controller's own (gEffectTimedSelfLocks), not both duelists'. */
#define EFFECT_TIMED_LOCK_SELF 1

/* a2 flag of SK_CHANGE_LP (any amount: plain, HALF): the step is a Spell's activation cost ("cost": true, PG9). A Spell whose
 * controller has NO_SPELL_LP_COST does not pay it (the step does nothing and reports OK). a2 is 0 for the other amount modes. */
#define EFFECT_LP_COST_FLAG 0x40

/* a2 flag of SK_CHANGE_LP (plain amount only): "if_prior": true. The step runs only when the step just before it ran and
 * returned DUEL_ACTION_OK (it affected at least one card, e.g. a destroy that took one). Otherwise it is skipped (PG36, Blast
 * Held by a Tribute: "if you do"). effect_scripts.c (RunScriptSteps) keeps the flag. */
#define EFFECT_LP_IF_PRIOR_FLAG 0x80

/* a1 of SK_REQUIRE (gate only; the generator emits one step per condition, see _require_entries). a0 is the
 * duelist (SELF / OPP), s0 the value. LP_MIN / LP_MAX: that duelist's LP. HAND_MIN / HAND_MAX: cards in its hand.
 * GY_MIN: cards in its graveyard. CARD_ON_FIELD: a face-up copy of card id s0 in its monster or backrow.
 * With CARD_ON_FIELD only, a0 may be EFFECT_WHO_BOTH: a copy on either duelist's field.
 * The gate fails when any condition of the entry fails. */
enum EffectRequireKind {
  EFFECT_REQ_LP_MIN = 0,
  EFFECT_REQ_LP_MAX,
  EFFECT_REQ_HAND_MIN,
  EFFECT_REQ_HAND_MAX,
  EFFECT_REQ_GY_MIN,
  EFFECT_REQ_CARD_ON_FIELD,
  /* PG9: LP_MIN of an activation cost ("cost": true). Met when LP >= s0, or when the run is a Spell and its controller has
   * NO_SPELL_LP_COST (the cost is not paid, so its LP minimum does not apply). */
  EFFECT_REQ_LP_MIN_COST,
  /* PG26 (Self-Destruct Button): the controller's LP is lower than the opponent's by at least s0 (SK_REQUIRE lp_behind_by). */
  EFFECT_REQ_LP_BEHIND_BY,
  /* PG26 (Monster Recovery): no card in the controller's hand is owned by the opponent (SK_REQUIRE hand_no_opp_owned). */
  EFFECT_REQ_HAND_NO_OPP_OWNED,
  /* PG29 (Magical Dimension): the controller controls a monster that matches the step's filter (SK_REQUIRE own_monster; the
   * filter is the step's filter index, face-up or face-down). Appended after HAND_NO_OPP_OWNED. */
  EFFECT_REQ_OWN_MONSTER,
  /* PG31 (Exchange of the Spirit): both duelists' Graveyards hold at least s0 cards (SK_REQUIRE both_gy_min; a0 is SELF). */
  EFFECT_REQ_BOTH_GY_MIN,
  /* PG35 (Call of the Mummy): the controller controls no monster, face-up or face-down (SK_REQUIRE no_own_monster: true).
   * Appended after BOTH_GY_MIN. */
  EFFECT_REQ_NO_OWN_MONSTER,
  /* INF3 (Viper's Rebirth): every monster in the controller's Graveyard matches the step's filter (SK_REQUIRE gy_all; the filter is the
   * step's filter index, no monster in the Graveyard passes vacuously). Appended after NO_OWN_MONSTER. */
  EFFECT_REQ_GY_ALL,
  /* INF8 (A Hero Lives): the controller controls no face-up monster (SK_REQUIRE no_own_faceup_monster: true). Appended after GY_ALL. */
  EFFECT_REQ_NO_OWN_FACEUP_MONSTER,
  /* INF19 (Elemental HERO Bubbleman): the controller controls no other card, monster or Spell/Trap zone, excluding the source
   * (SK_REQUIRE no_other_own_cards: true). Appended after NO_OWN_FACEUP_MONSTER. */
  EFFECT_REQ_NO_OTHER_OWN_CARDS,
  /* DT5 (Arcana Force XIX - The Sun): a face-up card matching the step's filter (the filter index, as own_monster) on either
   * duelist's field, or on the controller's or the opponent's only (a0 SELF / OPP). Appended after NO_OTHER_OWN_CARDS. */
  EFFECT_REQ_CARD_ON_FIELD_FILTER,
  /* DT8a (Turbo Booster, HAND_IGNITION): the controller has Normal Summoned a monster this turn (gNormalSummonedThisTurn, the
   * controller's flag; a0 SELF, value true only). Appended after CARD_ON_FIELD_FILTER. */
  EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN
};

/* DT7 (Dark Magician the Magician of Black Magic / of Black Chaos, the revive): the card_on_field_filter requirement of an
 * ON_SENT_TO_GY row reads s0 = EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE: the zone the event sends (eventZone, still occupied while
 * the send's event runs) is not a match. Without it the destroyed card itself counts as the Level 5 monster. */
#define EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE 0x01

enum EffectFilterKind {
  EFFECT_FILTER_KIND_ANY = 0,
  EFFECT_FILTER_KIND_MONSTER,
  EFFECT_FILTER_KIND_SPELL,
  EFFECT_FILTER_KIND_TRAP,
  EFFECT_FILTER_KIND_SPELL_OR_TRAP
};

#define EFFECT_FILTER_FACE_UP_ONLY  0x01
#define EFFECT_FILTER_EXCLUDE_SELF  0x02
#define EFFECT_FILTER_HAS_TYPE      0x04
#define EFFECT_FILTER_HAS_ATTRIBUTE 0x08
#define EFFECT_FILTER_HAS_TYPES     0x10 /* "types": typeMask holds the allowed types (OR), not one type */
/* "atk_max_lp": a field monster whose current (final) ATK is at or below the LP of its controller. Needs a zone. */
#define EFFECT_FILTER_ATK_MAX_LP    0x20
/* "face_down_only": not face-up for effects (a Set monster). "defense_only": in Defense Position (isDefending). Used by the attack
 * triggers, whose event filter matches the attack target. */
#define EFFECT_FILTER_FACE_DOWN_ONLY 0x40
#define EFFECT_FILTER_DEFENSE_ONLY   0x80
/* "color": the card's color (gCardInfo.color, the card data color) equals the filter's color. */
#define EFFECT_FILTER_HAS_COLOR      0x100
/* "special_summoned": a fixed monster cell whose monster was Special Summoned (effect_special_summon.c). Needs a zone. */
#define EFFECT_FILTER_SPECIAL_SUMMONED 0x200
/* "highest_atk": SK_DESTROY (zone MONSTERS) takes only the monsters of the filter with the highest final ATK among all of
 * who, ties included. The filter's own match ignores it; the op reads it (effect_skeleton_ops.c, DestroyHighestAtk). */
#define EFFECT_FILTER_HIGHEST_ATK    0x400
/* "except_self_name": not a card with the same card id as the effect's own card (run->cardId). Matches in every zone, the Deck and
 * GY included. A caller with no run cannot apply it, so it refuses it (the Fusion filter); the trigger and grant callers pass the owner. */
#define EFFECT_FILTER_EXCEPT_SELF_NAME 0x800
/* "mentions", "mentions_or_named", "coin_toss", "any_of": the card id is in the filter's id set (idSet, a binary search of
 * sEffectIdSets, EffectIdSet_Contains). ANDed with the filter's other keys. The sets are built by the generator. */
#define EFFECT_FILTER_HAS_ID_SET     0x1000
/* "attack_only": a face-up monster in a monster zone that is not in Defense Position (isDefending). A zone is needed: a hand,
 * Deck or Graveyard candidate never matches. */
#define EFFECT_FILTER_ATTACK_ONLY    0x2000
/* "exclude_token": not a Token monster (the card id is not MOON_TOKEN, REPTILIANNE_TOKEN or WICKED_TOKEN). Matches every zone. */
#define EFFECT_FILTER_EXCLUDE_TOKEN  0x4000
/* PG25 "normal_summonable": a monster that can be Normal Summoned or Set: its color is NORMAL or EFFECT, and
 * CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c, the hand-placement lock) does not name it. */
#define EFFECT_FILTER_NORMAL_SUMMONABLE 0x8000
/* PG25 flags2 (EffectFilter.flags2, the trailing fields; a row without them keeps its old text). "level_rel_last": the card's base
 * Level is LAST CARD's base Level + levelRel. Needs a monster LAST CARD (run->last); with no LAST CARD it matches nothing (the
 * Special Summon gate reads it through LevelRelSummonGateHolds). */
#define EFFECT_FILTER2_LEVEL_REL_LAST 0x01
/* PG25 flags2 "deck_level_rel" (a tribute candidate, Insect Imitation): the candidate's base Level L has a card in the controller's
 * Deck that matches sub-filter subFilter with its Level equal to L + its level_rel_last (the candidate is LAST CARD for that match). */
#define EFFECT_FILTER2_DECK_LEVEL_REL 0x02
/* PG26 "owned_by_self" (Monster Recovery's "owned by you"): not a card the controller holds for the opponent. The card's willChangeSides
 * is clear and no control-return slot (SK_TAKE_CONTROL END_OF_TURN) holds it (EffectSkeleton_ZoneOwnedBySelf). */
#define EFFECT_FILTER2_OWNED_BY_SELF 0x04
/* PG29 flags2 "spell_kind": "FIELD" (An Owl of Luck): a Field Spell card (FieldBarrier_IsFieldSpellCard), with card_kind SPELL. */
#define EFFECT_FILTER2_FIELD_SPELL 0x08
/* PG37 flags2 "atk_le_last" (Armed Dragon LV5): the card's base ATK is at or below LAST CARD's base ATK (a monster LAST CARD). With no
 * LAST CARD it matches nothing; the SK_DESTROY gate reads it through AtkLeLastGateHolds (a probe per hand monster). */
#define EFFECT_FILTER2_ATK_LE_LAST 0x10
/* PG39 flags2 "extra_level_rel" (a tribute candidate, Metamorphosis): the candidate's base Level L has a card in the controller's
 * active Extra Deck that matches sub-filter subFilter with its Level equal to L + its level_rel_last (the candidate is LAST CARD for
 * that match). Same shape as DECK_LEVEL_REL, over the Extra Deck (ExtraHoldsWithLast, effect_skeleton_extra.c). */
#define EFFECT_FILTER2_EXTRA_LEVEL_REL 0x20
/* PG44 flags2 "level_lt_last" (Pandemonium's search): a monster whose base Level is below LAST CARD's base Level (a monster LAST CARD).
 * With no LAST CARD it matches nothing. Read by LevelBelowLastHolds (effect_skeleton_ops.c). */
#define EFFECT_FILTER2_LEVEL_LT_LAST 0x40
/* B1 "atk_final_max": 0 (Reptilianne Viper, Hydra): a monster whose current (final) ATK is zero. Needs a zone (the field). */
#define EFFECT_FILTER2_FINAL_ATK_ZERO 0x80
/* INF3 "tuner": true / false (Viper's Rebirth: "non-Tuner"). A monster with the Tuner flag (Card_IsTuner) matches TUNER; without it, NON_TUNER. */
#define EFFECT_FILTER2_TUNER     0x100
#define EFFECT_FILTER2_NON_TUNER 0x200
/* INF17 "atk_lt_source": a monster whose ORIGINAL (printed) ATK is below the source card's CURRENT final ATK (Elemental HERO Thunder
 * Giant). Reads run->source through Duel_GetZoneFinalAtk, so it is checked last in EffectFilter_MatchCard (that call clobbers gCardInfo). */
#define EFFECT_FILTER2_ATK_LT_SOURCE 0x400
/* DT8a "battled_this_turn" (Turbo Booster): the candidate's cell has the BATTLED mark (EffectCellGb_Battled, effect_cell_gb.c). The
 * mark is set when the monster battles and cleared at the turn start (ClearGladiatorBeastBattledMarks). Needs a zone. */
#define EFFECT_FILTER2_BATTLED_THIS_TURN 0x800
/* PG29 SK_DECK_TO_TOP a1 (or_hand_if): the hand option holds while the card named by s0 is face-up in a backrow (either side). */
#define EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD 0x01
/* PG29 SK_DECK_TO_TOP: the controller's pick of a card for the top of its Deck (or its hand, with or_hand_if). effect_skeleton_deck_top.c. */

/* One row of sEffectFilters (generated). Index 0 always matches any non-empty card. */
struct EffectFilter {
  u8 cardKind;   /* EFFECT_FILTER_KIND_* */
  u16 flags;     /* EFFECT_FILTER_* */
  u8 type;       /* TYPE_* when HAS_TYPE */
  u8 attribute;  /* ATTRIBUTE_* when HAS_ATTRIBUTE */
  u8 color;      /* *_CARD (card_enums.h) when HAS_COLOR */
  u8 levelMin;   /* 0 = no min */
  u8 levelMax;   /* 0xFF = no max */
  u16 atkMin;    /* base ATK from card data; 0 = no min */
  u16 atkMax;    /* 0xFFFF = no max */
  u16 defMin;    /* base DEF; 0 = no min */
  u16 defMax;    /* 0xFFFF = no max */
  u16 cardId;    /* CARD_NONE = any */
  u32 typeMask;  /* HAS_TYPES: bit (1 << TYPE_*) for each allowed type; 0 otherwise */
  u8 idSet;      /* HAS_ID_SET: 1-based index into sEffectIdSets; 0 = none */
  const char *nameContains; /* NULL = any; matched with Duel_CardNameContains */
  /* PG25 trailing fields: a row that does not use them is written with the fields above only (the rest are zero). */
  u16 flags2;    /* EFFECT_FILTER2_* (16 bits from INF3: the Tuner keys take 0x100 and 0x200) */
  s8 levelRel;   /* LEVEL_REL_LAST: the offset from LAST CARD's Level (signed) */
  u16 subFilter;  /* DECK_LEVEL_REL: the index of the Deck sub-filter (sEffectFilters) */
};

/* One row of sEffectIdSets (generated): the sorted card ids of an id-set filter key, and how many. Row 0 is {NULL, 0}. */
struct EffectIdSet {
  const u16 *ids;
  u16 count;
};

/* LAST CARD of one script run: the card the latest step of the run that acted on a card (destroyed, discarded, banished or
 * returned; not a tribute) acted on. Its base stats (card data) are read when it is recorded, before the card moves. An
 * ON_BATTLE_DESTROYS run starts with the battle loser. stepRecorded is TRUE once the current step recorded its first card,
 * so a step that acts on several cards keeps the first; EffectSkeleton_RunStep clears it at the start of every step. */
struct EffectLastCard {
  /* PG25: the monster zone the card was Special Summoned to (SK_SPECIAL_SUMMON), so SK_BIND "target": "LAST_CARD" binds that
   * monster and no other copy of the same card. NULL for every other LAST CARD. Valid only while the card holds cardId. */
  struct DuelCard *zone;
  u16 cardId;      /* CARD_NONE = no last card */
  u8 owner;        /* fixed duelist that owned the card (DUEL_PLAYER / DUEL_OPPONENT); 0xFF with no card */
  u8 isMonster;    /* TRUE for a monster card */
  u16 atk;         /* base ATK */
  u16 def;         /* base DEF */
  u8 level;        /* base Level */
  u8 stepRecorded; /* TRUE once the current step has recorded its first card */
  /* PG26: the monster's final ATK / DEF when a tribute noted it (TributeNotingLastCard); 0 for every other LAST CARD. */
  u16 finalAtk;
  u16 finalDef;
  /* DT8b: the Synchro materials of a LAST CARD monster that was in a Synchro cell (EffectSynchroRecord_NoteInLastCard): the card ids,
   * their count and the fixed duelist that summoned it (0xFF = none). Zero / 0xFF for every other LAST CARD. */
  u16 materials[5];
  u8 materialCount;
  u8 materialOwner;
};

/* PRIOR COUNT of one script run: how many cards the run's latest card-acting step (destroy, banish, discard, return, send to
 * the GY, tribute) actually moved. The op that moves a card adds one to stepMoved; EffectSkeleton_RunStep clears stepMoved at
 * the start of every step and copies it to count after a card-acting step (0 when it moved none). A step that is not
 * card-acting leaves count as it was. Owned by the run, as EffectLastCard is (NULL in a context that only counts). */
struct EffectPriorCount {
  u16 count;     /* cards moved by the latest card-acting step of the run */
  u16 stepMoved; /* cards moved so far by the current step */
  /* PG20: the same two counts per turn duelist (index ACTIVE_DUELIST / INACTIVE_DUELIST), so "count": "PRIOR" with who BOTH
   * draws each duelist its own number (Card Destruction). Set by the card-acting steps that name the duelist they move from. */
  u16 countFor[2];
  u16 stepMovedFor[2];
};

/* Run context for one script execution (stack only — no RAM globals). */
struct EffectRunCtx {
  u8 controller;            /* turn-relative duelist: ACTIVE_DUELIST / INACTIVE_DUELIST */
  u16 cardId;               /* card that owns the effect */
  struct DuelCard *source;  /* zone of the owning card, may be NULL */
  /* "target": "ATTACKER" reads the attacker from the attack window (gTrapEffectData) unless attackerFromEvent is TRUE.
   * Then the monster is attacker (the event's dealing monster, TRAP_ON_DIRECT_DAMAGE_TAKEN), which may be NULL. */
  struct DuelCard *attacker;
  u8 attackerFromEvent;
  /* The event that started the run (EFFECT_EVENT_* payload), for "target": "EVENT" and who EVENT_CONTROLLER. eventZone is the
   * event's zone and eventCardId its card; the step checks the zone still holds that card. eventDuelist is turn-relative
   * (the event's fixed controller), or 0xFF when the event names no duelist. All NULL / CARD_NONE / 0xFF with no event. */
  struct DuelCard *eventZone;
  u16 eventCardId;
  u8 eventDuelist;
  /* TRUE when the event is EFFECT_EVENT_ON_BATTLED (PG23): a "target": "EVENT" step whose event card is gone from the field
   * (zone NULL) is then the card the battle sent to its owner's Graveyard (SK_BANISH takes it from there). */
  u8 eventBattled;
  /* The event's param (for an LP event, the LP change, |delta|). 0 with no event. Read by SK_CHANGE_LP "amount": EVENT. */
  u16 eventParam;
  /* LAST CARD storage, owned by the run (EffectOp_RunScript / EffectScript_RunAs keep it on the stack). NULL in a context
   * that only counts (the target gate): no step records there. The pointee is written by the steps, so the struct stays
   * const for them. */
  struct EffectLastCard *last;
  /* PRIOR COUNT storage, owned by the run like last. NULL in a context that only counts (the target gate). */
  struct EffectPriorCount *prior;
  /* The graveyard position of a GY trigger run (copied from EffectCtx.gyFixed / gyIndex); 0xFF when the run is not a
   * Graveyard trigger. */
  u8 gyFixed;
  u8 gyIndex;
  /* The fixed controller of the ON_SUMMON event that started the run, when that event is the owner's own summon (the
   * event's cardId is cardId), else 0xFF. SK_COIN reads it for the Light Barrier summon-coin choice (arcana_force_coin.c). */
  u8 summonFixed;
  /* DIE result (PG21): the latest SK_ROLL_DIE of the run (1..6), 0 before any roll. Owned by the run like last and prior (the
   * script runner keeps the byte on its stack); NULL in a context that only counts (the target gate, the filter match). */
  u8 *die;
  /* PG28 (Reasoning): the Level the run's SK_DECLARE_LEVEL declared (1..12), owned by the run like die; NULL, or 0 before the
   * declaration, in a context that does not declare. */
  u8 *declared;
  /* B1 (SK_STAT_DELTA "pick"): the monster the run's latest pick chose, owned by the run like die (EffectOp_RunScript keeps the
   * pointer on its stack). A "target": "PICKED" step (SK_BIND) reads it; NULL, or NULL pointee, when nothing was picked, and
   * NULL in a context that does not pick (the gates, the filter match). */
  struct DuelCard **picked;
};

/* PG28 (SK_DECLARE_LEVEL, effect_skeleton_declare.c): the Level the opponent declares. The human picks it with the Left / Right / A
 * picker (EffectDeclare_PlayerLevel); the AI, and any declaration with the text hidden, takes a random Level (EffectDeclare_RandomLevel). */
u8 EffectDeclare_PlayerLevel(void);
u8 EffectDeclare_RandomLevel(void);

/* Clears last to "no card". */
void EffectLastCard_Clear(struct EffectLastCard *last);
/* Sets last to cardId, owned by fixedOwner, with its base stats read from card data. CARD_NONE clears it. */
void EffectLastCard_Set(struct EffectLastCard *last, u16 cardId, u8 fixedOwner);
/* Clears prior to 0 and 0. */
void EffectPriorCount_Clear(struct EffectPriorCount *prior);

/* PG21 dice (effect_skeleton_dice.c). SK_ROLL_DIE: one roll of a six-sided die (1..6) into run->die and the popup "Die result: N"
 * (hidden in an AI simulation). Gate always passes. SK_DICE_DUEL (Dice Jar): both duelists roll (the active then the inactive),
 * ties roll again, and the loser takes the winner's roll x 500, or 6000 when the winner rolled a 6. Its gate always passes. */
enum DuelActionResult EffectSkeleton_RollDie(const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_DiceDuel(const struct EffectRunCtx *run);

/* PG21 timed rule locks (effect_timed_locks.c): SK_TIMED_LOCK sets the global RULE locks (NO_SPELLS, NO_TRAPS: both players) until
 * the turn boundary, which ends the End Phase of the turn it was set in. Stored in EWRAM gEffectTimedRuleLocks (AI-backed). Read by
 * Effect_GlobalRuleLocks (effect.c). Cleared by EffectTimedLocks_OnTurnBoundary and EffectTimedLocks_ResetAll (duel start). */
extern u64 gEffectTimedRuleLocks;
void EffectTimedLocks_Add(u64 rules);
u8 EffectTimedLocks_Has(u64 rule);
/* PG38: the timed locks of one fixed duelist (SK_TIMED_LOCK "who" SELF, gEffectTimedSelfLocks). */
void EffectTimedLocks_AddFor(u8 fixedDuelist, u64 rules);
u8 EffectTimedLocks_HasFor(u8 fixedDuelist, u64 rule);
void EffectTimedLocks_OnTurnBoundary(void);
void EffectTimedLocks_ResetAll(void);

/* PG30 timed grants (effect_timed_grants.c): SK_TIMED_GRANT (Charm of Shabti, HAND_IGNITION) gives the controller's monsters that
 * match a filter a RULE mask (CANNOT_BE_DESTROYED_BY_BATTLE) until the turn boundary. Per fixed duelist: the mask and the filter
 * index (sEffectFilters). Read by Effect_ZoneHasRule (effect.c) for a face-up monster, so the battle check sees it. AI-backed. */
extern u64 gEffectTimedGrantRules[2];
extern u16 gEffectTimedGrantFilter[2];
void EffectTimedGrant_Set(u8 fixedDuelist, u64 rules, u16 filter);
u8 EffectTimedGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule);
void EffectTimedGrants_ResetAll(void);

struct EffectScriptStep;

/* Const row of sEffectFilters, or NULL when out of range (effect_scripts.c). */
const struct EffectFilter *EffectFilter_Get(u16 index); /* u16 since DT5 (grant rows can index past 255) */

/* The RULE mask of an SK_BIND / SK_EQUIP step: sEffectStepRuleMasks[step->s0] (generated, effect_scripts_table.inc).
 * 0 when the index is out of range (effect_scripts.c). */
u64 EffectStep_RuleMask(const struct EffectScriptStep *step);
u8 EffectSkeleton_DeckToTopHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
/* PG31 SK_SWAP_DECK_GRAVEYARD (effect_skeleton_deck_gy.c): always passes the gate; the op needs who BOTH and Graveyard expansion. */
enum DuelActionResult EffectSkeleton_SwapDeckGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_DeckToTop(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

/* TRUE when cardId is in the id set setIndex (1-based, sEffectIdSets). A binary search of the sorted ids; 0 or an unknown
 * index is FALSE (effect_scripts.c). */
u8 EffectIdSet_Contains(u8 setIndex, u16 cardId);

/* TRUE when cardId (in zone, may be NULL for deck/graveyard entries) matches filter index. */
u8 EffectFilter_MatchCard(u16 filterIndex, u16 cardId, const struct DuelCard *zone,
                          const struct EffectRunCtx *run);

/* EffectFilter_MatchCard for the card that owns the effect (ownerCardId), with no source zone: an event filter or a grant
 * filter, which have no run. Only "except_self_name" reads the owner; exclude_self stays off as it is with a NULL run. */
u8 EffectFilter_MatchCardOwnedBy(u16 filterIndex, u16 cardId, const struct DuelCard *zone, u16 ownerCardId);

/* TRUE when a face-up grant row (sEffectGrantRows, generated) gives zone the rule: its Spell or Trap is face-up on the
 * field and not negated, zone is a face-up monster of the grant's who, and the grant's filter matches it. Zone-aware
 * only: a backrow or face-down zone is FALSE. Called by Effect_ZoneHasRule (effect_scripts.c). */
u8 EffectGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule);

/* SK_EQUIP (effect_skeleton_equip.c): the picked monster target gets the step's stages (a2) and is registered as equipped by
 * run->source (dynamic_equip.c), then the Spell turns face-up. DUEL_ACTION_NO_TARGET when the link cannot be made. */
enum DuelActionResult EffectSkeleton_EquipTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                 struct DuelCard *target);
/* TRUE when an active, face-up equip link (dynamic_equip.c) gives zone the rule through its Equip Spell's row (Effect_EquipRowOfCard).
 * Called by Effect_ZoneHasRule (effect.c), after the binding reader. */
u8 EffectEquip_ZoneHasRule(const struct DuelCard *zone, u64 rule);

enum DuelActionResult EffectSkeleton_RunStep(const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run);
u8 EffectSkeleton_IsSkeletonOp(u8 op);
/* TRUE when the run is a Spell Card's effect and zone is a monster on the field unaffected by Spells (Duel_ZoneIsImmuneToSpellFrom
 * with the run's fixed controller as the owner). Read by every op that picks, counts or stages a monster (effect_skeleton_ops.c). */
u8 EffectSkeleton_SpellSkipsZone(const struct DuelCard *zone, const struct EffectRunCtx *run);

/* Delayed destroy (SK_DESTROY_AT_END_PHASE), effect_skeleton_delayed.c. Index 0 = PLAYER_MONSTER_ROW,
 * 1 = OPPONENT_MONSTER_ROW, column = fixed column; CARD_NONE = empty slot. Allocated in
 * asm/ram_map_ewram.s. */
extern u16 gEffectDelayedDestroyIds[2][MAX_ZONES_IN_ROW];
/* Records the zones of one fixed duelist (DUEL_PLAYER / DUEL_OPPONENT) that match filter. Returns
 * DUEL_ACTION_OK if any zone was recorded, else DUEL_ACTION_NO_TARGET. Never blocks. */
enum DuelActionResult EffectSkeleton_RecordDelayedDestroy(u8 fixedDuelist, u16 filter,
                                                          const struct EffectRunCtx *run);
/* Destroys each recorded zone that still holds the recorded card, then clears every slot. Called at
 * the end phase (turn_effect_hooks.c and code_803F02C_hooks.c, the end-phase destroy call sites). */
void EffectSkeleton_RunDelayedDestroys(void);
/* INF3: SK_DESTROY_AT_END_PHASE a1 EFFECT_DESTROY_END_LAST ("target": "LAST_CARD"): the monster LAST CARD (the summoned one) is recorded
 * for the End Phase destroy, in its own cell. A cell that is cleared (the monster left the field) loses its record. */
#define EFFECT_DESTROY_END_LAST 0x01
void EffectSkeleton_ClearDelayedDestroyZone(const struct DuelCard *zone);
/* Clears every slot (duel start). */
void EffectSkeleton_ResetDelayedDestroys(void);
/* PG40 (Magical Scientist), effect_skeleton_delayed.c: the monsters a SK_SPECIAL_SUMMON return_to_extra_at_end put out. Same layout as
 * gEffectDelayedDestroyIds (row 0 = player monster row, CARD_NONE = empty). Allocated in asm/ram_map_ewram.s, AI-backed. */
extern u16 gEffectEndPhaseReturnIds[2][MAX_ZONES_IN_ROW];
/* Records the monster in zone (a fixed monster cell that the Special Summon just filled) for the End Phase return. */
void EffectSkeleton_RecordEndPhaseReturn(const struct DuelCard *zone);
/* TRUE while zone is recorded (the monster cannot attack the opponent directly). The id must still match the cell. */
u8 EffectSkeleton_EndPhaseReturnHolds(const struct DuelCard *zone);
/* Called when zone leaves the field (ClearZone, code_803F02C_hooks.c): drops its record. */
void EffectSkeleton_ForgetEndPhaseReturn(const struct DuelCard *zone);
/* End Phase: each recorded monster still in its cell goes to its owner's Extra Deck (the player's; the AI has no Extra Deck list,
 * so its monster just leaves the field), then every record is cleared. Called from TryActivatingTurnEffects__Replacement. */
void EffectSkeleton_RunEndPhaseReturns(void);
/* Clears every record (duel start). */
void EffectSkeleton_ResetEndPhaseReturns(void);
/* PG40 (De-Fusion), effect_skeleton_fusion_return.c. SK_RETURN_TO_EXTRA_DECK's act on a picked zone: the zone goes to its owner's
 * Extra Deck (the player's list; an AI monster just leaves the field). Returns DUEL_ACTION_OK when it did. */
enum DuelActionResult EffectSkeleton_ReturnMonsterToExtraDeck(struct DuelCard *zone);
/* SK_SPECIAL_SUMMON_MATERIALS gate and op: the Fusion Materials recorded for the run's LAST CARD (its recipe, concrete materials),
 * all in the controller's Graveyard, summoned together. Gate passes before a LAST CARD exists (the summon's gate decides). */
u8 EffectSkeleton_SummonMaterialsHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_SummonMaterials(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
/* PG40 (effect_skeleton_ops.c): LAST CARD note for a monster that stands in the first empty cell of summonTurn (cell < 0: none). */
void EffectSkeleton_NoteSummonedLast(const struct EffectRunCtx *run, u8 summonTurn, s8 cell);
/* Control switched until the End Phase (SK_TAKE_CONTROL until END_OF_TURN), effect_skeleton_control.c. Four slots: the fixed
 * cell the monster now holds, the card id, and the fixed duelist whose side it goes back to. Only a slot whose cell still holds
 * the id is returned. Slots are EWRAM (asm/ram_map_ewram.s). */
#define EFFECT_CONTROL_RETURN_SLOTS 4
extern u16 gEffectControlReturnIds[EFFECT_CONTROL_RETURN_SLOTS];
extern u16 gEffectControlReturnCells[EFFECT_CONTROL_RETURN_SLOTS]; /* low byte fixed row, high byte fixed column */
extern u8 gEffectControlReturnOwners[EFFECT_CONTROL_RETURN_SLOTS];
u8 EffectSkeleton_ControlReturnHasSlot(void);
u8 EffectSkeleton_RecordControlReturn(u8 fixedRow, u8 fixedCol, u16 cardId, u8 ownerFixed);
void EffectSkeleton_ResetControlReturns(void);
/* End Phase: returns each recorded monster that still holds its id to the side it came from (Duel_TakeControlZone); if that
 * row is full the monster goes to that duelist's graveyard. Clears the slots. */
void EffectSkeleton_RunControlReturns(void);
/* Records one fixed monster zone (SK_ATK_SCALE destroy_at_end_phase): its card id, to be destroyed at the End Phase if the
 * zone still holds it. FALSE for a zone that is not a fixed monster cell or is empty. Never blocks. */
u8 EffectSkeleton_RecordDelayedDestroyZone(const struct DuelCard *zone);

/* Target-bound rules (SK_BIND, src_custom/effect_system/effect_bind.c). A binding is made by a continuous
 * spell (the binder) on a face-up backrow zone, to one monster of either side (any face). Its rule bits are
 * read by Effect_ZoneHasRule for the target's zone. A binding is active while the binder zone still holds the
 * binder's card id face-up, the target zone still holds the target's card id, and the binder is not negated
 * by Imperial Order. Storage: gEffectBindings in EWRAM, one slot per backrow column (asm/ram_map_ewram.s). */
#define EFFECT_BIND_DESTROY_SELF 0x01 /* SK_BIND a2: destroy the binder when the target leaves the field */
/* SK_BIND a2 ("until": "END_OF_TURN"): the binding lasts until the turn boundary, whether or not the binder is still on the
 * field (a Trap that resolves and goes to the Graveyard keeps its binding). Cleared by EffectBind_OnTurnBoundary. */
#define EFFECT_BIND_UNTIL_END_OF_TURN 0x02
/* SK_BIND a2 ("until": "OPP_NEXT_2_TURNS", PG23, Harpie Lady #3): the target cannot have the rules during the next two turns of its
 * controller (the controller's End Phases count them down). Stored in gEffectMonsterLocks (not in gEffectBindings: the binder is a
 * monster, not a backrow card). Only with a target EVENT step. */
#define EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS 0x04
/* PG25 SK_BIND a2 ("target": "LAST_CARD"): the bound monster is the LAST CARD's zone (EffectLastCard.zone, the monster the run
 * Special Summoned). Tribute Doll binds the monster it summons. */
#define EFFECT_BIND_LAST_CARD 0x08
/* B1 SK_BIND a2 ("until": "TARGET_LEAVES"): a monster lock with no binder (Reptilianne Medusa, Forbidden-style rules on a monster):
 * the target keeps the rules while it stays in its cell (gEffectMonsterLocks, turnsLeft EFFECT_MONSTER_LOCK_UNTIL_LEFT). Target PICKED
 * only. */
#define EFFECT_BIND_UNTIL_TARGET_LEAVES 0x10
/* B1 SK_BIND a2 ("target": "PICKED"): the target is the zone the run's earlier SK_STAT_DELTA pick chose (run->picked). */
#define EFFECT_BIND_PICKED 0x20
/* INF20 SK_BIND a2 ("target": "LAST_CARD", "binder": false): the LAST CARD monster gets the rules as a monster lock with no binder card
 * (Instant Fusion: it cannot attack this turn). The lock is in gEffectMonsterLocks and ends at the turn boundary. A Spell that
 * leaves the field can bind this way, which a backrow binder cannot (EffectBind_Record). */
#define EFFECT_BIND_NO_BINDER 0x40
/* turnsLeft of a monster lock that ends only when its target leaves (EFFECT_BIND_UNTIL_TARGET_LEAVES); End Phases do not count it. */
#define EFFECT_MONSTER_LOCK_UNTIL_LEFT 0xFF
/* turnsLeft of a monster lock that ends at the next turn boundary (EFFECT_BIND_NO_BINDER, INF20): cleared by EffectBind_OnTurnBoundary. */
#define EFFECT_MONSTER_LOCK_UNTIL_TURN_END 0xFE
/* PG25 a1 bit of SK_TRIBUTE ("deck_level_rel" on its filter, Insect Imitation): the tributed monster is LAST CARD, so the Special
 * Summon after it can read its Level. Set by the generator only; 0x40 is clear of EFFECT_STEP_PICK (0x80) for a1. */
#define EFFECT_TRIBUTE_NOTE_LAST 0x40
/* PG25 SK_EXCAVATE_UNTIL a1 (EFFECT_STEP_A1_MASK): where the matched card goes. */
#define EFFECT_EXCAVATE_HAND   0 /* added to the controller's hand */
#define EFFECT_EXCAVATE_SUMMON 1 /* Special Summoned face-up in Attack Position */
/* PG28 (Reasoning): the matched card is Special Summoned face-up in Attack Position, unless the run's declared Level (SK_DECLARE_LEVEL)
 * is the card's Level: then the matched card goes to the Graveyard too. A card that cannot be Special Summoned (no free monster zone,
 * or ArchlordKristya's lock) goes to the Graveyard as the legacy Reasoning did. Needs SK_DECLARE_LEVEL before it in the same entry. */
#define EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED 2
/* PG25: TRUE for a monster that the hand placement refuses as special-summon-only (the list in code_8043EF4_hooks.c). Read by
 * EFFECT_FILTER_NORMAL_SUMMONABLE. */
u8 CardRequiresSpecialSummonOnly(u16 cardId);
/* PG25: TRUE when a face-up monster may attack the opponent directly because an END_OF_TURN SK_TAKE_CONTROL with "direct_attack" took
 * it (effect_skeleton_control.c). The player's and the AI's direct-attack checks both read it. */
u8 EffectSkeleton_TakenMonsterAttacksDirectly(const struct DuelCard *zone);
/* PG26: TRUE when the card is owned by its controller (not willChangeSides, not a control-return monster). Monster Recovery's filter. */
u8 EffectSkeleton_ZoneOwnedBySelf(const struct DuelCard *zone);

/* Records a binding from binder (a backrow zone) to target (a fixed monster zone). FALSE if either zone is not
 * a fixed zone of the right kind, or binder is not in a backrow. Does not flip the binder. */
u8 EffectBind_Record(struct DuelCard *binder, struct DuelCard *target, u64 rules, u8 flags);
/* TRUE if an active binding gives zone the EFFECT_RULE_* bit. Face-down zones count (a bound target). */
u8 EffectBind_ZoneHasRule(const struct DuelCard *zone, u64 rule);
/* ON_BATTLED SK_BIND (EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS): the target zone (a fixed monster cell) gets the rules for the next two turns of its
 * controller. Recorded during that controller's own turn it counts that turn's End Phase too (three), so the two turns are the
 * controller's next two. FALSE when the zone is not a fixed monster cell or is empty. */
u8 EffectBind_RecordMonsterLock(struct DuelCard *target, u64 rules, u8 flags);
/* TRUE while any turn-counted monster lock is active (AI attack-priority check). */
u8 EffectBind_HasMonsterTurnLock(void);
/* Clears every binding (duel start). */
void EffectBind_ResetAll(void);
/* Turn boundary: clears the EFFECT_BIND_UNTIL_END_OF_TURN bindings. */
void EffectBind_OnTurnBoundary(void);

/* Face-up for effects (effect_zone_state.c): TRUE for a face-up card, and for a card in a fixed monster
 * zone in attack position. An attack-position summon keeps isFaceUp 0 until the End Phase flip, so
 * isFaceUp alone is wrong for it. A Set (isDefending) and an empty or NULL zone are FALSE. */
u8 EffectZone_IsFaceUpForEffects(const struct DuelCard *zone);

/* Spell Counters (SK_ADD_COUNTER / SK_REMOVE_COUNTER), effect_counters.c. Monster zones only: index 0 =
 * PLAYER_MONSTER_ROW, 1 = OPPONENT_MONSTER_ROW, column = fixed column. Allocated in asm/ram_map_ewram.s.
 * A zone that is not a fixed monster zone (or is empty) has 0 counters. */
extern u8 gEffectZoneCounters[2][MAX_ZONES_IN_ROW];
u8 EffectCounters_Get(const struct DuelCard *zone);
/* Adds n counters, capped at max (0 = no cap, otherwise the cap is 1..127). Does nothing on a zone
 * that is not a fixed monster zone. The op counts the difference with EffectCounters_Get to size the stages. */
void EffectCounters_Add(struct DuelCard *zone, u8 n, u8 max);
/* Removes n counters. FALSE, and nothing removed, if the zone holds fewer than n. */
u8 EffectCounters_Remove(struct DuelCard *zone, u8 n);
/* TURN stages (SK_STAGE mode TURN / SELF_TURN), effect_turn_stages.c. A boost that lasts until the End Phase: a
 * table of { card id, signed stage amount } per fixed monster cell (index 0 = PLAYER_MONSTER_ROW, 1 =
 * OPPONENT_MONSTER_ROW, column = fixed column), in EWRAM (asm/ram_map_ewram.s). The permanent scan re-applies each
 * entry as a TEMP stage (EffectTurnStages_Reapply) while the cell still holds that card face-up. Nothing is recorded
 * or dropped during the AI batch simulation, which restores the board but not this table. */
extern u16 gEffectTurnStageIds[2][MAX_ZONES_IN_ROW];
extern s8 gEffectTurnStageAmounts[2][MAX_ZONES_IN_ROW];
/* Adds delta stages (signed) to the entry of zone's cell. The entry holds the card that the cell holds; a different
 * card id in the cell starts a new entry. Zero net stages clear the entry. Does not change tempStage. */
void EffectTurnStages_Add(const struct DuelCard *zone, s32 delta);
/* Re-applies every entry as a TEMP stage (after ResetTempStagesForAllCards). An entry whose cell no longer holds
 * its card face-up is dropped (outside the AI simulation). */
void EffectTurnStages_Reapply(void);
/* Clears the entry of a cell that is leaving the field (ClearZone). */
void EffectTurnStages_OnZoneLeave(const struct DuelCard *zone);
/* Clears every entry (turn boundary, duel start). */
void EffectTurnStages_ResetAll(void);

/* Special Summon marks (effect_special_summon.c): one flag per fixed monster cell, TRUE while the monster in it was Special
 * Summoned (any special mode, tokens included). Set where a monster is placed (InitMonsterZone, the hand placement, the
 * copy of a control switch); cleared when the cell is cleared (ClearZone) and at duel start (InitBoard). Allocated in
 * asm/ram_map_ewram.s as gEffectSpecialSummoned[2][MAX_ZONES_IN_ROW]. Only a fixed monster cell holds a mark. */
extern u8 gEffectSpecialSummoned[2][MAX_ZONES_IN_ROW];
/* TRUE if the zone is a fixed monster cell whose monster was Special Summoned. FALSE for NULL and for any other zone. */
u8 EffectSpecialSummon_Get(const struct DuelCard *zone);
/* Sets the mark of a fixed monster cell (special TRUE / FALSE). Does nothing for any other zone. */
void EffectSpecialSummon_Set(const struct DuelCard *zone, u8 special);
/* Clears every mark (duel start). */
void EffectSpecialSummon_ResetAll(void);

/* Clears one zone's counters. Called wherever a monster is placed on a zone (summons, hand placement). */
void EffectCounters_ResetZone(const struct DuelCard *zone);
/* Clears every zone's counters (duel start). */
void EffectCounters_ResetAll(void);

/* TRUE if the step can run with at least one target (non-targeting ops always TRUE). Counts only;
 * never picks a zone or opens a cursor. Used by EffectCond_SkeletonGate before a targeting effect. */
u8 EffectSkeleton_StepHasTarget(const struct EffectScriptStep *step,
                                const struct EffectRunCtx *run);
/* As above, for a step that runs after the earlier steps of its entry. monsterZoneFreed: an earlier step of the
 * same entry sent a monster of the controller's row to the GY (EffectSkeleton_StepFreesMonsterZone), so an
 * SK_SPECIAL_SUMMON into a full monster row still has a zone. */
u8 EffectSkeleton_StepHasTargetAfter(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                     u8 monsterZoneFreed);
/* INF14 (Oil): as above, with handFreed: an earlier step of the entry sent a hand card to the GY (EffectSkeleton_StepFreesHand), so a
 * Graveyard add into a full hand still has a slot. Only SK_ADD_FROM_GY (non-exact) reads it. */
u8 EffectSkeleton_StepHasTargetAfterHand(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                         u8 monsterZoneFreed, u8 handFreed);
/* INF22 (Shaddoll Beast): as above, with handAdded: the cards an earlier SK_DRAW / SK_SEARCH / SK_ADD_FROM_GY of the entry put in
 * the controller's hand (EffectSkeleton_StepHandAddCount), credited to a later unfiltered SELF hand gate (SK_DISCARD, SK_RETURN_TO_DECK). */
u8 EffectSkeleton_StepHasTargetAfterHands(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                          u8 monsterZoneFreed, u8 handFreed, u8 handAdded);
/* INF22: the controller's hand cards an entry step adds (SK_DRAW who SELF, SK_SEARCH, SK_ADD_FROM_GY); 0 for every other step. Counts only. */
u8 EffectSkeleton_StepHandAddCount(const struct EffectScriptStep *step);
/* INF14: TRUE if the step sends a card from the controller's hand to the GY (SK_DISCARD, SK_DISCARD_SELF). Counts only. */
u8 EffectSkeleton_StepFreesHand(const struct EffectScriptStep *step);
/* TRUE if the step would free a monster zone of the controller: SK_SEND_SELF_TO_GY of the owning card on the field in that
 * row, or SK_TRIBUTE with at least its count of tributable monsters in that row. FALSE for every other step. Counts only. */
u8 EffectSkeleton_StepFreesMonsterZone(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

/* SK_FUSION_SUMMON (effect_skeleton_fusion.c): a1 = zone mask of the materials (EFFECT_FUSION_FROM_*, a1 & EFFECT_STEP_A1_MASK),
 * s0 = EFFECT_FUSION_SEND or EFFECT_FUSION_BANISH, filter (on the Fusion result). Only in an ACTIVATE SPELL entry. The gate
 * counts the feasible recipes (Extra Deck gated for the player) and needs an empty monster zone; it changes nothing. */
#define EFFECT_FUSION_FROM_HAND 0x01
#define EFFECT_FUSION_FROM_FIELD 0x02
#define EFFECT_FUSION_FROM_GRAVEYARD 0x04
#define EFFECT_FUSION_SEND 0
#define EFFECT_FUSION_BANISH 1
u8 EffectSkeleton_FusionSummonHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_FusionSummon(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

/* Trigger guards (effect_skeleton_triggers.c): EffectCheckFn for the registry rows generated from
 * "trigger" entries in tools/effect_scripts_manifest.json. */
struct EffectCtx;
u8 EffectCond_SkeletonGate(struct EffectCtx *ctx);
u8 EffectCond_SkelSelfEvent(struct EffectCtx *ctx);
u8 EffectCond_SkelSelfSummoned(struct EffectCtx *ctx);
u8 EffectCond_SkelSelfSentToGy(struct EffectCtx *ctx);
u8 EffectCond_SkelStandby(struct EffectCtx *ctx);
u8 EffectCond_SkelAddedFromDeck(struct EffectCtx *ctx);
u8 EffectCond_SkelEndPhase(struct EffectCtx *ctx);
/* ON_END_PHASE with "turn": "BOTH" (PG21, Ectoplasmer): a face-up copy on either side, at each End Phase. */
u8 EffectCond_SkelEndPhaseBoth(struct EffectCtx *ctx);
/* Graveyard triggers (GY_STANDBY, GY_END_PHASE): the owner is in a Graveyard; the per-copy index is the copy's Graveyard
 * position. ON_TURN_STANDBY events only. Set ctx->gyFixed / gyIndex and run the target gate. */
u8 EffectCond_SkelGyStandby(struct EffectCtx *ctx);
u8 EffectCond_SkelGyEndPhase(struct EffectCtx *ctx);
u8 EffectCond_SkelOppActivate(struct EffectCtx *ctx);
u8 EffectCond_SkelPermanent(struct EffectCtx *ctx);
/* Monster event triggers (monsters only; a face-up copy on the field): any Spell activation (per copy), the battle this card
 * won, the battle damage this card dealt, and the opponent's summon (per copy, ON_OPP_SUMMON). Counts only. */
u8 EffectCond_SkelAnySpell(struct EffectCtx *ctx);
u8 EffectCond_SkelAnySentToGy(struct EffectCtx *ctx);  /* PG44 (Pandemonium) */
u8 EffectCond_SkelBattleDestroys(struct EffectCtx *ctx);
/* PG28 (Vampire Baby): ON_END_OF_BATTLE_PHASE, the card is a face-up monster of the turn duelist and that duelist has a remembered
 * battle kill (EffectBattlePhase_RememberedKill). ctx->zone is the monster. Then the target gate. */
u8 EffectCond_SkelEndOfBattlePhase(struct EffectCtx *ctx);
/* ON_BATTLED (PG23): the event names this card as the surviving monster (partnerRow / partnerCol), it is face-up for effects, the
 * event's flags match the row's summonMode bits (self_attacked, self_defense, opp_not_destroyed, opp_atk_lt_self_def), then the
 * target gate. ctx->zone is the monster. */
u8 EffectCond_SkelBattled(struct EffectCtx *ctx);
u8 EffectCond_SkelBattleDamage(struct EffectCtx *ctx);
u8 EffectCond_SkelOppSummon(struct EffectCtx *ctx);
/* ON_MY_SUMMON (Spell or Trap, stays_on_field): a Summon by the controller of a face-up copy of this card (per copy). The summon's
 * summon_mode, the summoned monster's tributes_min (the tribute record), then the target gate. */
u8 EffectCond_SkelMySummon(struct EffectCtx *ctx);
/* Attack triggers (monsters). ON_ATTACK_DECLARED: this card is the attack origin, the event's target matches the row's
 * event_filter (none for a direct attack, which then never matches), then the target gate. ON_ATTACKED: this card is the
 * event's defender, and the event's timing (before the battle or after damage) is the row's. */
u8 EffectCond_SkelAttackDeclared(struct EffectCtx *ctx);
/* INF20: TRAP_ON_ATTACK guard (the attacked monster matches an event_filter, when the entry has one). */
u8 EffectCond_SkelTrapAttack(struct EffectCtx *ctx);
u8 EffectCond_SkelAttacked(struct EffectCtx *ctx);
/* ON_FLIP (monsters): the event names this card (a Set turned face-up), then the target gate. */
u8 EffectCond_SkelSelfFlipped(struct EffectCtx *ctx);
/* The monster that declared the attack (the attack window's origin), while it is still on its cell. NULL otherwise. */
struct DuelCard *EffectSkeleton_AttackOriginZone(void);
/* Trap events (TRAP_ON_*): the trap is a copy of the owner in the backrow of the duelist the event names, Set or
 * stays_on_field (face-up, as TRAP_ON_MY_STANDBY needs). Counts only, no side effects. */
u8 EffectCond_SkelTrapOppTurnStart(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapMyStandby(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapMyDiscard(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapOppSpell(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapOppTrap(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapOppDraw(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapOppSummon(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapOppNormalDraw(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapMyDraw(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapBattleDamageDealt(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapDirectDamageTaken(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapDamageTaken(struct EffectCtx *ctx);
u8 EffectCond_SkelTrapAnySpell(struct EffectCtx *ctx);

/* effect_skeleton_pick.c: human picks one zone from candidates (count >= 1, <= EFFECT_SKEL_PICK_MAX)
 * with the duel cursor. origin (may be NULL) sets the scroll start and the cursor's return spot
 * (the first candidate's fixed cell when origin is off-board). Returns the chosen zone, or NULL
 * when the player cancels. Blocks until the pick is finished. */
struct DuelCard *EffectSkeleton_PlayerPickZone(struct DuelCard **candidates, u8 count,
                                               struct DuelCard *origin);
/* As EffectSkeleton_PlayerPickZone, but the cursor starts on candidates[0] (the first candidate is the controller's own monster
 * in HALVE_AND_GIVE, so the first pick is theirs by default). */
struct DuelCard *EffectSkeleton_PlayerPickZoneOwnFirst(struct DuelCard **candidates, u8 count, struct DuelCard *origin);
/* The same for the human's hand row (PLAYER_HAND, fixed row 4): the cursor starts on the first candidate and
 * returns the chosen hand zone, or NULL when cancelled. Candidates are DUEL_PLAYER hand zones
 * (ExpandedHand_GetPlayerHandZone). Blocks until the pick is finished. */
struct DuelCard *EffectSkeleton_PlayerPickHandCard(struct DuelCard **candidates, u8 count);
/* SK_ADD_FROM_GY pick (PG18, Salvage): the player picks one of the Graveyard indices (0 = bottom) in indices[0..count-1] from the
 * Graveyard menu. Returns the chosen index, or -1 when the player cancels. A single candidate is taken without the menu.
 * effect_skeleton_pick.c. */
s16 EffectSkeleton_PlayerPickGraveyardIndex(u8 fixedDuelist, const u8 *indices, u8 count);
/* B3 (Snake Rain): the human picks one of the Deck cards indices[] (the Deck menu, by card id); -1 on cancel. A single index is taken
 * without the menu. The AI never calls it (the first match is taken). */
s16 EffectSkeleton_PlayerPickDeckIndex(u8 fixedDuelist, const u8 *indices, u8 count);
/* picker SELF on who OPP (PG8): the human looks at the opponent's hand (the revealed hand, SelectExchangeHandCard) and picks one
 * card of handRow (gTurnHands[the opponent]). Returns the chosen zone; never NULL for a non-empty hand (no cancel). */
struct DuelCard *EffectSkeleton_PlayerPickOppHand(struct DuelCard **handRow);
/* The result screen after such a pick (ShowExchangeOpponentHandResult, waits for A). */
void EffectSkeleton_ShowOppHandResult(void);

/* The AI's pick from candidates (n >= 1, the cards of one hand or Deck menu): the highest base ATK monster, else the first card by
 * column (effect_skeleton_ops.c). Shared by the AI side of the PG20 hand and Deck picks. */
struct DuelCard *AiPickFromCandidates(struct DuelCard **candidates, u8 n);

/* ---- PG20 hand and Deck blocks (effect_skeleton_hand.c, effect_skeleton_deck_pick.c) ---- */
/* SK_SET_FROM_HAND (Dust Tornado): the controller may Set one hand card matching step->filter to the first empty Spell & Trap
 * zone. The human picks it (a cancel declines: NO_TARGET); the AI sets the first match by column. */
enum DuelActionResult EffectSkeleton_SetFromHand(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
/* SK_HAND_EXCHANGE (Exchange): both hands hold a card. Gate only. */
u8 EffectSkeleton_HandExchangeHasTarget(const struct EffectRunCtx *run);
/* SK_HAND_EXCHANGE: the human takes one card of the AI's hand (the revealed-hand pick), the AI takes its best card of the human's
 * hand (AiPickFromCandidates); both move at once. */
enum DuelActionResult EffectSkeleton_HandExchange(const struct EffectRunCtx *run);
/* SK_DECK_SELECT_OPP_PICK (Painful Choice): a2 cards from the controller's Deck, the Deck menu for the human and the AI's best
 * by heuristic for the AI. Gate: a2 undrawn cards and a free hand zone. */
u8 EffectSkeleton_DeckSelectOppPickHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_DeckSelectOppPick(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

/* ---- PG39 summon sources (effect_skeleton_extra.c) ---- */
/* TRUE for a SK_SPECIAL_SUMMON whose "from" is BANISHED or EXTRA_DECK (its own runtime and gate). */
u8 EffectSkeleton_SummonIsBanishedOrExtra(const struct EffectScriptStep *step);
/* Gate and runtime of those steps. BANISHED with who BOTH: the controller's list, then the opponent's, each into its own row. */
u8 EffectSkeleton_SummonBanishedOrExtraHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_SummonBanishedOrExtra(const struct EffectScriptStep *step, const struct EffectRunCtx *run);
/* extra_level_rel (EFFECT_FILTER2_EXTRA_LEVEL_REL): TRUE when the active Extra Deck holds a card that matches filterIndex with
 * lastCardId as LAST CARD. Used by the tribute candidate check, through EffectFilter_MatchCard. */
u8 ExtraHoldsWithLast(u16 filterIndex, u16 lastCardId, const struct EffectRunCtx *run);

#endif /* GUARD_EFFECT_SKELETON_H */
