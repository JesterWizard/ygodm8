#ifndef GUARD_EFFECT_H
#define GUARD_EFFECT_H

#include "global.h"
#include "duel_helpers.h"
#include "effect_events.h"
#include "effect_system.h"

/* YGOPRO-shaped effect registration in C (no Lua VM).
 * Each effect: type + code + condition/cost/target/operation.
 * Activate path and event path share this table. See effect-data-system.md.
 */

/* Non-event activate (spell/trap play, menu ignition). */
#define EFFECT_CODE_ACTIVATE 0xFF
/* GY_IGNITION rows (type ACTIVATE, kind ACTIVATED): a card in its owner's Graveyard activates from the GY viewer. The code keeps
 * them out of the field Effect menu and Effect_TryActivate / Effect_QueryShouldActivate (they read only EFFECT_CODE_ACTIVATE). */
#define EFFECT_CODE_GY_IGNITION 0xFE
/* HAND_IGNITION rows (type ACTIVATE, kind ACTIVATED): a card in its owner's hand activates from the hand (hand_ignition.c). The
 * code keeps them out of the field Effect menu and Effect_HasCardKind, as EFFECT_CODE_GY_IGNITION. */
#define EFFECT_CODE_HAND_IGNITION 0xFD
/* SPELL_IGNITION rows (type ACTIVATE, kind SPELL, PG31 Wave-Motion Cannon): the second activation of a charged face-up Continuous
 * Spell (ActivateSpellEffect, spell_effect_hooks.c). The code keeps them out of the ACTIVATE lookups (Effect_TryActivate). */
#define EFFECT_CODE_SPELL_IGNITION 0xFC

enum EffectType {
  EFFECT_TYPE_ACTIVATE = 0, /* creates resolve on play / menu */
  EFFECT_TYPE_TRIGGER,      /* event → optional UI later; for now auto-run */
  EFFECT_TYPE_CONTINUOUS,   /* event → silent apply (ATK boosts, field checks) */
  EFFECT_TYPE_COUNT
};

enum EffectFlag {
  EFFECT_FLAG_NONE = 0,
  EFFECT_FLAG_OPT = 1 << 0, /* EffectOpt gate + mark on successful op */
  EFFECT_FLAG_STAYS_ON_FIELD = 1 << 1, /* ACTIVATE SPELL that stays face-up after activation (stays_on_field) */
  EFFECT_FLAG_PER_COPY = 1 << 2, /* ON_STANDBY / ON_END_PHASE rows: run once per face-up copy on the side (copyIndex) */
  EFFECT_FLAG_WINDOW_ATTACK = 1 << 3, /* TRAP_ON_ATTACK rows (trap, ACTIVATE): offered only in the attack window (effect_trap_window.h) */
  EFFECT_FLAG_FIRES_WITHOUT_TARGET = 1 << 4, /* monster / Standby trigger rows whose guard skips the target gate (fires with no target, as before the gate) */
  EFFECT_FLAG_NEGATES_ATTACK = 1 << 5, /* TRAP_ON_ATTACK rows with SK_NEGATE_ATTACK: the window cancels the attack. Other window rows run after it goes on */
  EFFECT_FLAG_ATTACK_AFTER_DAMAGE = 1 << 6, /* ON_ATTACKED rows with "timing": "AFTER_DAMAGE": run after the battle, not before it */
  EFFECT_FLAG_MANUAL_TRAP = 1 << 7, /* ACTIVATE row of kind TRAP: the player activates the Set trap from their backrow (TRAP_MANUAL_ACTIVATE); never offered in a trap window */
  EFFECT_FLAG_OPTIONAL = 1 << 8, /* trigger row with "optional": true (ON_* / GY_* / Standby): the controller may decline it before its cost. The player is asked (Duel_PromptTwoOption); the AI or a hidden text decides (effect_optional.c) */
  EFFECT_FLAG_SET_COPY_ONLY = 1 << 9, /* TRAP_ON_OPP_DRAW / TRAP_ON_MY_DRAW rows with "copy": "SET": only a Set copy of the trap runs the row */
  EFFECT_FLAG_FACE_UP_COPY_ONLY = 1 << 10, /* TRAP_ON_OPP_DRAW / TRAP_ON_MY_DRAW rows with "copy": "FACE_UP": only a face-up copy runs the row */
  EFFECT_FLAG_OPTIONAL_EVENT_DECIDER = 1 << 11, /* optional ON_ANY_SPELL row with "decider": "EVENT_CONTROLLER" (PG24): the Spell's activator is asked, not the row's controller */
  EFFECT_FLAG_ONCE_PER_DUEL = 1 << 12, /* ACTIVATE row with "once_per_duel": true (PG31): each duelist may run it once per Duel (effect_once_per_duel.c) */
  EFFECT_FLAG_WINDOW_PROMPT = 1 << 13, /* PG36: TRAP_ON_ATTACK row with "prompt": true and no negation: run after the attack goes on (Effect_RunTrapAttackPassThrough), the controller is asked (EffectOptionalAccepts) */
  EFFECT_FLAG_ATTACKER_TRIBUTE = 1 << 14, /* PG36: TRAP_ON_ATTACK row with "attacker_tribute_summoned": true: the window opens only when the attacker was Tribute Summoned (tribute_summon_marks.c) */
  EFFECT_FLAG_OPTIONAL_OPP_DECIDER = 1 << 15, /* PG38 (Gilasaurus): optional ON_SUMMON row with "decider": "OPP": the row's controller's opponent is asked (EffectOptionalAccepts) */
};

/* Most copies a per-copy row visits: both backrows and both monster rows of one side (5 + 5 zones). */
#define EFFECT_PER_COPY_MAX (2 * MAX_ZONES_IN_ROW)

/* Passive rule flags of a monster (manifest "trigger": "RULE" entries). Bits of the u64 rules fields (EffectRuleRow,
 * EffectGrantRow, EffectEquipRow, EffectBinding, and the SK_BIND / SK_EQUIP step masks in sEffectStepRuleMasks).
 * Bits 0..30 are enum members. Bit 31 and up are "#define EFFECT_RULE_X ((u64)1 << n)" below the enum: ISO C wants an
 * enumerator to fit int, and an enumerator at bit 31 is negative and sign-extends to 64 bits (agbcc does the same).
 * The generator (check_rule_enum) enforces this split; a new flag needs no other edit beyond its name. */
enum EffectRule {
  EFFECT_RULE_PIERCING = 1 << 0,                    /* battle damage passes to the opponent */
  EFFECT_RULE_CANNOT_ATTACK = 1 << 1,               /* cannot declare an attack */
  EFFECT_RULE_EXTRA_ATTACK = 1 << 2,                /* may attack a second time */
  EFFECT_RULE_DIRECT_ATTACK = 1 << 3,               /* may attack directly */
  EFFECT_RULE_CANNOT_BE_DESTROYED_BY_BATTLE = 1 << 4,
  EFFECT_RULE_CANNOT_CHANGE_POSITION = 1 << 5,
  EFFECT_RULE_UNTARGETABLE_BY_SPELLS = 1 << 6,
  EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN = 1 << 7,       /* while face-up in its controller's monster row, no Trap may be activated */
  EFFECT_RULE_ATTACK_ONLY_IF_ALONE = 1 << 8,        /* attacks only when it is its controller's only card on the field and the hand is empty */
  EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY = 1 << 9,  /* EXTRA_ATTACK whose second attack needs an opposing monster (no direct second attack) */
  EFFECT_RULE_CANNOT_BE_ATTACKED = 1 << 12,         /* not a legal attack target (Effect_ZoneHasRule; read by Duel_CanAttackMonsterZone) */
  EFFECT_RULE_MUST_BE_ATTACKED = 1 << 13,           /* while face-up, the opponent's attacks must target it (a bound target, Duel_MonsterMayBeAttacked) */
  EFFECT_RULE_IMMUNE_TO_SPELLS = 1 << 14,           /* unaffected by any Spell Card (Spell effects skip it: skeleton candidates, legacy checks) while face-up */
  EFFECT_RULE_IMMUNE_TO_OPP_SPELLS = 1 << 15,       /* unaffected by the opponent's Spell Cards only (the Spell's fixed owner is not the zone's controller) while face-up */
  /* PG12 battle and summon rules (u32 bits 22..27). Flags with a value read EffectRuleRow.param (see Effect_CardRuleParam). */
  EFFECT_RULE_BATTLE_IMMUNE_VS_ATK_MIN = 1 << 22,   /* self; param = ATK: not destroyed by battle when the opposing battle monster's final ATK >= param (Obnoxious Celtic Guardian) */
  EFFECT_RULE_DOUBLE_DIRECT_BATTLE_DAMAGE = 1 << 24, /* self: battle damage this monster inflicts by a direct attack is doubled (Piranha Army) */
  EFFECT_RULE_BATTLE_DAMAGE_AS_EFFECT = 1 << 26,    /* self: battle damage this monster inflicts is effect damage (LP loss flagged EFFECT_EVENT_LP_EFFECT, no ON_BATTLE_DAMAGE) (Gravekeeper's Vassal) */
  EFFECT_RULE_NO_TRAPS = 1 << 10,                   /* global lock: while face-up, no OTHER Trap Card can be activated (both players), any card kind */
  EFFECT_RULE_NO_SPELLS = 1 << 11,                  /* global lock: while face-up, Spell Cards cannot be activated (both players), any card kind */
  /* PG5 global rules (u32 bits 16..20). Read by Effect_GlobalRuleActive / Effect_GlobalRuleAgainstDuelist (effect_global_rules.c);
   * a card on either side (monster or backrow) counts while it is face-up and its "while" holds. */
  EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN = 1 << 16,   /* both players: a monster cannot attack the turn it was Summoned (Vengeful Bog Spirit) */
  EFFECT_RULE_OPP_NO_TRAPS_IN_BATTLE_PHASE = 1 << 17, /* the opponent of the card's controller cannot activate Traps in the Battle Phase (Mirage Dragon) */
  EFFECT_RULE_OPP_DRAW_ONLY_IN_DRAW_PHASE = 1 << 18, /* the opponent of the card's controller draws only in a Draw Phase (Protector of the Sanctuary) */
  EFFECT_RULE_NO_TRIBUTES = 1 << 19,                /* both players: no card can be Tributed (Mask of Restrict) */
  EFFECT_RULE_ONE_ATTACK_PER_BATTLE_PHASE = 1 << 20, /* both players: only one monster can attack each turn (The Dark Door) */
  EFFECT_RULE_NO_SPELL_LP_COST = 1 << 21,           /* the controller of the face-up card does not pay LP to activate Spells (Spell Economics); own side only */
  EFFECT_RULE_BATTLE_IMMUNE_EQUAL_ATK = 1 << 23,    /* global, own side only: the controller's monsters are not destroyed by battle when both battle ATKs are equal (Kishido Spirit) */
  EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE = 1 << 25, /* global, both players; param = TYPE_*: battle damage to the controller of a monster of that type, from a battle involving it, is 0 (The Sanctuary in the Sky, a Field Spell) */
  EFFECT_RULE_SS_ONLY_ATTRIBUTE = 1 << 27,          /* global, both players; param = ATTRIBUTE_*: no monster may be Special Summoned unless its attribute is param (Barrier Statue of the Stormwinds) */
  /* PG16 cost rules (u32 bits 28..30). Read by the cost routines in effect_cost_rules.c; param = the amount (LP or cards). */
  EFFECT_RULE_ATTACK_COST_LP = 1 << 28,             /* global, both players; param = LP: the attacker pays param per source (every face-up copy, either side) to declare an attack (Toll; the sources stack) */
  EFFECT_RULE_ATTACK_COST_MILL_OPP = 1 << 29,       /* the opponent of the card's controller must mill param cards from the top of its Deck to declare an attack (Gravekeeper's Servant) */
  EFFECT_RULE_HAND_PLAY_COST_LP = 1 << 30,          /* global, both players; param = LP: the active duelist pays param per source to Normal Summon, Set or activate a card from the hand (Chain Energy; the sources stack) */
};
/* Flags at bit 31 and up. Write them as ((u64)1 << n) so the value is 64-bit. */
/* PG24 Berserk Gorilla: self; the controller must attack with this monster when it can. The player's End Turn is refused while
 * it can still attack (BMenuMain*, duel_opponent_hand_scroll_hooks.c), and the AI attacks with it first (ai_hooks.c). */
#define EFFECT_RULE_MUST_ATTACK ((u64)1 << 31)
/* PG30 Tornado Wall: the controller of a face-up card with this flag takes no battle damage (its own side: the monster and
 * backrow rows of the duelist, Effect_ControllerTakesNoBattleDamage in effect_global_rules.c). A global flag: a Trap (no grant). */
#define EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER ((u64)1 << 32)
/* PG32 Kaiser Colosseum: while the controller of a face-up card with this flag controls 1 or more monsters, the opponent cannot place a
 * monster that would make its monster count exceed the controller's (Effect_OpponentMonsterPlacementAllowed in effect_global_rules.c).
 * A global flag (both sides' cards), read by the monster placement sites; the cards already on the field are not affected. */
#define EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE ((u64)1 << 33)
/* PG33 Cat's Ear Tribe: self (zone flag); while this monster is face-up and the battle is in the opponent's turn, the opposing
 * battle monster's original ATK counts as 200 in the damage calculation (stages and the field modifier apply on top). Read by
 * TryApplyOppBattlerOriginalAtk200ToPendingAction (src_custom/effect_system/effect_opp_battler_atk.c) through Effect_ZoneHasRule. */
#define EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200 ((u64)1 << 34)
/* PG37 Horus the Black Flame Dragon LV4: self (zone flag); while this monster is face-up, control of it cannot switch: Brain Control,
 * Change of Heart, Creature Swap and the skeleton control-change ops refuse it (IsZoneImmuneToControlSwitch, card_passives/mataza_the_zapper.c). */
#define EFFECT_RULE_CANNOT_SWITCH_CONTROL ((u64)1 << 35)
/* PG38 Chaos Emperor Dragon - Envoy of the End: an SK_TIMED_LOCK "who" SELF lock (gEffectTimedSelfLocks). While it holds, the
 * controller activates no other card or effect (Spells, Traps, monster effects and the effect triggers of its cards): the checks in
 * IsCardActivationBlockedById, EffectPassesCondition and CanActivateMonsterEffect. Not a RULE flag on a card. */
#define EFFECT_RULE_NO_ACTIVATIONS ((u64)1 << 36)
/* PG43 Imperial Order: global (both sides, any face-up card); a Trap grants it. While face-up, every Spell Card's effect is
 * negated: the Spell checks call Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS) with the Spell's type (effect_global_rules.c,
 * Effect_SpellNegationOnField is the non-recursive form the rule readers use). A face-down copy does not count. */
#define EFFECT_RULE_NEGATE_SPELL_EFFECTS ((u64)1 << 37)
/* PG44 Pandemonium (a Field Spell): global (both sides). While face-up, neither player pays LP in a Standby Phase for an Archfiend
 * monster. The engine has no Archfiend Standby cost to waive (no card charges one), so no reader is wired yet. */
#define EFFECT_RULE_NO_ARCHFIEND_UPKEEP ((u64)1 << 38)

/* B1 (Ancient Gear Soldier): while this monster is the attacker, the opponent of its controller cannot activate Spell or Trap
 * Cards until the end of the Damage Step. A self-only zone flag, read on the attacker's zone (effect_attack_lock.c). */
#define EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP ((u64)1 << 39)
/* INF16 Power Filter: global (both sides, any face-up card); param = ATK. No monster with a printed ATK at or below the
 * largest param of the face-up sources may be Special Summoned (Effect_SpecialSummonBlockedByAtkMax, effect_global_rules.c). */
#define EFFECT_RULE_SS_BLOCK_ATK_MAX ((u64)1 << 40)
/* INF16 Evil HERO Infernal Sniper: zone flag (self, bind or grant), read while face-up (Effect_ZoneHasRule). While a Spell card is
 * resolving, Duel_DestroyZone refuses to destroy the monster. Only the destruction: targeting and other sends are not affected. */
#define EFFECT_RULE_CANNOT_BE_DESTROYED_BY_SPELLS ((u64)1 << 41)
/* INF23 Elemental HERO Wildheart: zone flag (self, bind or grant), read while face-up (Effect_ZoneHasRule). While a Trap card is
 * resolving (Duel_IsTrapEffectResolving), the monster is not a legal Trap target, Duel_DestroyZone and the skeleton destroy, return
 * and banish refuse it, and the Trap window does not target it (trap_effect_hooks.c). The approved text: unaffected by Trap effects. */
#define EFFECT_RULE_IMMUNE_TO_TRAPS ((u64)1 << 42)

/* "while" conditions (manifest "while" key, any scripts entry). sEffectWhileConds (generated, effect_registry.inc) holds
 * one struct EffectWhileCond per distinct condition; index 0 is EFFECT_WHILE_ALWAYS. Evaluated by Effect_WhileHolds.
 * param: FIELD_* for EFFECT_WHILE_FIELD, EFFECT_POS_ATTACK / EFFECT_POS_DEFENSE for EFFECT_WHILE_SELF_POSITION, the
 * minimum final ATK for EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN, 0 for the rest. */
enum {
  EFFECT_WHILE_ALWAYS = 0,
  EFFECT_WHILE_FIELD,
  EFFECT_WHILE_SELF_POSITION,
  EFFECT_WHILE_OPP_ONLY_DEFENSE,
  EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN,
  EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY,
  EFFECT_WHILE_OPP_TURN,
  EFFECT_WHILE_NO_OTHER_OWN_TYPE, /* PG24: param = TYPE_*; no other face-up monster of the owner's side has that type */
  EFFECT_WHILE_SUMMONED_OR_FLIPPED_THIS_TURN, /* PG24: the owner was Summoned or flipped face-up this turn (effect_global_rules.c) */
  EFFECT_WHILE_UMI_ON_FIELD, /* PG30 (Tornado Wall): Umi is on the field (the legacy FieldHasUmi test). param 1 = negated (not on the field) */
  EFFECT_WHILE_MARKED_GONE, /* PG32 (Mask of Dispel): the card the Mask marked is no longer in its cell (effect_mark_target.c); param 0 = gone */
  EFFECT_WHILE_BATTLE_KILLED_THIS_TURN, /* PG37 (Armed Dragon LV5, Horus LV4): the owner destroyed a monster by battle this turn (effect_cell_battle_kill.c) */
  EFFECT_WHILE_SUMMONED_BY_GB, /* GB1 (self_summoned_by_gb): the owner was Special Summoned by the effect of a Gladiator Beast (the legacy TAG_SS zone mark) */
  EFFECT_WHILE_BATTLED_THIS_TURN, /* GB1 (self_battled_this_turn): the owner attacked or was attacked this turn (the legacy battled zone mark, cleared at the turn start) */
  EFFECT_WHILE_SELF_SPECIAL_SUMMONED, /* GB2 (self_special_summoned): the owner's cell holds a Special Summoned monster (gEffectSpecialSummoned, effect_special_summon.c) */
  EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED, /* GB2 (self_summoned_by_gb_and_battled): both marks: summoned by a Gladiator Beast effect and battled this turn (Torax, Secutor) */
  EFFECT_WHILE_LP_HIGHER, /* B2 (lp_higher): the owner's controller's LP is above the opponent's (fixed LP slots, Effect_WhileHolds) */
  EFFECT_WHILE_LP_LOWER, /* B2 (lp_lower): the owner's controller's LP is below the opponent's */
  EFFECT_WHILE_SELF_BACKROW_FACE_DOWN, /* INF8 (self_backrow_face_down): the owner's side has a face-down card in its Spell & Trap zones */
  EFFECT_WHILE_SELF_CONTROLS_MONSTER, /* INF8 (self_controls_monster): param = filter index; the owner's side controls another monster matching it */
  EFFECT_WHILE_FIELD_NOT, /* INF9 (field_not): param = field index; true while gDuel.field is not that field (a FIELD_CUSTOM_* index too) */
  EFFECT_WHILE_SELF_CONTROLS_NO_MONSTER, /* INF9 (self_controls_no_monster): param = filter index; the owner's side controls no other monster matching it */
};

struct EffectWhileCond {
  u8 kind;  /* EFFECT_WHILE_* */
  u8 pad;
  u16 param;
};

/* One row of sEffectRuleRows (generated): a card, the EFFECT_RULE_* bits it has, and the while condition (index into
 * sEffectWhileConds) that all its bits share. Effect_ZoneHasRule and Effect_CardHasRule read a bit only while it holds. */
struct EffectRuleRow {
  u16 cardId;
  u64 rules;
  u8 whileCond;
  u16 param; /* the value of the rules that take one (ATK, TYPE_*, ATTRIBUTE_*); 0 when none. Read by Effect_CardRuleParam. */
};

/* One row of sEffectGrantRows (generated): a face-up Spell or Trap cardId gives rules to the face-up monsters of who
 * (relative to its controller) that the filter (an index into sEffectFilters) matches. Read by EffectGrant_ZoneHasRule. */
struct EffectGrantRow {
  u16 cardId;
  u8 who;    /* EFFECT_WHO_SELF / OPP / BOTH */
  u16 filter; /* index into sEffectFilters (u16 since DT5: the shared table passes 255 entries; grant rows only) */
  u64 rules; /* EFFECT_RULE_* bits granted */
  u8 whileCond; /* index into sEffectWhileConds: the grant counts only while it holds (B2; 0 = always). Last member. */
};

/* One row of sEffectEquipRows (generated, SK_EQUIP): an Equip Spell cardId gives the equipped monster stages stat stages
 * (1 = 500 ATK and DEF; the fixed count dynamic_equip.c keeps) and the EFFECT_RULE_* bits in rules. */
struct EffectEquipRow {
  u16 cardId;
  u8 stages;
  u64 rules;
};

/* One row of sEffectGyIgnitionRows (generated): a card with a GY_IGNITION entry, sorted by cardId. */
struct EffectGyIgnitionRow {
  u16 cardId;
};

/* One row of sEffectHandIgnitionRows (generated): a card with a HAND_IGNITION entry, sorted by cardId. */
struct EffectHandIgnitionRow {
  u16 cardId;
};

struct Effect;

struct EffectCtx {
  u16 cardId;
  u8 kind;
  u8 type;
  u8 code;
  const struct EffectEvent *event; /* NULL on ACTIVATE */
  struct DuelCard *zone;
  const struct Effect *effect; /* row being run */
  u8 copyIndex; /* EFFECT_FLAG_PER_COPY rows: 0-based face-up copy being checked; 0 otherwise */
  /* Graveyard trigger (GY_STANDBY / GY_END_PHASE): the fixed duelist whose Graveyard holds the owner, and the owner's index
   * there (0 = bottom). 0xFF for every other context. A guard that finds the owner sets them; ResolveController uses gyFixed. */
  u8 gyFixed;
  u8 gyIndex;
};

/* Distinct from EffectCondFn / EffectOpFn in effect_conditions.h / effect_ops.h. */
typedef u8 (*EffectCheckFn)(struct EffectCtx *ctx);
typedef enum DuelActionResult (*EffectResolveFn)(struct EffectCtx *ctx);

/* scriptIndex value meaning "no EffectScript table row; use EffectScript_Find". */
#define EFFECT_SCRIPT_INDEX_NONE 0xFFFF

struct Effect {
  u16 cardId;
  u8 kind;     /* EFFECT_KIND_* */
  u8 type;     /* EFFECT_TYPE_* */
  u8 code;     /* EFFECT_EVENT_* or EFFECT_CODE_ACTIVATE */
  u8 category; /* EFFECT_META_* */
  u16 flags;   /* EFFECT_FLAG_* (u16 for bit 8; offset 6 was padding before the function pointers, so the size is unchanged) */
  EffectCheckFn condition;
  EffectCheckFn cost;
  EffectCheckFn target;
  EffectResolveFn operation;
  u16 scriptIndex; /* index into sEffectScripts, or EFFECT_SCRIPT_INDEX_NONE */
};

/* Shared helpers for script-backed activate effects. */
u8 EffectCond_ScriptGate(struct EffectCtx *ctx);
enum DuelActionResult EffectOp_RunScript(struct EffectCtx *ctx);

/* True if card has any registered Effect (converted). */
u8 Effect_HasCard(u16 cardId);

/* True if any registered Effect row for cardId has this EFFECT_KIND_* (any type / code). */
u8 Effect_HasCardKind(u16 cardId, u8 kind);
/* PG24: TRUE when cardId has an ON_FLIP row with "flip_summon" (its face-down copy is flipped by the Effect command). */
u8 Effect_HasFlipSummonRow(u16 cardId);

/* Script row and run context (controller, source zone) that EffectOp_RunScript would use for ctx.
 * Lets a condition count targets before the operation runs. Returns FALSE if no script row. */
struct EffectScript;
struct EffectRunCtx;
u8 Effect_ScriptRunFor(struct EffectCtx *ctx, const struct EffectScript **outScript,
                       struct EffectRunCtx *run);

/* Activate: run ACTIVATE effects for cardId+kind (cond→cost→target→op). */
u8 Effect_TryActivate(u16 cardId, u8 kind);

/* TRUE if any registry row of cardId has EFFECT_FLAG_MANUAL_TRAP (a Trap the player activates from their backrow). */
u8 Effect_HasManualTrap(u16 cardId);
/* Manual Trap activation (TRAP_MANUAL_ACTIVATE): runs only the EFFECT_FLAG_MANUAL_TRAP rows of cardId, with ctx.zone
 * set to zone, so the controller and the face-up flip come from the zone's row. Returns EFFECT_DISPATCH_* (LEGACY when
 * cardId has no manual row). */
u8 Effect_TryActivateManualTrap(u16 cardId, struct DuelCard *zone);
/* Query for a manual Trap in zone: the MANUAL_TRAP rows' OPT and gate, with ctx.zone set to zone. Returns EFFECT_SHOULD_*. */
u8 Effect_QueryManualTrap(u16 cardId, struct DuelCard *zone);

/* Query: YES/NO/LEGACY for menu / shouldActivate. */
u8 Effect_QueryShouldActivate(u16 cardId, u8 kind);
/* The same query with the card's own zone named (a hand slot before the Spell leaves the hand, or its Spell zone). NULL = as above. */
u8 Effect_QueryShouldActivateAt(u16 cardId, u8 kind, struct DuelCard *zone);

/* GY_IGNITION rows (sEffectGyIgnitionRows, generated): TRUE if cardId has a GY_IGNITION row. */
u8 Effect_HasGyIgnition(u16 cardId);
/* Query for a Graveyard copy of cardId at gyIndex of fixedDuelist's Graveyard (0 = bottom): the GY_IGNITION rows' OPT and
 * gate, with ctx.gyFixed / gyIndex set. NO when the copy is not there. Returns EFFECT_SHOULD_*. */
u8 Effect_QueryGyIgnition(u16 cardId, u8 fixedDuelist, u8 gyIndex);
/* Runs the GY_IGNITION rows of the copy (same position as Effect_QueryGyIgnition). Returns EFFECT_DISPATCH_HANDLED only when the
 * operation ran (the cost paid, the steps done); CANCELLED when a pick was cancelled; LEGACY when nothing ran. */
u8 Effect_TryActivateGyIgnition(u16 cardId, u8 fixedDuelist, u8 gyIndex);

/* HAND_IGNITION rows (sEffectHandIgnitionRows, generated): TRUE if cardId has a HAND_IGNITION row. */
u8 Effect_HasHandIgnition(u16 cardId);
/* Query for a card of the active duelist's hand: handZone is its DuelCard (the hand zone holds cardId). NO when the zone is not
 * such a copy. Returns EFFECT_SHOULD_*. */
u8 Effect_QueryHandIgnition(u16 cardId, struct DuelCard *handZone);
/* Runs the HAND_IGNITION rows of the copy (same zone as Effect_QueryHandIgnition). Returns EFFECT_DISPATCH_HANDLED only when the
 * operation ran (the cost paid, the steps done); CANCELLED when a pick was cancelled; LEGACY when nothing ran. */
u8 Effect_TryActivateHandIgnition(u16 cardId, struct DuelCard *handZone);

/* SPELL_IGNITION rows (PG31): TRUE if cardId has a SPELL_IGNITION row. */
u8 Effect_HasSpellIgnition(u16 cardId);
/* "Charged" for a SPELL_IGNITION card (PG31, as the legacy Wave-Motion Cannon): the zone is face-up for effects and was activated
 * before (isLocked, set by the placement in ActivateSpellEffect). A face-down or newly placed copy is not charged. */
u8 Effect_SpellIgnitionCharged(const struct DuelCard *zone);
/* Runs the SPELL_IGNITION rows of a charged backrow copy (zone). Returns EFFECT_DISPATCH_HANDLED when a row ran, CANCELLED when a
 * pick was cancelled, LEGACY when none ran. */
u8 Effect_TryActivateSpellIgnition(u16 cardId, struct DuelCard *zone);

/* Event: run TRIGGER + CONTINUOUS effects whose code matches ev->type. */
void Effect_DispatchEvent(const struct EffectEvent *ev);

/* Category from first registered Effect for card, else legacy script/meta. */
u8 Effect_GetCategory(u16 cardId);

/* RULE table: EFFECT_RULE_* bits of cardId (0 if it has none). */
u64 Effect_CardRules(u16 cardId);

/* True if cardId has the rule. Card-wide: a face-down card still counts. A RULE row with a "while" condition counts only
 * while it holds, judged on the card's field zone (no zone: FALSE). Effect_ZoneHasRule is the zone-aware reader. */
u8 Effect_CardHasRule(u16 cardId, u64 rule);

/* Shared "while" check (effect.c): TRUE if condIndex (a whileCond index) holds for a row whose owner zone is ownerZone
 * (NULL when none) and whose owner is ownerController (turn-relative, ACTIVE_DUELIST / INACTIVE_DUELIST). */
u8 Effect_WhileHolds(u8 condIndex, const struct DuelCard *ownerZone, u8 ownerController);
/* GB1: TRUE when the while-table entry condIndex has the kind (EFFECT_WHILE_*). */
u8 Effect_WhileCondIsKind(u8 condIndex, u8 kind);

/* True if zone holds a face-up card with the rule, or an active target binding (SK_BIND, effect_bind.c) gives
 * the zone the rule, or a face-up grant (a Spell or Trap row with "grant", effect_scripts.c) covers the zone. NULL,
 * empty and face-down zones are FALSE, except for a bound target (a binding holds a face-down monster too). */
u8 Effect_ZoneHasRule(const struct DuelCard *zone, u64 rule);

/* The sEffectEquipRows row of an Equip Spell (SK_EQUIP) cardId, or NULL when cardId is not one (effect.c, binary search). */
const struct EffectEquipRow *Effect_EquipRowOfCard(u16 cardId);

/* TRUE if a face-up card other than exceptCardId has a global lock rule (EFFECT_RULE_NO_TRAPS / NO_SPELLS), on either
 * side of the field. Pass CARD_NONE for exceptCardId when no card is exempt. */
u8 Effect_GlobalRuleLocks(u64 rule, u16 exceptCardId);

/* TRUE if a face-up card on either side (monster or backrow, its "while" holds) has the global rule. A face-up Spell that
 * Imperial Order negates does not count. Effect_GlobalRuleAgainstDuelist: the same, but only a card of the side opposite
 * victimFixedDuelist (DUEL_PLAYER / DUEL_OPPONENT) counts, so the rule restricts that duelist (the OPP_* flags). */
u8 Effect_GlobalRuleActive(u64 rule);
u8 Effect_GlobalRuleAgainstDuelist(u64 rule, u8 victimFixedDuelist);

/* TRUE if a face-up card on fixedDuelist's own side (monster or backrow, its "while" holds) has the global rule. A Spell that
 * Imperial Order negates does not count. Only the duelist's own cards count (NO_SPELL_LP_COST: "you do not pay"). */
u8 Effect_GlobalRuleOfDuelist(u64 rule, u8 fixedDuelist);

/* The param of cardId's RULE row (0 when it has no row or no param). */
u16 Effect_CardRuleParam(u16 cardId);

/* Param readers over the active global sources (the face-up cards of both sides whose "while" holds, and the active Field
 * Spell): TRUE if some source with rule has param == value (Match), or param != value (Mismatch: the value breaks a
 * requirement of one source). */
u8 Effect_GlobalRuleParamMatch(u64 rule, u16 value);
u8 Effect_GlobalRuleParamMismatch(u64 rule, u16 value);

/* TRUE if a face-up global SS_ONLY_ATTRIBUTE source (both players) forbids cardId's Special Summon: a monster whose
 * attribute is not the source's param. Duel_CardCannotBeSpecialSummoned and Duel_BlocksExtraDeckSpecialSummon read it. */
u8 Effect_SpecialSummonBlockedByAttribute(u16 cardId);

/* INF16: the largest param of the face-up global sources of rule (0 if none). The sources are the same as the Match/Mismatch readers. */
u16 Effect_GlobalRuleMaxParam(u64 rule);

/* TRUE if a face-up global SS_BLOCK_ATK_MAX source (both players) forbids cardId's Special Summon: a monster whose printed ATK is at or
 * below the largest source param (Power Filter, param 1000). Duel_CardCannotBeSpecialSummoned and Duel_BlocksExtraDeckSpecialSummon read it. */
u8 Effect_SpecialSummonBlockedByAtkMax(u16 cardId);

/* PG16 param sums over the active global sources (the face-up cards of both sides whose "while" holds, and the active Field
* Spell): Effect_GlobalRuleParamSum adds the params (one per copy, so the LP costs stack); Effect_GlobalRuleMaxParamAgainst is the
* largest param of the cards on the side opposite victimFixedDuelist (0 if none; the mill count does not stack). */
u16 Effect_GlobalRuleParamSum(u64 rule);
u16 Effect_GlobalRuleMaxParamAgainst(u64 rule, u8 victimFixedDuelist);

/* True if cardId has a registry row with EFFECT_FLAG_STAYS_ON_FIELD (a continuous skeleton spell or trap). */
u8 Effect_CardStaysOnField(u16 cardId);

/* Attack window (IsTrapTriggered, gTrapWindowKind == TRAP_WINDOW_ATTACK): TRUE if cardId has a trap ACTIVATE row
 * with EFFECT_FLAG_WINDOW_ATTACK and EFFECT_FLAG_NEGATES_ATTACK whose OPT mark and gate pass. Counts only, no side effects. */
u8 Effect_TrapAttackWindowShouldActivate(u16 cardId);
/* The TRAP_ON_ATTACK rows of cardId without EFFECT_FLAG_NEGATES_ATTACK: run them (the attack went on). The caller sets
 * gTrapEffectData.trapZoneCol to the trap's zone first. TRUE if one ran. */
u8 Effect_RunTrapAttackPassThrough(u16 cardId);

/* Zone is leaving the field (called from ClearZone): clears the target bindings it ends and destroys the
 * binders that have EFFECT_BIND_DESTROY_SELF (effect_bind.c). Call before the zone is cleared. */
void Effect_OnZoneLeave(struct DuelCard *zone);

/* True if any of the 5 monster zones gTurnZones[turnRow][0..4] holds a face-up card with the rule. */
u8 Effect_RowHasRule(u8 turnRow, u64 rule);

#endif /* GUARD_EFFECT_H */
