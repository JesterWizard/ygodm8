#!/usr/bin/env python3
"""Phase 4b: JSON effect-script manifest → C tables + build-time Effect registry.

Source: tools/effect_scripts_manifest.json
Output: src_custom/generated/effect_scripts_table.inc   (EffectScript rows + step arrays)
        src_custom/generated/effect_registry.inc        (struct Effect rows, sorted by cardId,
                                                         event index, kind mask)

Hand-authored canActivate / afterSteps / condition / operation symbols stay in C; the
generator only emits step arrays, EffectScript rows and Effect rows (plus prototypes).

A script entry with "trigger" is a skeleton entry: the generator adds SHOW_TEXT / SK_DESTROY_SELF /
END and emits the registry row(s) for that trigger (TRIGGER_SPECS). Entries without "trigger" are
plain ACTIVATE script rows, as before.

A trigger ACTIVATE entry with kind TRAP is a manual Trap (TRAP_MANUAL_ACTIVATE): the player activates the Set
Trap from their own backrow, as a Set Spell. Its one row gets EFFECT_FLAG_MANUAL_TRAP, so only the player path
(Effect_TryActivateManualTrap / Effect_QueryManualTrap) runs it. The card must be a Trap Card with spellEffect 2
in tools/card_data_manifest.json (the generator refuses any other card).

A "RULE" entry gives a monster passive EFFECT_RULE_* flags. It has no steps and no script or registry
row. It fills sEffectRuleRows in effect_registry.inc, and it counts as one of the card's entries.

The registry index is computed here, at build time, so the runtime keeps no index
state in RAM or in the ROM-resident .append_data section.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import NamedTuple, Optional

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
OUT = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OUT_REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"

CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
CARD_STUBS_H = ROOT / "include" / "constants" / "custom_card_removed_stubs.h"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SYSTEM_H = ROOT / "include" / "effect_system.h"
EFFECT_H = ROOT / "include" / "effect.h"
CARD_DATA_MANIFEST = ROOT / "tools" / "card_data_manifest.json"

OP_ENUM = {
    "END": "EFFECT_SCRIPT_END",
    "SHOW_TEXT": "EFFECT_SCRIPT_SHOW_TEXT",
    "DRAW": "EFFECT_SCRIPT_DRAW",
    "CHANGE_LP": "EFFECT_SCRIPT_CHANGE_LP",
    "DESTROY_ALL_MONSTERS_ROW": "EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_ROW",
    "DESTROY_ACTIVATING_SPELL": "EFFECT_SCRIPT_DESTROY_ACTIVATING_SPELL",
    "OPT_REQUIRE": "EFFECT_SCRIPT_OPT_REQUIRE",
    "OPT_MARK": "EFFECT_SCRIPT_OPT_MARK",
    "REQUIRE_COND": "EFFECT_SCRIPT_REQUIRE_COND",
    "DESTROY_FIRST_BY_COND": "EFFECT_SCRIPT_DESTROY_FIRST_BY_COND",
    "BURN_THROUGH_TRAPS": "EFFECT_SCRIPT_BURN_THROUGH_TRAPS",
    "HEAL_THROUGH_TRAPS": "EFFECT_SCRIPT_HEAL_THROUGH_TRAPS",
    "DESTROY_INACTIVE_MONSTERS_THROUGH_TRAPS": "EFFECT_SCRIPT_DESTROY_INACTIVE_MONSTERS_THROUGH_TRAPS",
    "SEARCH_DECK_BY_ID": "EFFECT_SCRIPT_SEARCH_DECK_BY_ID",
    "DESTROY_ALL_MONSTERS_OF_TYPE": "EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_OF_TYPE",
    "DESTROY_ALL_IN_TURN_ROW": "EFFECT_SCRIPT_DESTROY_ALL_IN_TURN_ROW",
    "STEAL_LP_THROUGH_TRAPS": "EFFECT_SCRIPT_STEAL_LP_THROUGH_TRAPS",
    "UPSTART_THROUGH_TRAPS": "EFFECT_SCRIPT_UPSTART_THROUGH_TRAPS",
    "BOTH_PLAYERS_HEAL_THROUGH_TRAPS": "EFFECT_SCRIPT_BOTH_PLAYERS_HEAL_THROUGH_TRAPS",
    "DESTROY_ALL_HAND_EXCEPT_GODS": "EFFECT_SCRIPT_DESTROY_ALL_HAND_EXCEPT_GODS",
    "DESTROY_MONSTERS_FINAL_ATK_GTE": "EFFECT_SCRIPT_DESTROY_MONSTERS_FINAL_ATK_GTE",
    "DESTROY_HIGHEST_ATK_IN_ROW": "EFFECT_SCRIPT_DESTROY_HIGHEST_ATK_IN_ROW",
    "BURN_PER_OPP_HAND_CARD": "EFFECT_SCRIPT_BURN_PER_OPP_HAND_CARD",
    "FACE_UP_MONSTERS_IN_ROW": "EFFECT_SCRIPT_FACE_UP_MONSTERS_IN_ROW",
    "FACE_UP_HAND": "EFFECT_SCRIPT_FACE_UP_HAND",
    "DECREMENT_PERM_STAGE_ROW": "EFFECT_SCRIPT_DECREMENT_PERM_STAGE_ROW",
    "RESET_NEGATIVE_PERM_STAGE_ROW": "EFFECT_SCRIPT_RESET_NEGATIVE_PERM_STAGE_ROW",
    "APPLY_STOP_DEFENSE": "EFFECT_SCRIPT_APPLY_STOP_DEFENSE",
    "ACTIVATE_CONTINUOUS_ZONE": "EFFECT_SCRIPT_ACTIVATE_CONTINUOUS_ZONE",
    "MILL_DECK_DIFFERENCE_TO_OPP": "EFFECT_SCRIPT_MILL_DECK_DIFFERENCE_TO_OPP",
    "DESTROY_ACTIVE_MONSTERS_BURN_PER_THROUGH_TRAPS": "EFFECT_SCRIPT_DESTROY_ACTIVE_MONSTERS_BURN_PER_THROUGH_TRAPS",
    # Skeleton ops (include/effect_skeleton.h): controller-relative, optional filter.
    "SK_DRAW": "EFFECT_SCRIPT_SK_DRAW",
    "SK_CHANGE_LP": "EFFECT_SCRIPT_SK_CHANGE_LP",
    "SK_MILL": "EFFECT_SCRIPT_SK_MILL",
    "SK_DISCARD": "EFFECT_SCRIPT_SK_DISCARD",
    "SK_DESTROY": "EFFECT_SCRIPT_SK_DESTROY",
    "SK_RETURN_TO_HAND": "EFFECT_SCRIPT_SK_RETURN_TO_HAND",
    "SK_BANISH": "EFFECT_SCRIPT_SK_BANISH",
    "SK_SEARCH": "EFFECT_SCRIPT_SK_SEARCH",
    "SK_ADD_FROM_GY": "EFFECT_SCRIPT_SK_ADD_FROM_GY",
    "SK_SPECIAL_SUMMON": "EFFECT_SCRIPT_SK_SPECIAL_SUMMON",
    "SK_STAGE": "EFFECT_SCRIPT_SK_STAGE",
    "SK_STAGE_PER_COUNT": "EFFECT_SCRIPT_SK_STAGE_PER_COUNT",
    "SK_DESTROY_AT_END_PHASE": "EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE",
    "SK_ADD_COUNTER": "EFFECT_SCRIPT_SK_ADD_COUNTER",
    "SK_REMOVE_COUNTER": "EFFECT_SCRIPT_SK_REMOVE_COUNTER",
    "SK_BIND": "EFFECT_SCRIPT_SK_BIND",
    "SK_DESTROY_SELF": "EFFECT_SCRIPT_SK_DESTROY_SELF",
    "SK_NEGATE_ATTACK": "EFFECT_SCRIPT_SK_NEGATE_ATTACK",
    "SK_TRIBUTE": "EFFECT_SCRIPT_SK_TRIBUTE",
    "SK_SEND_SELF_TO_GY": "EFFECT_SCRIPT_SK_SEND_SELF_TO_GY",
    "SK_REQUIRE": "EFFECT_SCRIPT_SK_REQUIRE",
    "SK_CHANGE_POSITION": "EFFECT_SCRIPT_SK_CHANGE_POSITION",
    "SK_TOKEN": "EFFECT_SCRIPT_SK_TOKEN",
    "SK_ATK_SCALE": "EFFECT_SCRIPT_SK_ATK_SCALE",
    "SK_NEGATE": "EFFECT_SCRIPT_SK_NEGATE",
    "SK_COIN": "EFFECT_SCRIPT_SK_COIN",
    "SK_CHOICE": "EFFECT_SCRIPT_SK_CHOICE",
    "SK_SELECT": "EFFECT_SCRIPT_SK_SELECT",
    "SK_NO_EFFECT_DAMAGE_THIS_TURN": "EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN",
    "SK_RETURN_TO_DECK": "EFFECT_SCRIPT_SK_RETURN_TO_DECK",
    "SK_CHANGE_LP_PER_COUNT": "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT",
    "SK_FUSION_SUMMON": "EFFECT_SCRIPT_SK_FUSION_SUMMON",
    "SK_EQUIP": "EFFECT_SCRIPT_SK_EQUIP",
    "SK_SKIP_DRAW_PHASE": "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE",
    "SK_TAKE_CONTROL": "EFFECT_SCRIPT_SK_TAKE_CONTROL",
    "SK_SWAP_CONTROL": "EFFECT_SCRIPT_SK_SWAP_CONTROL",
    "SK_BANISH_SELF_FROM_GY": "EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY",
    "SK_STAT_DELTA": "EFFECT_SCRIPT_SK_STAT_DELTA",
    "SK_STAT_COPY": "EFFECT_SCRIPT_SK_STAT_COPY",
    "SK_EXTRA_NORMAL_SUMMON": "EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON",
    "SK_DISCARD_SELF": "EFFECT_SCRIPT_SK_DISCARD_SELF",
    "SK_END_BATTLE_PHASE": "EFFECT_SCRIPT_SK_END_BATTLE_PHASE",
    "SK_WIN_COUNTDOWN": "EFFECT_SCRIPT_SK_WIN_COUNTDOWN",
    "SK_SET_FROM_HAND": "EFFECT_SCRIPT_SK_SET_FROM_HAND",
    "SK_HAND_EXCHANGE": "EFFECT_SCRIPT_SK_HAND_EXCHANGE",
    "SK_DECK_SELECT_OPP_PICK": "EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK",
    "SK_ROLL_DIE": "EFFECT_SCRIPT_SK_ROLL_DIE",
    "SK_DICE_DUEL": "EFFECT_SCRIPT_SK_DICE_DUEL",
    "SK_TIMED_LOCK": "EFFECT_SCRIPT_SK_TIMED_LOCK",
    "SK_EXCAVATE_UNTIL": "EFFECT_SCRIPT_SK_EXCAVATE_UNTIL",
    "SK_SET_LP": "EFFECT_SCRIPT_SK_SET_LP",
    "SK_DECLARE_LEVEL": "EFFECT_SCRIPT_SK_DECLARE_LEVEL",
    "SK_NOTE_BATTLE_KILL": "EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL",
    "SK_DECK_TO_TOP": "EFFECT_SCRIPT_SK_DECK_TO_TOP",
    "SK_SWAP_ATK_DEF": "EFFECT_SCRIPT_SK_SWAP_ATK_DEF",
    "SK_TIMED_GRANT": "EFFECT_SCRIPT_SK_TIMED_GRANT",
    "SK_SWAP_DECK_GRAVEYARD": "EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD",
    "SK_MARK_TARGET": "EFFECT_SCRIPT_SK_MARK_TARGET",
    "SK_LOCK_ZONES": "EFFECT_SCRIPT_SK_LOCK_ZONES",
    "SK_LEVEL_DELTA_HAND_TURN": "EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN",
    "SK_SEND_FIELD_CARD_TO_GY": "EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY",
    "SK_SEND_ALL_TO_GY": "EFFECT_SCRIPT_SK_SEND_ALL_TO_GY",
    # PG40 (De-Fusion): appended after SK_SEND_ALL_TO_GY.
    "SK_RETURN_TO_EXTRA_DECK": "EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK",
    "SK_SPECIAL_SUMMON_MATERIALS": "EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS",
    # PG42 (Guardian Eatos, Deck Destruction Virus): appended after SK_SPECIAL_SUMMON_MATERIALS.
    "SK_SEND_LINKED_EQUIP_TO_GY": "EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY",
    "SK_TIMED_WATCH": "EFFECT_SCRIPT_SK_TIMED_WATCH",
    "SK_PAY_OR_DESTROY_SELF": "EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF",
    "SK_REVERT_FIELD": "EFFECT_SCRIPT_SK_REVERT_FIELD",
    "SK_COPY_SPELL_FROM_OPP_GY": "EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY",
    # GB1 (appended after SK_COPY_SPELL_FROM_OPP_GY).
    "SK_RETURN_SELF_TO_DECK": "EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK",
    # B3 (Thunder End Dragon's cost; Snake Rain's send): appended after SK_RETURN_SELF_TO_DECK.
    "SK_DETACH_MATERIAL": "EFFECT_SCRIPT_SK_DETACH_MATERIAL",
    "SK_SEND_FROM_DECK": "EFFECT_SCRIPT_SK_SEND_FROM_DECK",
    # INF5 (appended after SK_SEND_FROM_DECK).
    "SK_SET_FROM_DECK": "EFFECT_SCRIPT_SK_SET_FROM_DECK",
}

# Legacy ops take only these step keys; skeleton ops take the keys in SKELETON_SPECS.
LEGACY_STEP_KEYS = frozenset({"op", "a0", "a1", "a2", "s0"})

KIND_ENUM = {
    "SPELL": "EFFECT_KIND_SPELL",
    "TRAP": "EFFECT_KIND_TRAP",
    "ACTIVATED": "EFFECT_KIND_ACTIVATED",
    "PERMANENT": "EFFECT_KIND_PERMANENT",
    "TURN": "EFFECT_KIND_TURN",
}

META_ENUM = {
    "NONE": "EFFECT_META_NONE",
    "DRAW": "EFFECT_META_DRAW",
    "DESTROY": "EFFECT_META_DESTROY",
    "BURN": "EFFECT_META_BURN",
    "SEARCH": "EFFECT_META_SEARCH",
    "HEAL": "EFFECT_META_HEAL",
}

# Effect rows: "type" key → C enum name (EFFECT_TYPE_* in include/effect.h).
TYPE_ENUM = {
    "ACTIVATE": "EFFECT_TYPE_ACTIVATE",
    "TRIGGER": "EFFECT_TYPE_TRIGGER",
    "CONTINUOUS": "EFFECT_TYPE_CONTINUOUS",
}

# Effect rows: "flags" entries → C enum name (EFFECT_FLAG_* in include/effect.h).
FLAG_ENUM = {
    "OPT": "EFFECT_FLAG_OPT",
}

# Activate code: "ACTIVATE" in the manifest → EFFECT_CODE_ACTIVATE (include/effect.h).
ACTIVATE_CODE_KEY = "ACTIVATE"
ACTIVATE_CODE_C = "EFFECT_CODE_ACTIVATE"
# GY_IGNITION rows carry EFFECT_CODE_GY_IGNITION (type ACTIVATE): the code keeps them out of the field menu (effect.c).
GY_IGNITION_TRIGGER = "GY_IGNITION"
GY_IGNITION_CODE_KEY = "GY_IGNITION"
GY_IGNITION_CODE_C = "EFFECT_CODE_GY_IGNITION"
# HAND_IGNITION rows carry EFFECT_CODE_HAND_IGNITION (type ACTIVATE): the code keeps them out of the field menu (effect.c).
HAND_IGNITION_TRIGGER = "HAND_IGNITION"
HAND_IGNITION_CODE_KEY = "HAND_IGNITION"
HAND_IGNITION_CODE_C = "EFFECT_CODE_HAND_IGNITION"
# PG31 (Wave-Motion Cannon): SPELL_IGNITION rows (type ACTIVATE, kind SPELL, stays_on_field) run when the face-up Continuous Spell is
# activated again from its backrow (ActivateSpellEffect, effect.c). The code keeps them out of the ACTIVATE lookups.
SPELL_IGNITION_TRIGGER = "SPELL_IGNITION"
SPELL_IGNITION_CODE_KEY = "SPELL_IGNITION"
SPELL_IGNITION_CODE_C = "EFFECT_CODE_SPELL_IGNITION"

# Shared helpers declared in include/effect.h; never re-prototyped in the registry.
SHARED_REGISTRY_SYMBOLS = frozenset({"EffectCond_ScriptGate", "EffectOp_RunScript"})

_C_COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
_IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
_HEX_DEFINE_RE = re.compile(
    r"^\s*#define\s+([A-Za-z_]\w*)\s+0x([0-9A-Fa-f]+)\s*(?:/[*/].*)?$"
)
_STUB_DEFINE_RE = re.compile(
    r"^\s*#define\s+([A-Za-z_]\w*)\s+\(\s*0xE000\s*\+\s*(\d+)\s*\)\s*(?:/[*/].*)?$"
)


def bool_c(v: bool | int | None) -> str:
    if v is True or v == 1:
        return "TRUE"
    return "FALSE"


WHO_ENUM = {"SELF": "EFFECT_WHO_SELF", "OPP": "EFFECT_WHO_OPP", "BOTH": "EFFECT_WHO_BOTH"}

ZONE_ENUM = {
    "MONSTERS": "EFFECT_ZONE_MONSTERS",
    "SPELL_TRAP": "EFFECT_ZONE_SPELL_TRAP",
    "FIELD": "EFFECT_ZONE_FIELD",
    "HAND": "EFFECT_ZONE_HAND",
    "DECK": "EFFECT_ZONE_DECK",
    "GRAVEYARD": "EFFECT_ZONE_GRAVEYARD",
    # PG39: the two SK_SPECIAL_SUMMON sources added after GRAVEYARD (effect_skeleton.h, enum EffectZone).
    "BANISHED": "EFFECT_ZONE_BANISHED",
    "EXTRA_DECK": "EFFECT_ZONE_EXTRA_DECK",
}

# a1 of SK_STAGE (effect_skeleton.h EFFECT_STAGE_*). TURN / SELF_TURN are TEMP stages that the permanent scan
# re-applies until the End Phase (effect_turn_stages.c). SELF_* modes change the owning card only.
STAGE_MODE = {"PERM": 0, "TEMP": 1, "SELF_PERM": 2, "SELF_TEMP": 3, "TURN": 4, "SELF_TURN": 5}
SELF_STAGE_MODES = frozenset({"SELF_PERM", "SELF_TEMP", "SELF_TURN"})
# Modes of a "target" step (ATTACKER, EVENT) and of a "pick" step: the monsters-of-who modes. TURN is accepted wherever
# TEMP is.
MONSTER_STAGE_MODES = frozenset({"PERM", "TEMP", "TURN"})
# Modes that take include_face_down (monsters of who, not the owning card).
FACE_DOWN_STAGE_MODES = frozenset({"PERM", "TEMP", "TURN"})


# Spell Counter ops: act on the owning card only (no who, no filter).
COUNTER_OPS = frozenset({"SK_ADD_COUNTER", "SK_REMOVE_COUNTER"})

# "pick": true ops. a1 gets EFFECT_STEP_PICK (0x80) OR-ed in; the runtime masks it off.
# SK_DISCARD (who SELF, or who OPP with picker) picks from the hand row; SK_TRIBUTE picks one of the controller's monsters.
# SK_RETURN_TO_DECK (who OPP with picker, PG8) picks from the opponent's hand.
PICK_OPS = frozenset({"SK_DESTROY", "SK_RETURN_TO_HAND", "SK_BANISH", "SK_STAGE", "SK_DISCARD", "SK_RETURN_TO_DECK", "SK_TRIBUTE", "SK_SPECIAL_SUMMON",
                      "SK_CHANGE_POSITION", "SK_ATK_SCALE", "SK_ADD_FROM_GY", "SK_SEARCH", "SK_SELECT"})
# SK_DRAW "to_hand_size" (s0): the hand size the draw stops at (1..TO_HAND_SIZE_MAX).
TO_HAND_SIZE_MAX = 20

# SK_CHANGE_POSITION "position" (a1, EFFECT_POS_* in effect_skeleton.h). ATTACK / DEFENSE / TOGGLE change face-up field
# monsters only; a monster already in the asked position is not a target (ATTACK / DEFENSE). TOGGLE flips each one.
# FACE_DOWN_DEFENSE (Book of Moon) targets face-up monsters and sets them face-down in Defense Position. FACE_UP_ATTACK /
# FACE_UP_DEFENSE (Book of Taiyou) target face-down monsters and flip them face-up into that position (ON_FLIP fires).
# The values 3..5 are new; 0..2 are unchanged. The four that change a monster every scan are refused in PERMANENT entries.
POSITION_ENUM = {"ATTACK": "EFFECT_POS_ATTACK", "DEFENSE": "EFFECT_POS_DEFENSE", "TOGGLE": "EFFECT_POS_TOGGLE",
                 "FACE_DOWN_DEFENSE": "EFFECT_POS_FACE_DOWN_DEFENSE", "FACE_UP_ATTACK": "EFFECT_POS_FACE_UP_ATTACK",
                 "FACE_UP_DEFENSE": "EFFECT_POS_FACE_UP_DEFENSE"}
POSITION_PERMANENT_REFUSED = ("TOGGLE", "FACE_DOWN_DEFENSE", "FACE_UP_ATTACK", "FACE_UP_DEFENSE")
# SK_TOKEN "position" (a1): the two positions a token can be summoned in. count 1..TOKEN_COUNT_MAX.
TOKEN_POSITION_ENUM = {"ATTACK": "EFFECT_POS_ATTACK", "DEFENSE": "EFFECT_POS_DEFENSE"}
TOKEN_COUNT_MAX = 5
# "exact": true (cost steps, numeric count, who SELF): the step needs at least count matches, else it does nothing
# (s0 = EFFECT_STEP_EXACT). Only these ops take it.
# SK_ADD_FROM_GY (PG18, Salvage) is exact too: it has no who, so its gate is the controller's Graveyard and hand room.
# INF9 (Moray of Greed): SK_RETURN_TO_DECK is exact for the controller's own hand only (zone HAND, who SELF, numeric count).
EXACT_OPS = frozenset({"SK_BANISH", "SK_DISCARD", "SK_ADD_FROM_GY", "SK_RETURN_TO_DECK"})
# INF9: the most hand cards one SELF hand pick of SK_RETURN_TO_DECK takes (exact count 1..N, effect_skeleton_ops.c).
RETURN_HAND_PICK_MAX = 2
# SK_ADD_FROM_GY pick: the most cards one pick step chooses (effect_skeleton_ops.c SK_ADD_FROM_GY_CHOICE_MAX).
ADD_FROM_GY_PICK_MAX = 5
# PG9 "cost": true on SK_CHANGE_LP (who SELF, a negative amount or "HALF") and on SK_REQUIRE lp_min (the LP minimum of the cost
# step right after it). Only a Spell Card's ACTIVATE entry may carry one. The cost step is encoded as a2 = EFFECT_LP_COST_FLAG; the
# require's lp_min as a1 = EFFECT_REQ_LP_MIN_COST. Both are waived under NO_SPELL_LP_COST (effect_skeleton_ops.c).
COST_LP_CHANGE_OP = "SK_CHANGE_LP"
COST_LP_CHANGE_FLAG_C = "EFFECT_LP_COST_FLAG"
COST_LP_REQUIRE_C = "EFFECT_REQ_LP_MIN_COST"

# SK_CHANGE_LP "amount": "HALF" (who SELF only): the duelist loses half the LP they have, rounded down.
# Encoded as a1 = EFFECT_LP_HALF with s0 = 0 (see effect_skeleton.h).
LP_HALF_AMOUNT = "HALF"
LP_HALF_C = "EFFECT_LP_HALF"

# SK_CHANGE_LP "amount": {"from": "LAST_CARD", "stat": "ATK"|"DEF"|"LEVEL", "sign": -1|1, "div": 1|2, "mul": 1..1000}
# (div and mul default to 1): amount = sign * stat * mul / div, read at resolve time from the card the run's last acting
# step destroyed / discarded / banished / returned (EffectLastCard, effect_skeleton.h). a1 = EFFECT_LP_LAST_CARD, a2 =
# the stat (EFFECT_LAST_ATK / DEF / LEVEL) | EFFECT_LAST_DIV_2, s0 = sign * mul. Any mul is encoded in s0 (mul 100 too), so
# EFFECT_LAST_MUL_100 is never set for new output.
LP_LAST_CARD_AMOUNT_KEYS = frozenset({"from", "stat", "sign", "div", "mul", "final"})
LP_LAST_CARD_C = "EFFECT_LP_LAST_CARD"
LAST_CARD_STAT = {"ATK": "EFFECT_LAST_ATK", "DEF": "EFFECT_LAST_DEF", "LEVEL": "EFFECT_LAST_LEVEL",
                  "CHOOSE_ATK_DEF": "EFFECT_LAST_CHOOSE_ATK_DEF",
                  # INF20 (Evil HERO Inferno Wing): the higher of printed ATK and DEF (a flag, see EFFECT_LAST_MAX_ATK_DEF).
                  "MAX_ATK_DEF": "EFFECT_LAST_MAX_ATK_DEF"}
LAST_CARD_DIV_2 = "EFFECT_LAST_DIV_2"
LAST_CARD_MUL_MAX = 1000

# SK_CHANGE_LP "amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1|1} (TRAP_ON_ATTACK entries only): amount = sign * the
# attacker's current final ATK, read when the step runs (AttackerZone and Duel_GetZoneFinalAtk in effect_skeleton_ops.c).
# a1 = EFFECT_LP_ATTACKER, a2 = 0, s0 = sign. The attacker is the monster that declared the attack, as for "target": "ATTACKER".
ATTACKER_AMOUNT_FROM = "ATTACKER"
ATTACKER_AMOUNT_KEYS = frozenset({"from", "stat", "sign"})
ATTACKER_AMOUNT_STAT = "ATK"
ATTACKER_AMOUNT_TRIGGER = "TRAP_ON_ATTACK"
LP_ATTACKER_C = "EFFECT_LP_ATTACKER"

# SK_REQUIRE (gate only, effect_skeleton.h). Each JSON key is one condition and becomes one C step
# (a0 = who, a1 = EFFECT_REQ_*, s0 = value). The JSON step's keys are AND-ed by the gate.
# key -> (EFFECT_REQ_* enum, fixed who or None (the step's "who" is used), min, max)
REQUIRE_CONDITIONS = {
    "lp_min": ("EFFECT_REQ_LP_MIN", "SELF", 0, 32767),
    # PG26 (Self-Destruct Button): the controller is behind the opponent by at least N LP (the difference, not a range check).
    "lp_behind_by": ("EFFECT_REQ_LP_BEHIND_BY", "SELF", 1, 32767),
    # PG26 (Monster Recovery): no card in the controller's hand is owned by the opponent (value true only; s0 0).
    "hand_no_opp_owned": ("EFFECT_REQ_HAND_NO_OPP_OWNED", "SELF", 0, 0),
    "lp_max": ("EFFECT_REQ_LP_MAX", "SELF", 0, 32767),
    "opp_lp_min": ("EFFECT_REQ_LP_MIN", "OPP", 0, 32767),
    "hand_min": ("EFFECT_REQ_HAND_MIN", None, 0, 255),
    "hand_max": ("EFFECT_REQ_HAND_MAX", None, 0, 255),
    "gy_min": ("EFFECT_REQ_GY_MIN", None, 0, 255),
    # The opponent's hand, whoever the controller is (fixed OPP, as opp_lp_min is).
    "opp_hand_min": ("EFFECT_REQ_HAND_MIN", "OPP", 0, 255),
    "card_on_field": ("EFFECT_REQ_CARD_ON_FIELD", None, None, None),
    # PG29 (Magical Dimension): the controller controls a monster matching a filter (face-up or face-down). The value is a
    # filter object, stored as the step's filter index (not s0).
    "own_monster": ("EFFECT_REQ_OWN_MONSTER", "SELF", None, None),
    # PG31 (Exchange of the Spirit): the controller's and the opponent's Graveyards each hold at least N cards (a0 SELF, no who key).
    "both_gy_min": ("EFFECT_REQ_BOTH_GY_MIN", "SELF", 1, 255),
    # PG35 (Call of the Mummy): the controller controls no monster, face-up or face-down (value true only; s0 0).
    "no_own_monster": ("EFFECT_REQ_NO_OWN_MONSTER", "SELF", 0, 0),
    # INF8 (A Hero Lives): the controller controls no face-up monster (EffectZone_IsFaceUpForEffects; a face-down Set does not
    # count, the legacy MonsterIsFaceUp). Value true only; s0 0.
    "no_own_faceup_monster": ("EFFECT_REQ_NO_OWN_FACEUP_MONSTER", "SELF", 0, 0),
    # INF19 (Elemental HERO Bubbleman): the controller controls no other card (no monster and no Spell/Trap zone card, the source
    # excluded). Value true only; s0 0.
    "no_other_own_cards": ("EFFECT_REQ_NO_OTHER_OWN_CARDS", "SELF", 0, 0),
    # INF3 (Viper's Rebirth): every monster of the controller's Graveyard matches the filter object (a filter index, as own_monster).
    "gy_all": ("EFFECT_REQ_GY_ALL", "SELF", None, None),
    # DT5 (Arcana Force XIX): a face-up card matching a filter object (the step's filter index, as own_monster) on the field of
    # who (SELF, OPP or BOTH: either duelist's field). The card needs no name: an id-set key (coin_toss) selects the cards.
    "card_on_field_filter": ("EFFECT_REQ_CARD_ON_FIELD_FILTER", None, None, None),
    # DT8a (Turbo Booster): the controller has Normal Summoned a monster this turn (gNormalSummonedThisTurn). Value true only; s0 0.
    "normal_summoned_this_turn": ("EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN", "SELF", 0, 0),
}
REQUIRE_WHO_KEYS = frozenset({"hand_min", "hand_max", "gy_min", "card_on_field", "card_on_field_filter"})

FILTER_KIND_ENUM = {
    "ANY": "EFFECT_FILTER_KIND_ANY",
    "MONSTER": "EFFECT_FILTER_KIND_MONSTER",
    "SPELL": "EFFECT_FILTER_KIND_SPELL",
    "TRAP": "EFFECT_FILTER_KIND_TRAP",
    "SPELL_OR_TRAP": "EFFECT_FILTER_KIND_SPELL_OR_TRAP",
}

COUNT_ALL = "EFFECT_COUNT_ALL"
# SK_DRAW "count": "PRIOR" (PG13 Reload): the cards the latest card-acting step moved (EffectPriorCount.count).
DRAW_PRIOR_COUNT = "PRIOR"
DRAW_PRIOR_C = "EFFECT_COUNT_PRIOR"
# INF16 (Amazoness Shamanism): SK_SPECIAL_SUMMON "count": "PRIOR" summons up to the number the latest card-acting step moved.
PRIOR_COUNT_OPS = ("SK_DRAW", "SK_SPECIAL_SUMMON")
# INF17 (Cocoon Party): SK_SPECIAL_SUMMON "count": "DISTINCT_NAMES_IN_GY" summons one per distinct name of the "count_filter" cards in
# your Graveyard (the count filter is the step's perFilter; the summon filter is the step's filter). EFFECT_COUNT_DISTINCT_GY is 0xFB.
DISTINCT_COUNT = "DISTINCT_NAMES_IN_GY"
DISTINCT_COUNT_C = "EFFECT_COUNT_DISTINCT_GY"
DISTINCT_COUNT_VALUE = 0xFB
# DT4 (R - Righteous Justice): SK_DESTROY "count": "FILTER_COUNT" with pick, one pick per face-up monster of the controller that matches
# count_filter (the step's perFilter). EFFECT_COUNT_FILTER is 0xFA; a numeric SK_DESTROY count from 0xFA up is refused.
FILTER_COUNT = "FILTER_COUNT"
FILTER_COUNT_C = "EFFECT_COUNT_FILTER"
FILTER_COUNT_VALUE = 0xFA
FILTER_KEYS = frozenset({
    "card_kind", "type", "types", "attribute", "level_min", "level_max", "atk_min", "atk_max", "atk_final_max",
    "def_min", "def_max", "card_id", "name_contains", "face_up_only", "exclude_self", "atk_max_lp",
    "face_down_only", "defense_only", "color", "special_summoned", "highest_atk", "except_self_name",
    "attack_only", "mentions", "mentions_or_named", "coin_toss", "coin_tossing", "any_of", "exclude_token",
    "normal_summonable", "level_rel_last", "deck_level_rel", "extra_level_rel", "owned_by_self", "spell_kind", "atk_le_last",
    "level_lt_last", "tuner", "atk_lt_source", "battled_this_turn",
})
# Id-set keys: a filter carries at most one. The generator compiles each into a sorted list of card ids (see FilterTable).
ID_SET_KEYS = ("mentions", "mentions_or_named", "coin_toss", "coin_tossing", "any_of")
# any_of: 2-4 sub-filters, each with static card-data keys only (no zone, owner or id-set keys).
ANY_OF_KEYS = frozenset({"card_kind", "type", "types", "attribute", "level_min", "level_max", "atk_min", "atk_max",
                         "def_min", "def_max", "card_id", "name_contains", "color"})
ANY_OF_MIN = 2
ANY_OF_MAX = 4
# Printed by --check-skeleton-sample: (filter key, card ids, card names) for every id set the check builds.
ID_SET_LOG: list[tuple[str, list[int], list[str]]] = []
# "color" (filter): the card data color, as the *_CARD constants of card_enums.h.
FILTER_COLOR = {"RITUAL": "RITUAL_CARD", "FUSION": "FUSION_CARD", "NORMAL": "NORMAL_CARD", "EFFECT": "EFFECT_CARD",
                "SYNCHRO": "SYNCHRO_CARD"}  # DT8b: SYNCHRO (De-Synchro) only in SK_RETURN_TO_EXTRA_DECK, see _return_extra_deck_args
FILTER_EMPTY_KEY = ("EFFECT_FILTER_KIND_ANY", "0", "0", "0", "0", "0", "0xFF", "0", "0xFFFF", "0", "0xFFFF",
                    "CARD_NONE", "0", "0", "NULL", "0", "0", "0")
# PG25: the trailing fields (flags2, levelRel, subFilter) are written only on a row that uses one; the others keep their old text.
FILTER_TRAILING_EMPTY = ("0", "0", "0")


def _type_mask(values, where: str) -> str:
    """"types": a non-empty list of card types, OR-ed into one bit mask (bit = TYPE_* value)."""
    if not isinstance(values, list) or not values:
        raise SystemExit(f"{where}: types must be a non-empty list of card types")
    names: list[str] = []
    for value in values:
        name = _type_name(value, where)
        if name in names:
            raise SystemExit(f"{where}: types repeats {value!r}")
        names.append(name)
    return "(" + " | ".join(f"(1u << {n})" for n in names) + ")"

# Per skeleton op: allowed step keys (beyond op), required keys, whether a filter is allowed.
SKELETON_SPECS = {
    # count N, or to_hand_size N (exactly one; the draw stops when the hand holds N cards). See _skeleton_args.
    "SK_DRAW": {"keys": {"who", "count", "to_hand_size"}, "required": {"who"}, "filter": False},
    # amount is an integer, or "HALF" (who SELF only; see LP_HALF_AMOUNT).
    # cost (PG9): true marks a Spell's activation cost (see COST_LP_CHANGE_OP and _check_cost_steps). Who SELF, negative or HALF.
    "SK_CHANGE_LP": {"keys": {"who", "amount", "cost", "if_prior"}, "required": {"who", "amount"}, "filter": False},
    "SK_MILL": {"keys": {"who", "count"}, "required": {"who", "count"}, "filter": False},
    # pick (who SELF, or who OPP with picker): the chooser looks at the hand row; the AI discards by the rule in effect_skeleton_ops.c.
    # picker (who OPP with pick only, PG8): SELF = the controller chooses from the opponent's hand, OPP = the opponent chooses from its own.
    # exact (who SELF, numeric count): see EXACT_OPS.
    # all (PG20, Card Destruction and Royal Tribute): every hand card matching filter (the card_kind of the filter, or none),
    # instead of a count (see _discard_all_args). count is required unless all is set.
    # event_card (PG28, Drop Off): the card the trigger's event names (the drawn card, TRAP_ON_OPP_DRAW with normal_draw), discarded
    # from the drawing duelist's hand (who OPP). Count is implied 1 and no filter, pick, picker, exact or all.
    "SK_DISCARD": {"keys": {"who", "count", "pick", "picker", "exact", "all", "filter", "event_card", "ai"}, "required": {"who"}, "filter": True},
    # PG42 (Deck Destruction Virus): zone HAND sends the matching hand cards to the Graveyard (count ALL only, no pick).
    # DT4: "count_filter" with count "FILTER_COUNT" and pick (R - Righteous Justice): one pick per face-up monster of the controller
    # that matches count_filter. "target": "LAST_CARD" (Blowback Dragon) takes no other key (see _last_target_destroy_args).
    "SK_DESTROY": {"keys": {"who", "zone", "count", "filter", "pick", "this_card", "optional_step", "may_be_empty", "count_filter"},
                   "required": {"who", "zone", "count"},
                   "zones": {"MONSTERS", "SPELL_TRAP", "FIELD", "HAND"}, "filter": True},
    # zone MONSTERS (the default) or SPELL_TRAP (a face-up or Set card goes to its owner's hand).
    "SK_RETURN_TO_HAND": {"keys": {"who", "zone", "count", "filter", "pick", "this_card"}, "required": {"who", "count"},
                          "zones": {"MONSTERS", "SPELL_TRAP"}, "filter": True},
    # Hand to Deck (zone HAND only): the cards go to the top of the Deck, which is then shuffled. Automatic choice, or
    # pick (who OPP, count 1, no filter, PG8) with picker SELF / OPP as SK_DISCARD.
    # INF5: zone GRAVEYARD (the controller's own Graveyard, pick only, exact count 1..RETURN_GY_PICK_MAX, a filter; Pot of Avarice,
    # Rinyan). See _pick_a1 and _return_graveyard_check.
    "SK_RETURN_TO_DECK": {"keys": {"who", "zone", "count", "filter", "pick", "picker", "all", "exact"}, "required": {"who"},
                          "zones": {"HAND", "MONSTERS", "GRAVEYARD"}, "filter": True},
    "SK_BANISH": {"keys": {"who", "zone", "count", "filter", "pick", "exact", "random", "may_be_empty"},
                  "required": {"who", "zone", "count"},
                  "zones": {"MONSTERS", "SPELL_TRAP", "FIELD", "GRAVEYARD", "HAND"}, "filter": True},
    # lock_name (true only; SK_SEARCH only): the card added to the hand cannot be activated, nor its effects, by the controller
    # for the rest of the turn (Sangan, Witch of the Black Forest). Encoded in a1 as EFFECT_STEP_LOCK_NAME (_skeleton_args);
    # read by SearchFromDeck (effect_skeleton_ops.c), which calls NameLock_Set (effect_name_lock.c).
    # INF10 (Evil HERO Adusted Gold): pick true = the controller chooses the card from a Deck menu (a cancel takes the first match,
    # as SK_SEND_FROM_DECK); count must be 1. prefer (card id, only with pick): the card the AI takes when it is in the Deck, and the
    # menu's first entry (the cursor starts on it). Encoded as EFFECT_STEP_PICK in a1 and the card id in s0 (see _search_pick_args).
    "SK_SEARCH": {"keys": {"count", "filter", "lock_name", "pick", "prefer", "from"}, "required": {"count"}, "filter": True},
    # pick (PG18, Salvage): the player picks count cards from the Graveyard menu, one after another (the AI takes the first
    # matches, newest first). exact (PG18): all-or-nothing: the gate needs count matches and count empty hand slots.
    # INF14: ignore_necrovalley (true): the add is not stopped by Necrovalley (Gravekeeper's Stele). distinct_names (true, with pick):
    # a later pick skips a card that shares a name with a card already picked (Oil). Both are a1 bits (_add_from_gy_flags).
    "SK_ADD_FROM_GY": {"keys": {"count", "filter", "pick", "exact", "ignore_necrovalley", "distinct_names"}, "required": {"count"},
                       "filter": True},
    # No arguments (PG18, Negate Attack): ends the Battle Phase of the turn duelist. Its gate always passes.
    "SK_END_BATTLE_PHASE": {"keys": set(), "required": set(), "filter": False},
    # turns (PG18, Final Countdown): 1..255. Records a countdown for the controller that wins the Duel when it ends. Only in an
    # ACTIVATE SPELL entry (see _check_win_countdown).
    "SK_WIN_COUNTDOWN": {"keys": {"turns"}, "required": {"turns"}, "filter": False},
    # PG20 (Dust Tornado): the controller may Set one hand card matching filter to a Spell & Trap zone (a cancel declines). ACTIVATE
    # only (see PG20_ACTIVATE_OPS).
    "SK_SET_FROM_HAND": {"keys": {"filter"}, "required": {"filter"}, "filter": True},
    # PG20 (Exchange): no keys. Both hands are revealed and each side takes one card of the other (see effect_skeleton_hand.c).
    "SK_HAND_EXCHANGE": {"keys": set(), "required": set(), "filter": False},
    # PG20 (Painful Choice): count 5 only. The controller selects that many Deck cards, the opponent keeps one of them.
    "SK_DECK_SELECT_OPP_PICK": {"keys": {"count"}, "required": {"count"}, "filter": False},
    # from_who / to_who (SELF default, OPP): whose Deck / GY / hand the monster comes from, and whose field it goes to
    # (see _summon_duelist). a0 = to_who, s0 = from_who in the low byte of effect_skeleton.h's s0.
    # position (ATTACK default, DEFENSE, FACE_DOWN_DEFENSE): the high byte of s0 (see _summon_s0).
    # event_card (PG7): ON_BATTLE_DESTROYS only; summons the battle-destroyed monster (the event's card, from the loser's GY,
    # from_who OPP) and takes no count or filter. See _event_card_check and effect_skeleton_ops.c SpecialSummonEventCard.
    "SK_SPECIAL_SUMMON": {"keys": {"from", "count", "filter", "from_who", "to_who", "position", "event_card", "remembered", "pick", "who",
                                   "return_to_extra_at_end", "summon_tag", "count_filter"},
                          "required": {"from", "count"},
                          "from": {"HAND", "DECK", "GRAVEYARD", "BANISHED", "EXTRA_DECK"}, "filter": True},
    # Self modes (2, 3) target the owning card only: who/count are not allowed there.
    "SK_STAGE": {"keys": {"who", "mode", "count", "amount", "filter", "pick", "include_face_down"},
                 "required": {"mode", "amount"}, "filter": True},
    "SK_STAGE_PER_COUNT": {"keys": {"who", "zone", "amount", "filter"},
                           "required": {"who", "zone", "amount"},
                           "zones": {"MONSTERS", "SPELL_TRAP", "FIELD", "HAND", "GRAVEYARD"},
                           "filter": True},
    # Monster zones only (no zone key), no count, no pick: records matching zones of who for the end
    # phase (EffectSkeleton_RunDelayedDestroys). Never blocks an activation.
    # INF3: "target": "LAST_CARD" (the monster LAST CARD, the card the run summoned last; no who, no filter).
    "SK_DESTROY_AT_END_PHASE": {"keys": {"who", "filter", "target"}, "required": set(), "filter": True},
    # Spell Counters on the owning card (monster zones only). count 1..254 (ALL is refused), max 0..127
    # (0 = no max), stages 0..127 (perm stages per counter). See effect_counters.c.
    "SK_ADD_COUNTER": {"keys": {"count", "max", "stages"}, "required": {"count"}, "filter": False},
    "SK_REMOVE_COUNTER": {"keys": {"count", "stages"}, "required": {"count"}, "filter": False},
    # Target-bound rules (see _bind_args): the keys are checked there, not by the generic key table.
    "SK_BIND": {"keys": {"who", "filter", "pick", "rules", "destroy_self_when_target_leaves", "until", "target"},
                "required": {"who", "rules"}, "filter": True},
    # No arguments. SK_NEGATE is only legal in an ON_OPP_ACTIVATE, TRAP_ON_OPP_SPELL or TRAP_ON_TRAP entry (see emit_steps).
    "SK_DESTROY_SELF": {"keys": set(), "required": set(), "filter": False},
    "SK_NEGATE": {"keys": set(), "required": set(), "filter": False},
    # Coin toss (50%, the game's RandRangeU8). The steps after it form two branches: heads (the "heads" count of steps, 1..4,
    # default 1) and tails (the "tails" count after them, 0..4, default 0). Heads runs its branch and skips the tails branch;
    # tails does the reverse; steps after both run either way. Handled by the script runner (effect_scripts.c) and the target
    # gate (effect_skeleton_triggers.c), not by the skeleton ops. Encoded by _coin_args; checked by _check_coin_branches.
    "SK_COIN": {"keys": {"heads", "tails"}, "required": set(), "filter": False},
    # INF12 (Poison of the Old Man): a choose-one with two branches. first (1..4, default 1) and second (1..4, default 1) are the
    # steps of each branch, in order after the choice; ai_branch (1 or 2, required) is the branch the AI takes. The human picks
    # with a two-option prompt (EffectChoice_PickBranch). Only in an ACTIVATE SPELL entry. Encoded by _choice_args; checked by
    # _check_coin_branches with the SK_COIN branches.
    "SK_CHOICE": {"keys": {"first", "second", "ai_branch"}, "required": set(), "filter": False},
    # INF17 (Ace of Sword): pick one face-up monster (either side, Spell-targetable, the filter), recorded as LAST CARD with its final ATK.
    # DT4 (Blowback Dragon): "zone" FIELD picks any card of who (monster or Spell/Trap); the default is MONSTERS (the INF17 pick).
    "SK_SELECT": {"keys": {"who", "pick", "filter", "zone"}, "required": {"who", "pick", "filter"}, "filter": True,
                  "zones": {"MONSTERS", "FIELD"}},
    # No arguments. Only in a TRAP_ON_ATTACK trigger entry: it marks the trap as the one that negates the
    # declared attack (see emit_steps and effect_skeleton_ops.c).
    "SK_NEGATE_ATTACK": {"keys": set(), "required": set(), "filter": False},
    # Cost: tribute one monster the controller controls (a0 = 0, a1 = EFFECT_STEP_PICK or 0, a2 = 1, filter).
    # Matches gods never; pick: the cursor, else the lowest final ATK match. See effect_skeleton_ops.c.
    "SK_TRIBUTE": {"keys": {"filter", "pick", "count", "note_last", "cancel_ends_row", "this_card"}, "required": set(), "filter": True},
    # PG26 (Self-Destruct Button): sets the LP of who to 0. amount must be 0 (_set_lp_args). Both duelists for BOTH.
    "SK_SET_LP": {"keys": {"who", "amount"}, "required": {"who", "amount"}, "filter": False},
    # Cost: send the owning card (run->source) from the field to its owner's GY. No args (it is not a destroy).
    "SK_SEND_SELF_TO_GY": {"keys": set(), "required": set(), "filter": False},
    # Gate only (no effect at resolve). Keys are the REQUIRE_CONDITIONS names plus "who" (see _require_entries).
    # cost (PG9): true on an lp_min condition marks it as the LP minimum of a Spell's activation cost (the next step).
    "SK_REQUIRE": {"keys": set(REQUIRE_CONDITIONS) | {"who", "cost", "except_event_zone"}, "required": set(), "filter": False},
    # Field monsters of who (gods skipped). position ATTACK / DEFENSE / TOGGLE: face-up monsters. FACE_DOWN_DEFENSE: face-up
    # monsters, set face-down in Defense. FACE_UP_ATTACK / FACE_UP_DEFENSE: face-down monsters, flipped face-up (ON_FLIP).
    # count N or ALL; pick (count 1). Not in PERMANENT entries except ATTACK / DEFENSE (see POSITION_PERMANENT_REFUSED).
    "SK_CHANGE_POSITION": {"keys": {"who", "count", "position", "filter", "pick", "this_card"},
                           "required": {"who", "count", "position"}, "filter": True},
    # Summons count tokens (card token) to who's monster row, in position. Not in PERMANENT entries (see _token_args).
    # DT6: "all_or_nothing": true (Reptilianne Spawn) summons only when the row has count empty zones (EFFECT_TOKEN_ALL_OR_NOTHING in a1).
    "SK_TOKEN": {"keys": {"who", "count", "token", "position", "all_or_nothing", "ready"}, "required": {"who", "count", "token", "position"},
                 "filter": False},
    # Doubles or halves the final ATK of face-up monsters of who (count N or ALL, filter). factor DOUBLE / HALF. The ATTACKER
    # form ("target": "ATTACKER", see ATTACKER_OPS) takes factor only.
    # pick (count 1): the human chooses the monster with the cursor. destroy_at_end_phase: the monsters changed are destroyed in
    # the End Phase (their exact cells, EffectSkeleton_RecordDelayedDestroyZone). factor ADD_DEF adds the monster's DEF.
    "SK_ATK_SCALE": {"keys": {"who", "count", "filter", "factor", "pick", "destroy_at_end_phase"},
                     "required": {"who", "count", "factor"}, "filter": True},
    # LP change per counted card: who (SELF / OPP, whose LP changes), count_who (SELF / OPP / BOTH, whose cards are counted),
    # zone (as SK_STAGE_PER_COUNT), each (signed LP per card, non-zero). Encoded by _change_lp_per_count_args.
    # The target gate passes only with a counted card (EffectSkeleton_StepHasTargetAfter).
    "SK_CHANGE_LP_PER_COUNT": {"keys": {"who", "count_who", "zone", "each", "filter"},
                               "required": {"who", "count_who", "zone", "each"},
                               "zones": {"MONSTERS", "SPELL_TRAP", "FIELD", "HAND", "GRAVEYARD"}, "filter": True},
    # Fusion Summon by a Spell (ACTIVATE SPELL, no stays_on_field): from = the materials' zones (a list of HAND, FIELD,
    # GRAVEYARD), materials = SEND (the default, Polymerization) or BANISH (Miracle Fusion), filter on the Fusion result.
    # Encoded by _fusion_summon_args; see effect_skeleton_fusion.c.
    "SK_FUSION_SUMMON": {"keys": {"from", "materials", "filter"}, "required": {"from"}, "filter": True},
    # Equip Spell (ACTIVATE SPELL, stays_on_field, the entry's only step): the picked monster of who gets "amount" stages
    # (1 stage = 500 ATK and DEF, 0..5) and the zone "rules". Keys are checked by _equip_spec. effect_skeleton_equip.c.
    "SK_EQUIP": {"keys": {"who", "filter", "pick", "amount", "rules", "stat_row"}, "required": set(), "filter": True},
    # Skip the next Draw Phase(s) of one duelist: who SELF or OPP (required), count 1..3 (default 1). No target, no filter.
    # Encoded by _skip_draw_args (a0 = who, a2 = count); effect_skeleton_ops.c adds the count to gEffectSkipDrawCount.
    "SK_SKIP_DRAW_PHASE": {"keys": {"who", "count"}, "required": {"who"}, "filter": False},
    # Take control of opponent monsters (encoded by _take_control_args): who (OPP only), count (1 or ALL), pick (count 1),
    # filter (face-up, switchable monsters), until (PERMANENT default, or END_OF_TURN: back at the End Phase). Not in PERMANENT.
    "SK_TAKE_CONTROL": {"keys": {"who", "count", "pick", "filter", "until", "direct_attack"}, "required": set(), "filter": True},
    # PG25 (Magical Merchant, Monster Gate): excavate the top of the Deck until a card matches; "dest" HAND or SUMMON.
    # dest: HAND, SUMMON, or SUMMON_UNLESS_DECLARED (PG28, Reasoning: the match goes to the GY when its Level is the declared one, and
    # needs an SK_DECLARE_LEVEL earlier in the same entry; see _check_declared_before_excavate).
    "SK_EXCAVATE_UNTIL": {"keys": {"who", "filter", "dest"}, "required": {"filter", "dest"}, "filter": True},
    # PG28 (Reasoning): who OPP only, no other keys. The declared Level is read by the SK_EXCAVATE_UNTIL SUMMON_UNLESS_DECLARED step.
    "SK_DECLARE_LEVEL": {"keys": {"who"}, "required": {"who"}, "filter": False},
    # PG28 (Vampire Baby): ON_BATTLE_DESTROYS only, no keys. Remembers the event's card (the battle-destroyed monster) for the
    # controller's Battle Phase end (SK_SPECIAL_SUMMON "remembered" in an ON_END_OF_BATTLE_PHASE entry).
    "SK_NOTE_BATTLE_KILL": {"keys": set(), "required": set(), "filter": False},
    # PG29 (An Owl of Luck, A Cat of Ill Omen): the controller's pick from its Deck to the top (or to the hand, or_hand_if). ON_FLIP only.
    "SK_DECK_TO_TOP": {"keys": {"filter", "or_hand_if"}, "required": {"filter"}, "filter": True},
    # PG29 (Weapon Change): the pick of a monster whose ATK and DEF switch until the opponent's End Phase. ON_STANDBY only.
    "SK_SWAP_ATK_DEF": {"keys": {"who", "pick", "filter", "until"}, "required": {"who", "pick", "filter", "until"}, "filter": True},
    # PG30 (Charm of Shabti): the controller's monsters that match the filter get the rules (CANNOT_BE_DESTROYED_BY_BATTLE only) until
    # the End Phase (the turn boundary), read by Effect_ZoneHasRule (effect_timed_grants.c). who SELF only.
    "SK_TIMED_GRANT": {"keys": {"rules", "until", "who", "filter"}, "required": {"rules", "until", "who", "filter"}, "filter": True},
    # PG31 (Exchange of the Spirit, ACTIVATE): each duelist's Graveyard and undrawn Deck swap places (who BOTH only; _swap_deck_gy_args).
    "SK_SWAP_DECK_GRAVEYARD": {"keys": {"who"}, "required": {"who"}, "filter": False},
    # PG32 (Mask of Dispel, ACTIVATE): pick one face-up Spell Card on either side (not this card) and mark it (who BOTH, pick true,
    # a filter with card_kind SPELL, face_up_only and exclude_self; _mark_target_args). The mark is effect_mark_target.c.
    "SK_MARK_TARGET": {"keys": {"who", "pick", "filter"}, "required": {"who", "pick", "filter"}, "filter": True},
    # PG32 (Ground Collapse, ACTIVATE): count 2 empty Main Monster Zones are locked for both players (_lock_zones_args).
    "SK_LOCK_ZONES": {"keys": {"count"}, "required": {"count"}, "filter": False},
    # PG33 (Cost Down, ACTIVATE SPELL): the controller's hand Levels drop by the amount (1..9) for the rest of the turn
    # (_level_delta_args; effect_hand_level_delta.c). who SELF only.
    "SK_LEVEL_DELTA_HAND_TURN": {"keys": {"who", "amount"}, "required": {"who", "amount"}, "filter": False},
    "SK_NO_EFFECT_DAMAGE_THIS_TURN": {"keys": {"who"}, "required": {"who"}, "filter": False},
    # PG37 (Levia-Dragon - Daedalus): the IGNITION cost sends one face-up card the controller controls that matches filter to the
    # Graveyard. or_field "UMI": with no match, a Umi field is paid for by reverting the field (see _send_field_card_args).
    "SK_SEND_FIELD_CARD_TO_GY": {"keys": {"filter", "or_field"}, "required": {"filter"}, "filter": True},
    # PG38 (Chaos Emperor Dragon - Envoy of the End): the IGNITION cost sends every card in both hands and monster / Spell & Trap
    # zones to its owner's Graveyard, except the owning card and God cards (_send_all_args). who BOTH, zone HAND and FIELD.
    "SK_SEND_ALL_TO_GY": {"keys": {"who", "zone"}, "required": {"who", "zone"}, "filter": False},
    # PG40 (De-Fusion, ACTIVATE SPELL): pick 1 Fusion Monster on either side (who BOTH only, the filter; the pick is always the
    # human's cursor or the AI's automatic choice). Returns it to its owner's Extra Deck (_return_extra_deck_args).
    # DT8b (De-Synchro): the filter color may also be SYNCHRO (one Synchro Monster on either side).
    "SK_RETURN_TO_EXTRA_DECK": {"keys": {"who", "filter", "this_card"}, "required": {"who", "filter"}, "filter": True},
    # B3 (Thunder End Dragon): the cost of an IGNITION entry, detach count (only 1) Xyz Materials from the owning monster (overlays
    # to the Graveyard, xyz_duel.c XyzOverlays_DetachToGraveyard). The gate needs a material. No filter.
    "SK_DETACH_MATERIAL": {"keys": {"count"}, "required": {"count"}, "filter": False},
    # B3 (Snake Rain): the controller picks count matching cards of its Deck (who SELF only) and sends them to its Graveyard.
    # pick true and count exact (1..5). The AI takes the first matches. Gate: count matches in the undrawn Deck.
    "SK_SEND_FROM_DECK": {"keys": {"who", "count", "pick", "filter"}, "required": {"count", "pick", "filter"}, "filter": True},
    # INF5 (Set from the Deck): the controller picks one Spell or Trap of its undrawn Deck matching filter and Sets it face-down in
    # an empty backrow zone (effect_skeleton_ops.c SetFromDeck). No who (always the controller). The row's "optional" is row-level.
    # DT2 (Bond Between Teacher and Student): optional_step true lets the controller decline the Set (s0 EFFECT_STEP_OPTIONAL, the
    # Yes/No prompt of effect_optional.c). ACTIVATE or IGNITION entries only.
    "SK_SET_FROM_DECK": {"keys": {"filter", "optional_step"}, "required": {"filter"}, "filter": True},
    # PG42 (Guardian Eatos, IGNITION only): the cost sends one Equip Spell the controller controls that is equipped to this monster
    # to the Graveyard (effect_skeleton_ops.c SendLinkedEquipToGraveyard). No keys.
    "SK_SEND_LINKED_EQUIP_TO_GY": {"keys": set(), "required": set(), "filter": False},
    # PG42 (Deck Destruction Virus, ACTIVATE): who OPP only. turns 1..255 (the watched duelist's End Phases), atk_max 1..5000: a
    # monster it draws with ATK at or below atk_max goes to its Graveyard during those turns (effect_timed_watch.c).
    "SK_TIMED_WATCH": {"keys": {"who", "turns", "atk_max"}, "required": {"who", "turns", "atk_max"}, "filter": False},
    # PG43 (Imperial Order, ON_STANDBY): the controller pays "amount" LP if it can, else the owning card is destroyed (not optional).
    "SK_PAY_OR_DESTROY_SELF": {"keys": {"who", "amount"}, "required": {"who", "amount"}, "filter": False},
    # PG44 (Pandemonium, ACTIVATE SPELL): the field goes back to the Arena (no keys). PG44 (Double Spell, ACTIVATE SPELL): the
    # controller takes a Spell from the opponent's Graveyard and runs its effect (no keys; the discard before it is the cost).
    "SK_REVERT_FIELD": {"keys": set(), "required": set(), "filter": False},
    # GB1 (Gladiator Beast tag-out): the owning monster goes to the top of its controller's Deck, the undrawn part is shuffled.
    # No keys. Gate: the owning card is on the field (as SK_SEND_SELF_TO_GY).
    "SK_RETURN_SELF_TO_DECK": {"keys": set(), "required": set(), "filter": False},
    "SK_COPY_SPELL_FROM_OPP_GY": {"keys": set(), "required": set(), "filter": False},
    # PG40 (De-Fusion, ACTIVATE SPELL, after SK_RETURN_TO_EXTRA_DECK): Special Summons the recorded Fusion Materials from the
    # controller's Graveyard, only when all of them are there. optional_step: the controller may decline (s0 EFFECT_STEP_OPTIONAL).
    "SK_SPECIAL_SUMMON_MATERIALS": {"keys": {"optional_step", "source"}, "required": set(), "filter": False},
    # Swap control of one of mine with one of theirs (encoded by _swap_control_args): mine (SELF, the owning card, or PICK, a
    # face-up monster the human picks; PICK needs pick), pick (the opponent's monster), filter (on that monster). Not in PERMANENT.
    "SK_SWAP_CONTROL": {"keys": {"mine", "pick", "filter"}, "required": {"mine"}, "filter": True},
    # Cost of a GY_IGNITION entry only (_check_gy_ignition): banish the owning card from its own Graveyard. No arguments; the
    # first step, at most one. Runs in effect_skeleton_ops.c (BanishSelfFromGraveyard).
    "SK_BANISH_SELF_FROM_GY": {"keys": set(), "required": set(), "filter": False},
    # Cost of a HAND_IGNITION entry only (_check_hand_ignition): discard the owning card from the hand to the Graveyard. No
    # arguments; the first step, at most one. Runs in effect_skeleton_ops.c (DiscardSelfFromHand).
    "SK_DISCARD_SELF": {"keys": set(), "required": set(), "filter": False},
    # Signed ATK / DEF change of face-up monsters (encoded by _stat_delta_args; layout in effect_skeleton.h, SK_STAT_DELTA).
    # stat ATK / DEF / BOTH, amount (non-zero, -5000..5000), mode SCAN (PERMANENT entries: re-applied by every scan) or LASTING
    # (other entries: stays until the monster leaves the field). who SELF / OPP / BOTH and filter pick the monsters; this_card
    # (true) takes the source monster instead (no who, no filter). per {who, zone, face_up_only}: multiply by that count (SCAN
    # only). per_level (true, SCAN only): multiply by each matched monster's own Level. equipped (true, SCAN only): the monster
    # the source Equip Spell is linked to (no who, filter or this_card).
    # B1 "pick": true (LASTING or UNTIL_EOT only): one face-up monster of who that matches filter is chosen (the cursor, else the
    # automatic choice) and kept in the run for a later "target": "PICKED" step (SK_BIND). "set_to": 0 (ATK, with pick) makes
    # the chosen monster's ATK 0: the change is minus its current final ATK (effect_skeleton_ops.c StatDeltaOp).
    # INF13 (Overflowing Treasure): "amount": {"from": "HAND_COUNT", "mul": N} with pick and UNTIL_EOT (the cards in both hands);
    # "any_face": true with pick (the candidates need not be face-up). See _stat_delta_args.
    "SK_STAT_DELTA": {"keys": {"stat", "amount", "set_to", "mode", "who", "filter", "this_card", "per", "per_level", "equipped",
                               "pick", "any_face"},
                      "required": {"stat", "mode"}, "filter": True},
    # Copies or swaps the original (card data) ATK / DEF of monsters (encoded by _stat_copy_args; layout in effect_skeleton.h).
    # mode SWAP_ORIGINAL_ATK_DEF (who, default BOTH; every face-up match of filter), SWAP_ORIGINAL_ATK_PICKED (one of yours
    # that matches filter, then one of the opponent's), HALVE_AND_GIVE (two face-up monsters, either side; filter on both; the
    # first is halved), TO_SELF (ON_SUMMON only: one opponent face-up monster that matches filter; this card takes its originals).
    # The picks are the human's cursor or the AI's automatic choice (no pick key).
    "SK_STAT_COPY": {"keys": {"mode", "who", "filter"}, "required": {"mode"}, "filter": True},
    # Grants one extra Normal Summon or Set this turn (PG13 Double Summon). No keys.
    "SK_EXTRA_NORMAL_SUMMON": {"keys": set(), "required": set(), "filter": False},
    # PG21 (Graceful Dice): one roll of a six-sided die into the run (its result is "amount": {"from": "DIE"}). No keys.
    "SK_ROLL_DIE": {"keys": set(), "required": set(), "filter": False},
    # PG21 (Dice Jar): both duelists roll, ties again; the loser takes the winner's roll x 500 (6000 on a 6). No keys.
    "SK_DICE_DUEL": {"keys": set(), "required": set(), "filter": False},
    # PG21 (Sasuke Samurai #2): the rules (NO_SPELLS / NO_TRAPS) locked for both duelists until the End Phase (the turn boundary).
    "SK_TIMED_LOCK": {"keys": {"rules", "until", "who"}, "required": {"rules", "until"}, "filter": False},
}

# PG21 constants (dice, timed locks, the End Phase turn-player rows, the battle-position key).
# SK_CHANGE_LP / SK_TRIBUTE "who" TURN_PLAYER (the duelist whose turn just ended) and OPP_OF_TURN_PLAYER: only in an ON_END_PHASE
# row with "turn": "BOTH" (a face-up Spell or Trap on either side, fired at each End Phase). Encoded as EFFECT_WHO_TURN_PLAYER /
# EFFECT_WHO_OPP_OF_TURN_PLAYER (include/effect_skeleton.h).
TURN_PLAYER_WHO = {"TURN_PLAYER": "EFFECT_WHO_TURN_PLAYER", "OPP_OF_TURN_PLAYER": "EFFECT_WHO_OPP_OF_TURN_PLAYER"}
TURN_PLAYER_OPS = frozenset({"SK_CHANGE_LP", "SK_TRIBUTE"})
TURN_KEY = "turn"
TURN_BOTH = "BOTH"
TURN_CONDITION_C = "EffectCond_SkelEndPhaseBoth"
# "amount": {"from": "DIE", "mul": 1..100, "sign": -1|1 (default 1)}: sign * mul * the run's die result (SK_ROLL_DIE). SK_CHANGE_LP
# encodes it as a1 = EFFECT_LP_DIE, s0 = sign * mul; SK_STAT_DELTA as a2 = EFFECT_STAT_DELTA_AMOUNT_DIE, s0 = sign * mul (one-shot
# modes only, no per / per_level). A DIE amount needs an SK_ROLL_DIE earlier in the same entry.
DIE_AMOUNT_FROM = "DIE"
DIE_AMOUNT_KEYS = frozenset({"from", "mul", "sign"})
DIE_MUL_MAX = 100
LP_DIE_C = "EFFECT_LP_DIE"
STAT_DELTA_DIE_C = "EFFECT_STAT_DELTA_AMOUNT_DIE"
# INF13 (Overflowing Treasure): "amount": {"from": "HAND_COUNT", "mul": N}, s0 = mul times the cards in both hands (a2 bit 0x20
# without PER, with pick and UNTIL_EOT). "any_face": true with pick sets a2 bit 0x08 (EFFECT_STAT_DELTA_PICK_ANY_FACE).
HAND_COUNT_FROM = "HAND_COUNT"
HAND_COUNT_C = "EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT"
PICK_ANY_FACE_C = "EFFECT_STAT_DELTA_PICK_ANY_FACE"
HAND_COUNT_MUL_MAX = 500
# SK_TIMED_LOCK: "rules" (NO_SPELLS, NO_TRAPS; a non-empty list, no repeats) and "until" END_PHASE, in an ACTIVATE or IGNITION entry.
# s0 = the rule mask index (filters.step_mask_index). The lock is EWRAM gEffectTimedRuleLocks (effect_timed_locks.c).
TIMED_LOCK_RULE_NAMES = ("NO_SPELLS", "NO_TRAPS", "NO_ACTIVATIONS")
# PG38: the rule that a "who" SELF lock may carry (the controller's own cards and effects; gEffectTimedSelfLocks). Global locks
# (no "who") take NO_SPELLS / NO_TRAPS only. The C name is EFFECT_RULE_NO_ACTIVATIONS (include/effect.h).
TIMED_LOCK_SELF_RULE_NAMES = ("NO_ACTIVATIONS",)
TIMED_LOCK_ENUM = {"NO_SPELLS": "EFFECT_RULE_NO_SPELLS", "NO_TRAPS": "EFFECT_RULE_NO_TRAPS",
                   "NO_ACTIVATIONS": "EFFECT_RULE_NO_ACTIVATIONS"}
TIMED_LOCK_UNTIL = "END_PHASE"
EFFECT_TIMED_LOCK_SELF_C = "EFFECT_TIMED_LOCK_SELF"
TIMED_LOCK_TRIGGERS = frozenset({"ACTIVATE", "IGNITION"})
# ON_BATTLE_DESTROYS "battle_position": "DEFENSE" (Andro Sphinx): the row fires only when the battle loser was in Defense Position.
# Stored in the row's summonMode byte (bit EFFECT_EVENT_BATTLE_LOSER_DEFENSE's row twin, 0x01), read by EffectCond_SkelBattleDestroys.
BATTLE_POSITION_KEY = "battle_position"
BATTLE_POSITION_DEFENSE = "DEFENSE"
BATTLE_POSITION_ROW_BIT = 0x01
# "flip_summon": true (ON_FLIP only, PG24 Stealth Bird): the row fires only for the player's own Flip Summon (a face-down Defense
# monster turned face-up by the Monster menu, EFFECT_EVENT_FLIP_SUMMON), not for a flip by an attack or a trap. Stored in the
# summonMode byte (ON_FLIP has no other use of it).
FLIP_SUMMON_ROW_BIT = 0x01
# "decider": "EVENT_CONTROLLER" (ON_ANY_SPELL with optional true, PG24 Spirit of the Pot of Greed): the optional prompt is
# asked of the duelist that activated the Spell (the event's controller), not of the row's controller.
DECIDER_EVENT_CONTROLLER = "EVENT_CONTROLLER"
# "decider": "OPP" (ON_SUMMON with optional true, PG38 Gilasaurus: "your opponent can"): the optional prompt is asked of the
# duelist the row's controller opposes (the player's prompt, or the AI's EffectOptional_AiAccepts). Flag EFFECT_FLAG_OPTIONAL_OPP_DECIDER.
DECIDER_OPP = "OPP"
# PG44 (Pandemonium): the event's controller (the owner of the sent card) decides an optional ON_ANY_SENT_TO_GY row.
DECIDER_EVENT_OWNER = "EVENT_OWNER"

# SK_CHANGE_LP_PER_COUNT: who (a0) is one duelist; count_who (a2) is a WHO value (BOTH counts both duelists).
LP_PER_COUNT_WHO = ("SELF", "OPP")
LP_PER_COUNT_COUNT_WHO = ("SELF", "OPP", "BOTH")

# "target": "ATTACKER" (TRAP_ON_ATTACK and TRAP_ON_DIRECT_DAMAGE_TAKEN entries only): the monster that declared the
# attack (gTrapEffectData.origin*), or the monster that dealt the battle damage (the event). Only these ops take it; the step then has no who, zone, pick or filter key.
ATTACKER_TARGET = "ATTACKER"
ATTACKER_OPS = {
    "SK_DESTROY": frozenset(),
    "SK_RETURN_TO_HAND": frozenset(),
    "SK_BANISH": frozenset(),
    "SK_STAGE": frozenset({"mode", "amount"}),  # SK_STAGE also needs mode and amount
    "SK_ATK_SCALE": frozenset({"factor"}),
}

# "target": "EVENT" (ON_OPP_SUMMON entries only): the monster the event names (the summoned monster, EFFECT_EVENT_ON_SUMMON).
# Only these ops take it. The step has no who, zone, count or pick key; a filter is matched against the event monster.
EVENT_TARGET = "EVENT"
EVENT_OPS = {
    "SK_DESTROY": frozenset({"filter"}),
    "SK_RETURN_TO_HAND": frozenset({"filter"}),
    "SK_BANISH": frozenset({"filter"}),
    "SK_STAGE": frozenset({"mode", "amount", "filter"}),  # SK_STAGE also needs mode and amount
}
EVENT_TRIGGERS = frozenset({"ON_OPP_SUMMON", "ON_ATTACK_DECLARED", "ON_BATTLED"})
# who "EVENT_CONTROLLER": the duelist the event names (its activator). SK_CHANGE_LP only, in a trigger whose event
# carries the activating duelist (EFFECT_EVENT_ON_CARD_ACTIVATE).
EVENT_WHO = "EVENT_CONTROLLER"
EVENT_WHO_ENUM = "EFFECT_WHO_EVENT_CONTROLLER"
EVENT_CONTROLLER_TRIGGERS = frozenset({"ON_ANY_SPELL", "TRAP_ON_ANY_SPELL", "ON_ANY_EQUIP", "ON_ANY_EQUIP_LEAVE"})
# who "EVENT_OWNER": the owner of the card the event names (ON_SENT_TO_GY). SK_CHANGE_LP only, as EVENT_CONTROLLER.
EVENT_OWNER_WHO = "EVENT_OWNER"
EVENT_OWNER_ENUM = "EFFECT_WHO_EVENT_OWNER"
# PG32 (Mask of Dispel): who "MARKED_CONTROLLER", SK_CHANGE_LP in an ON_STANDBY entry (the marked Spell's controller).
MARKED_CONTROLLER_WHO = "MARKED_CONTROLLER"
MARKED_CONTROLLER_ENUM = "EFFECT_WHO_MARKED_CONTROLLER"
EVENT_OWNER_TRIGGERS = frozenset({"TRAP_ON_CARD_SENT_TO_GY"})

# SK_ATK_SCALE "factor" (a1, EFFECT_ATK_* in effect_skeleton.h). ATTACKER form (target ATTACKER): TRAP_ON_ATTACK only, and
# the entry must stay on the field (the change ends when the trap leaves).
ATK_FACTOR_ENUM = {"DOUBLE": "EFFECT_ATK_DOUBLE", "HALF": "EFFECT_ATK_HALF", "ZERO": "EFFECT_ATK_ZERO",
                   "ADD_DEF": "EFFECT_ATK_ADD_DEF"}
# ADD_DEF (the monster's final DEF is added to its ATK) is for the monster form only, not the ATTACKER form.
ATK_ADD_DEF_FACTOR = "ADD_DEF"
# ZERO (the attacker's ATK becomes 0 for this battle) is only the ATTACKER form (TRAP_ON_ATTACK); see EffectAtkScale_EndBattle.
ATK_ZERO_TARGET = "ATTACKER"
ATK_SCALE_ATTACKER_TRIGGERS = frozenset({"TRAP_ON_ATTACK"})


# ---------------------------------------------------------------------------
# Trigger entries ("trigger" on a script entry). Without "trigger" an entry is a plain
# ACTIVATE script row (EffectCond_ScriptGate), exactly as before.
# ---------------------------------------------------------------------------

class TriggerSpec(NamedTuple):
    kind_rule: str  # "CARD": manifest kind must be SPELL / TRAP; "TRAP": kind is TRAP (absent or TRAP only);
    #                 "FORCED": forced_kind; "MANIFEST": manifest kind, default PERMANENT
    forced_kind: Optional[str]  # KIND_ENUM key when kind_rule == "FORCED"
    rows: tuple[tuple[str, str], ...]  # (type key, code key) per registry row
    condition: str  # EffectCond_* guard (effect_skeleton.h)
    opt: bool  # EFFECT_FLAG_OPT is always set on this trigger's rows


TRIGGER_SPECS = {
    "ACTIVATE": TriggerSpec("CARD", None, (("ACTIVATE", "ACTIVATE"),),
                            "EffectCond_SkeletonGate", False),
    "IGNITION": TriggerSpec("FORCED", "ACTIVATED", (("ACTIVATE", "ACTIVATE"),),
                            "EffectCond_SkeletonGate", True),
    "PERMANENT": TriggerSpec("FORCED", "PERMANENT", (("ACTIVATE", "ACTIVATE"),),
                             "EffectCond_SkelPermanent", False),
    "ON_SUMMON": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_SUMMON"),),
                             "EffectCond_SkelSelfSummoned", False),
    "ON_DESTROYED": TriggerSpec("MANIFEST", None,
                                (("TRIGGER", "ON_DESTROY"), ("TRIGGER", "ON_BATTLE_DESTROY")),
                                "EffectCond_SkelSelfEvent", False),
    "ON_BATTLE_DESTROYED": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_BATTLE_DESTROY"),),
                                       "EffectCond_SkelSelfEvent", False),
    # A send of this card to the Graveyard (EFFECT_EVENT_ON_SENT_TO_GY, the event's cardId is the owner): from the field, the
    # hand or the Deck (a mill), by battle or effect. "from" and "cause" (optional) narrow it; a banish or a return does not
    # fire it. ON_DESTROYED and ON_BATTLE_DESTROYED may not share the card (the same send would fire both).
    "ON_SENT_TO_GY": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_SENT_TO_GY"),),
                                 "EffectCond_SkelSelfSentToGy", False),
    # PG44 (Pandemonium, a face-up Field Spell in either backrow): a card of any side was sent from the field to the Graveyard
    # (EFFECT_EVENT_ON_SENT_TO_GY; the event names the card and its owner). The row's "event_filter" picks the card, "from" and "cause"
    # narrow the send, and the guard runs the target gate. The row's controller is the sent card's owner (the guard sets the event's
    # zone as the context zone), so "decider": "EVENT_OWNER" asks that duelist. One face-up copy at a time (a Field Spell).
    "ON_ANY_SENT_TO_GY": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_SENT_TO_GY"),),
                                     "EffectCond_SkelAnySentToGy", False),
    # The card, in its owner's hand, was added there from its Deck by a card effect (EFFECT_EVENT_ON_ADDED_FROM_DECK,
    # Duel_AddDeckCardToHand: a search, a skeleton SK_SEARCH or a legacy add; not a draw). The guard names the owner (the event
    # card) and runs the target gate. The row is optional (the player may decline it, as an ON_* row). The card stays in the hand
    # (the row acts on it there, so no zone is set; the duelist is the event's fixed duelist).
    # PG23 (ON_BATTLED): a monster that is still on the field after a monster-against-monster battle (after damage calculation).
    # The row's summonMode bits (BATTLED_KEY_BITS) narrow it; the other monster is the event card ("target": "EVENT").
    # PG28 (Vampire Baby): the turn duelist's Battle Phase ended (EFFECT_EVENT_ON_END_OF_BATTLE_PHASE, duel_main_hooks.c). The guard
    # takes a face-up monster of that side whose controller has a remembered battle kill (EffectCond_SkelEndOfBattlePhase).
    # PG30 (Morale Boost): a Spell's Equip (EFFECT_EVENT_ON_EQUIP, emitted where an Equip Spell is registered on its monster) and
    # its leaving (EFFECT_EVENT_ON_EQUIP_LEAVE). A face-up Continuous Spell row, per copy on either backrow; the guard takes
    # only Spell cards (a Trap that equips, Tyrant Wing, does not count). Needs kind SPELL and stays_on_field.
    "ON_ANY_EQUIP": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_EQUIP"),),
                                "EffectCond_SkelSpellEquip", False),
    "ON_ANY_EQUIP_LEAVE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_EQUIP_LEAVE"),),
                                      "EffectCond_SkelSpellEquipLeave", False),
    "ON_END_OF_BATTLE_PHASE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_END_OF_BATTLE_PHASE"),),
                                          "EffectCond_SkelEndOfBattlePhase", False),
    "ON_BATTLED": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_BATTLED"),),
                              "EffectCond_SkelBattled", False),
    "ON_ADDED_TO_HAND_FROM_DECK": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_ADDED_FROM_DECK"),),
                                              "EffectCond_SkelAddedFromDeck", False),
    "ON_STANDBY": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_TURN_STANDBY"),),
                              "EffectCond_SkelStandby", False),
    "ON_END_PHASE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_TURN_STANDBY"),),
                                "EffectCond_SkelEndPhase", False),
    # Graveyard turn triggers (GY_TRIGGERS): the owner is in a Graveyard, not on the field. GY_STANDBY runs for the new turn
    # player's Graveyard, GY_END_PHASE for the other one's (the player whose turn just ended). One row per Graveyard copy
    # (PER_COPY_TRIGGERS). The guards are effect_skeleton_triggers.c GraveyardOwnerGuard.
    "GY_STANDBY": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_TURN_STANDBY"),),
                              "EffectCond_SkelGyStandby", False),
    "GY_END_PHASE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_TURN_STANDBY"),),
                                "EffectCond_SkelGyEndPhase", False),
    # The card, in its owner's Graveyard, activates from the B-menu Graveyard viewer (GyIgnition_TryAt, gy_ignition.c). One row
    # per card; the gate is the activation gate with ctx.gyFixed / gyIndex set (Effect_QueryGyIgnition). OPT by default, as
    # IGNITION. A GY_IGNITION entry's cost is SK_BANISH_SELF_FROM_GY (see _check_gy_ignition).
    GY_IGNITION_TRIGGER: TriggerSpec("FORCED", "ACTIVATED", ((ACTIVATE_CODE_KEY, GY_IGNITION_CODE_KEY),),
                                     "EffectCond_SkeletonGate", True),
    # The card, in its owner's hand, activates from the hand (the A press on the card in the player's hand, hand_ignition.c, or
    # the AI's turn in AI_Main). One row per card; the gate is the activation gate with ctx.zone set to the hand card
    # (Effect_QueryHandIgnition). OPT by default, as IGNITION. A HAND_IGNITION entry's cost is SK_DISCARD_SELF (_check_hand_ignition).
    # PG31 (Wave-Motion Cannon): a face-up Continuous Spell's second activation (its charged state, effect.c). One row per card;
    # the gate is the activation gate with ctx.zone set to the backrow card. Not OPT (the card's own counter is its limit).
    SPELL_IGNITION_TRIGGER: TriggerSpec("FORCED", "SPELL", ((ACTIVATE_CODE_KEY, SPELL_IGNITION_CODE_KEY),),
                                        "EffectCond_SkeletonGate", False),
    HAND_IGNITION_TRIGGER: TriggerSpec("FORCED", "ACTIVATED", ((ACTIVATE_CODE_KEY, HAND_IGNITION_CODE_KEY),),
                                       "EffectCond_SkeletonGate", True),
    "ON_OPP_ACTIVATE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_CARD_ACTIVATE"),),
                                   "EffectCond_SkelOppActivate", True),
    # Monster event triggers (MONSTER_EVENT_TRIGGERS): the card must be a monster, and face-up on the field. ON_ANY_SPELL
    # and ON_OPP_SUMMON are per copy (every face-up copy fires). ON_BATTLE_DESTROYS is the winner's battle; ON_BATTLE_DAMAGE
    # is the damage this card deals (the dealing monster is the event's zone).
    "ON_ANY_SPELL": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_CARD_ACTIVATE"),),
                                "EffectCond_SkelAnySpell", False),
    "ON_BATTLE_DESTROYS": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_BATTLE_DESTROYS"),),
                                      "EffectCond_SkelBattleDestroys", False),
    "ON_BATTLE_DAMAGE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_BATTLE_DAMAGE"),),
                                    "EffectCond_SkelBattleDamage", False),
    "ON_OPP_SUMMON": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_SUMMON"),),
                                 "EffectCond_SkelOppSummon", False),
    # A Summon by the controller of a face-up Spell or Trap copy (stays_on_field, MY_SUMMON_TRIGGERS). Per copy.
    "ON_MY_SUMMON": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_SUMMON"),),
                                "EffectCond_SkelMySummon", False),
    # A Trap that an opponent's monster's attack declaration opens (the attack window in
    # IsTrapTriggered, trap_effect_hooks.c). One ACTIVATE row of kind TRAP, flagged EFFECT_FLAG_WINDOW_ATTACK.
    "TRAP_ON_ATTACK": TriggerSpec("TRAP", None, (("ACTIVATE", "ACTIVATE"),),
                                  "EffectCond_SkelTrapAttack", False),
    # Trap events (TRAP_EVENT_TRIGGERS): a trap copy of the owner in the backrow of the duelist the event names. The
    # guards (effect_skeleton_triggers.c) count only. A Set copy resolves and leaves the field, unless stays_on_field.
    "TRAP_ON_OPP_TURN_START": TriggerSpec("TRAP", None, (("TRIGGER", "ON_TURN_STANDBY"),),
                                          "EffectCond_SkelTrapOppTurnStart", False),
    "TRAP_ON_MY_STANDBY": TriggerSpec("TRAP", None, (("TRIGGER", "ON_TURN_STANDBY"),),
                                      "EffectCond_SkelTrapMyStandby", False),
    "TRAP_ON_OPP_SPELL": TriggerSpec("TRAP", None, (("TRIGGER", "ON_CARD_ACTIVATE"),),
                                     "EffectCond_SkelTrapOppSpell", False),
    # PG31 (Seven Tools of the Bandit): the opponent activates a Trap (EFFECT_EVENT_ACTIVATE_TRAP, the same ON_CARD_ACTIVATE event
    # as a Spell). SK_NEGATE negates that activation (ActivateSpellEffect destroys the Trap, as for a Spell).
    "TRAP_ON_TRAP": TriggerSpec("TRAP", None, (("TRIGGER", "ON_CARD_ACTIVATE"),),
                                "EffectCond_SkelTrapOppTrap", False),
    "TRAP_ON_BATTLE_DAMAGE_DEALT": TriggerSpec("TRAP", None, (("TRIGGER", "ON_BATTLE_DAMAGE"),),
                                               "EffectCond_SkelTrapBattleDamageDealt", False),
    "TRAP_ON_DIRECT_DAMAGE_TAKEN": TriggerSpec("TRAP", None, (("TRIGGER", "ON_BATTLE_DAMAGE"),),
                                               "EffectCond_SkelTrapDirectDamageTaken", False),
    "TRAP_ON_DAMAGE_TAKEN": TriggerSpec("TRAP", None,
                                        (("TRIGGER", "ON_LP_LOSS"), ("TRIGGER", "ON_BATTLE_DAMAGE")),
                                        "EffectCond_SkelTrapDamageTaken", False),
    # Any Spell activation by either duelist (the copies on both backrows; stays_on_field, so every copy counts).
    "TRAP_ON_ANY_SPELL": TriggerSpec("TRAP", None, (("TRIGGER", "ON_CARD_ACTIVATE"),),
                                     "EffectCond_SkelTrapAnySpell", False),
    # A card left a field zone for the Graveyard (EFFECT_EVENT_ON_SENT_TO_GY; effect_events.c). Either backrow; "event_filter"
    # picks the cards (the row's eventFilter). A copy never reacts to its own leaving.
    "TRAP_ON_CARD_SENT_TO_GY": TriggerSpec("TRAP", None, (("TRIGGER", "ON_SENT_TO_GY"),),
                                           "EffectCond_SkelTrapCardSentToGy", False),
    # A draw action (EFFECT_EVENT_ON_DRAW, EffectEvent_EmitDraw): TRAP_ON_OPP_DRAW is the opponent's draw outside a Draw Phase,
    # TRAP_ON_MY_DRAW the controller's draw in any phase. Both need stays_on_field and "copy" (DRAW_TRAP_TRIGGERS).
    # DT6 (Soul Levy): a Special Summon of the trap's opponent (EFFECT_EVENT_ON_SUMMON, summon_mode SPECIAL). Per copy (Set or
    # face-up), stays_on_field; one event per Special Summon action (the batch rule, EffectCond_SkelTrapOppSummon).
    "TRAP_ON_OPP_SUMMON": TriggerSpec("TRAP", None, (("TRIGGER", "ON_SUMMON"),),
                                      "EffectCond_SkelTrapOppSummon", False),
    "TRAP_ON_OPP_DRAW": TriggerSpec("TRAP", None, (("TRIGGER", "ON_DRAW"),),
                                    "EffectCond_SkelTrapOppDraw", False),
    "TRAP_ON_MY_DRAW": TriggerSpec("TRAP", None, (("TRIGGER", "ON_DRAW"),),
                                   "EffectCond_SkelTrapMyDraw", False),
    # PG42 (Forced Requisition): the controller's own discard from its hand (EFFECT_EVENT_ON_DISCARD, EffectEvent_EmitDiscard). Per
    # copy, Set or face-up (stays_on_field, the continuing effect). The opponent's discards never run it.
    "TRAP_ON_MY_DISCARD": TriggerSpec("TRAP", None, (("TRIGGER", "ON_DISCARD"),),
                                      "EffectCond_SkelTrapMyDiscard", False),
    # Attack triggers (monsters): ON_ATTACK_DECLARED fires for the attacker, "event_filter" matches the attack target and
    # "target": "EVENT" is that target. ON_ATTACKED fires for the attacked monster; "timing" BEFORE (default) or AFTER_DAMAGE.
    "ON_ATTACK_DECLARED": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_ATTACK_DECLARED"),),
                                      "EffectCond_SkelAttackDeclared", False),
    "ON_ATTACKED": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_ATTACKED"),),
                               "EffectCond_SkelAttacked", False),
    # A Set monster turned face-up: a Flip Summon / flip effect, or a flip by battle (EffectEvent_EmitFlipped). Gated like
    # ON_SUMMON: the row fires when its steps have a target. Monsters only (MONSTER_EVENT_TRIGGERS).
    "ON_FLIP": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_FLIP"),),
                           "EffectCond_SkelSelfFlipped", False),
    # LP triggers (LP_WHO_TRIGGERS): a face-up monster or a face-up Spell / Trap (stays_on_field) of the card's own, on the
    # side of the duelist named by "who". ON_LP_GAIN is EFFECT_EVENT_ON_LP_GAIN; ON_EFFECT_DAMAGE is ON_LP_LOSS with the
    # EFFECT flag (an effect's damage, not battle damage). The guard is EffectCond_Skel<condition>Self or ...Opp, by "who".
    "ON_LP_GAIN": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_LP_GAIN"),),
                              "EffectCond_SkelLpGain", False),
    "ON_EFFECT_DAMAGE": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_LP_LOSS"),),
                                    "EffectCond_SkelEffectDamage", False),
}

# "who" (ON_LP_GAIN and ON_EFFECT_DAMAGE only, required there): the duelist whose LP changed, relative to the card's
# controller. SELF: the controller; OPP: the opponent. The guard name ends in Self or Opp (EffectCond_SkelLpGainSelf, ...).
LP_WHO_TRIGGERS = frozenset({"ON_LP_GAIN", "ON_EFFECT_DAMAGE"})
LP_WHO_VALUES = ("SELF", "OPP")

# Monster event triggers: the card must be a monster (not a Spell or Trap card).
MONSTER_EVENT_TRIGGERS = frozenset({"ON_ANY_SPELL", "ON_BATTLE_DESTROYS", "ON_BATTLE_DAMAGE", "ON_OPP_SUMMON",
                                    "ON_ATTACK_DECLARED", "ON_ATTACKED", "ON_FLIP", "ON_BATTLED", "ON_END_OF_BATTLE_PHASE"})
# ON_BATTLED row conditions (PG23): each key is a summonMode bit of the row, read by EffectCond_SkelBattled (effect_skeleton_triggers.c).
# The event's flags are EFFECT_EVENT_BATTLED_* (include/effect_events.h); the bit values are BATTLED_ROW_* in effect_skeleton_triggers.c.
BATTLED_KEY_BITS = {"self_attacked": 0x01, "self_defense": 0x02, "opp_not_destroyed": 0x04, "opp_atk_lt_self_def": 0x08}
# "timing" (ON_ATTACKED only): BEFORE (the battle, default) or AFTER_DAMAGE (EFFECT_FLAG_ATTACK_AFTER_DAMAGE).
ATTACK_TIMINGS = ("BEFORE", "AFTER_DAMAGE")

# The trap event triggers (every TRAP_ON_* except TRAP_ON_ATTACK, which is the attack window). TRAP_ON_MY_STANDBY fires
# only while the trap is face-up, so it needs stays_on_field.
TRAP_EVENT_TRIGGERS = frozenset({"TRAP_ON_OPP_TURN_START", "TRAP_ON_MY_STANDBY", "TRAP_ON_OPP_SPELL", "TRAP_ON_TRAP", "TRAP_ON_OPP_SUMMON",
                                 "TRAP_ON_BATTLE_DAMAGE_DEALT", "TRAP_ON_DIRECT_DAMAGE_TAKEN",
                                 "TRAP_ON_DAMAGE_TAKEN", "TRAP_ON_ANY_SPELL", "TRAP_ON_CARD_SENT_TO_GY",
                                 "TRAP_ON_OPP_DRAW", "TRAP_ON_MY_DRAW", "TRAP_ON_MY_DISCARD"})
# Draw trap triggers (ON_DRAW). "copy" is required: "SET" runs the row for a Set copy only (the activation, which turns the copy
# face-up and keeps it, stays_on_field), "FACE_UP" for a face-up copy only (the reaction). A trigger may appear twice on one card
# only with the two copies, and the FACE_UP entry must come first (check_draw_copies).
DRAW_TRAP_TRIGGERS = frozenset({"TRAP_ON_OPP_DRAW", "TRAP_ON_MY_DRAW"})
# INF11: the sent-to-GY trap row takes "copy" too (SET: EFFECT_FLAG_SET_COPY_ONLY; FACE_UP: EFFECT_FLAG_FACE_UP_COPY_ONLY).
SENT_TO_GY_COPY_TRIGGER = "TRAP_ON_CARD_SENT_TO_GY"
SENT_TO_GY_COPY_FLAGS = {"SET": "EFFECT_FLAG_SET_COPY_ONLY", "FACE_UP": "EFFECT_FLAG_FACE_UP_COPY_ONLY"}
# PG28 (Drop Off): TRAP_ON_OPP_DRAW with "normal_draw": true runs only for the opponent's Draw Phase normal draw.
DROP_OFF_NORMAL_DRAW_CONDITION = "EffectCond_SkelTrapOppNormalDraw"
COPY_VALUES = {"SET": "EFFECT_FLAG_SET_COPY_ONLY", "FACE_UP": "EFFECT_FLAG_FACE_UP_COPY_ONLY"}
# Trigger rows that take "event_filter": the card the event names must match it (the script's eventFilter).
EVENT_FILTER_TRIGGERS = frozenset({"TRAP_ON_CARD_SENT_TO_GY", "ON_ATTACK_DECLARED", "ON_ANY_SPELL", "TRAP_ON_OPP_SPELL",
                                   "ON_ANY_SENT_TO_GY", "TRAP_ON_ATTACK"})
# "target": "ATTACKER" is read from the attack window (TRAP_ON_ATTACK) or from the battle-damage event that names the
# monster (TRAP_ON_DIRECT_DAMAGE_TAKEN). SK_NEGATE is for an activation: an opponent's Spell (ON_OPP_ACTIVATE, TRAP_ON_OPP_SPELL).
ATTACKER_TRIGGERS = frozenset({"TRAP_ON_ATTACK", "TRAP_ON_DIRECT_DAMAGE_TAKEN"})
SK_NEGATE_TRIGGERS = frozenset({"ON_OPP_ACTIVATE", "TRAP_ON_OPP_SPELL", "TRAP_ON_TRAP"})
# Triggers whose guard runs EffectCond_SkeletonGate (the activation gate). SK_REQUIRE is a gate, so only these may use it:
# anywhere else it would never be checked.
# PG35: SPELL_IGNITION runs the same activation gate (EffectCond_SkeletonGate), so it takes SK_REQUIRE too.
# INF18 (block 1): HAND_IGNITION and GY_IGNITION take SK_REQUIRE too (their guard is EffectCond_SkeletonGate, as the others).
REQUIRE_TRIGGERS = frozenset({"ACTIVATE", "IGNITION", "SPELL_IGNITION", "TRAP_ON_ATTACK", "HAND_IGNITION", "GY_IGNITION"}) | TRAP_EVENT_TRIGGERS

# Graveyard turn triggers (GY_STANDBY, GY_END_PHASE): a card in a Graveyard, per copy, on the turn boundary. A step may not move a
# Graveyard card (the copies' Graveyard positions would shift); see _check_graveyard_trigger_steps.
GY_TRIGGERS = frozenset({"GY_STANDBY", "GY_END_PHASE"})
# Monster and Standby triggers whose guard runs the target gate (SkelTargetGate in effect_skeleton_triggers.c): the row
# fires only when its steps have a target. A row that must fire with no target (its behaviour before the gate) sets
# "fires_without_target": true, which gives EFFECT_FLAG_FIRES_WITHOUT_TARGET and skips the gate. PERMANENT and RULE are
# not here. The gate also lets SK_REQUIRE through on these triggers (REQUIRE_TRIGGERS).
GATED_TRIGGERS = frozenset({"ON_SUMMON", "ON_FLIP", "ON_STANDBY", "ON_END_PHASE", "ON_BATTLE_DESTROYS", "ON_BATTLE_DAMAGE",
                            "ON_ANY_SPELL", "ON_OPP_SUMMON", "ON_MY_SUMMON", "ON_OPP_ACTIVATE", "ON_DESTROYED",
                            "ON_BATTLE_DESTROYED", "ON_ATTACK_DECLARED", "ON_ATTACKED", "ON_LP_GAIN", "ON_EFFECT_DAMAGE", "ON_BATTLED",
                            "ON_SENT_TO_GY", "ON_ANY_SENT_TO_GY", "ON_ADDED_TO_HAND_FROM_DECK", "ON_END_OF_BATTLE_PHASE"}) | GY_TRIGGERS
REQUIRE_TRIGGERS = REQUIRE_TRIGGERS | GATED_TRIGGERS

# Trigger rows that carry a trap-window flag. The window check (Effect_TrapAttackWindowShouldActivate) reads
# only rows with the flag, and only inside the attack window (gTrapWindowKind, effect_trap_window.h).
WINDOW_FLAG_TRIGGERS = {"TRAP_ON_ATTACK": "EFFECT_FLAG_WINDOW_ATTACK"}

# Triggers that take "stays_on_field": true (the trap or spell stays face-up after it resolves).
STAYS_ON_FIELD_TRIGGERS = frozenset({"ACTIVATE", "TRAP_ON_ATTACK", "ON_MY_SUMMON", "ON_ANY_EQUIP", "ON_ANY_EQUIP_LEAVE",
                                     "SPELL_IGNITION"}) | TRAP_EVENT_TRIGGERS
# PG30: Spell rows on a face-up Continuous Spell (kind SPELL, stays_on_field). Per copy, both backrows.
SPELL_EQUIP_TRIGGERS = frozenset({"ON_ANY_EQUIP", "ON_ANY_EQUIP_LEAVE"})

# Turn triggers that run once per face-up copy on a side (the Nightmare Wheel loop). The rows get
# EFFECT_FLAG_PER_COPY; the engine's per-copy loop (effect.c RunPerCopyRow) reads it.
PER_COPY_TRIGGERS = frozenset({"ON_STANDBY", "ON_END_PHASE", "ON_ANY_SPELL", "ON_OPP_SUMMON", "ON_MY_SUMMON", "ON_LP_GAIN",
                               "ON_EFFECT_DAMAGE", "ON_ANY_EQUIP", "ON_ANY_EQUIP_LEAVE"}) | GY_TRIGGERS | TRAP_EVENT_TRIGGERS

# Triggers whose "opt" key may be false. IGNITION is once per turn by default; a card whose own cost
# limits it (Breaker: one counter) sets "opt": false and the row has no EFFECT_FLAG_OPT. Other triggers
# keep their forced OPT.
OPT_OVERRIDABLE_TRIGGERS = frozenset({"IGNITION", GY_IGNITION_TRIGGER, HAND_IGNITION_TRIGGER})

# "optional": true (EFFECT_FLAG_OPTIONAL, effect.c EffectOptionalAccepts): the controller may decline the row before its cost.
# Only the rows that fire on their own are allowed: the ON_* events and the Graveyard / Standby turn triggers. An activation, an
# IGNITION, a PERMANENT or a Trap window is the player's own choice already, so it is refused (_check_optional_row).
OPTIONAL_TRIGGERS = frozenset(t for t in TRIGGER_SPECS if t.startswith("ON_")) | GY_TRIGGERS


# PG36 attack-window keys (TRAP_ON_ATTACK entries only, each true or absent):
#   "prompt": a row that does not negate the attack. It runs in the pass-through after the attack goes on, and the controller
#     is asked (EFFECT_FLAG_WINDOW_PROMPT). It may not carry SK_NEGATE_ATTACK.
#   "negates_attack": the window opens for a row with no SK_NEGATE_ATTACK step; the trap's steps run in the window and the
#     attack is stopped there (EFFECT_FLAG_NEGATES_ATTACK). The attacker is not locked (SK_NEGATE_ATTACK is what locks).
#   "attacker_tribute_summoned": the window opens only when the attacking monster was Tribute Summoned (EFFECT_FLAG_ATTACKER_TRIBUTE).
ATTACK_WINDOW_KEYS = ("prompt", "negates_attack", "attacker_tribute_summoned")


def _check_attack_window_keys(s, trigger, where):
    for key in ATTACK_WINDOW_KEYS:
        if key not in s:
            continue
        if s[key] is not True:
            raise SystemExit(f"{where}: {key} must be true, got {s[key]!r}")
        if trigger != "TRAP_ON_ATTACK":
            raise SystemExit(f"{where}: {key} is only for TRAP_ON_ATTACK entries, got {trigger}")
    has_negate_step = any(isinstance(st, dict) and st.get("op") == "SK_NEGATE_ATTACK" for st in s.get("steps", []))
    if s.get("prompt") and s.get("negates_attack"):
        raise SystemExit(f"{where}: prompt is for a row that does not negate the attack; negates_attack opens the window")
    if s.get("prompt") and has_negate_step:
        raise SystemExit(f"{where}: prompt cannot be used with SK_NEGATE_ATTACK (the window already offers that row)")
    if s.get("negates_attack") and has_negate_step:
        raise SystemExit(f"{where}: negates_attack is redundant with SK_NEGATE_ATTACK; drop one")


def _check_optional_row(s: dict, trigger: str, where: str) -> None:
    """"optional" (a trigger entry): must be exactly true, and only on a row in OPTIONAL_TRIGGERS, or on the SET copy of a draw
    trap (the Set Trap's activation: the player is asked, as an ON_* row is)."""
    if s["optional"] is not True:
        raise SystemExit(f"{where}: optional must be true (leave the key out for a row that always runs), "
                         f"got {s['optional']!r}")
    if trigger in DRAW_TRAP_TRIGGERS and s.get("copy") == "SET":
        return
    # INF11 (Snake Whistle): the SET copy of a sent-to-GY trap row (a Normal Trap, its Set copy) asks the player too.
    if trigger == SENT_TO_GY_COPY_TRIGGER and s.get("copy") == "SET":
        return
    if trigger not in OPTIONAL_TRIGGERS:
        raise SystemExit(f"{where}: optional is only for the rows that fire on their own {sorted(OPTIONAL_TRIGGERS)}; "
                         f"{trigger} is the player's own choice (an activation, IGNITION, PERMANENT or a Trap window) "
                         f"and cannot be optional")


# Keys only a trigger entry may use.
TRIGGER_ONLY_KEYS = frozenset({"trigger", "opt", "optional", "show_text", "stays_on_field", "fires_without_target",
                               "prompt", "negates_attack", "attacker_tribute_summoned",
                               "once_per_duel",
                               "event_filter", "timing", "while", "summon_mode", "who", "from", "cause", "was_face_down",
                               "tributes", "tributed_filter", "copy", "tributes_min", "summon_from",
                               "turn", "battle_position", "self_attacked", "self_defense", "opp_not_destroyed",
                               "opp_atk_lt_self_def", "flip_summon", "decider", "normal_draw", "to_opp_gy",
                               "own_gy", "as_defender", "steps_per_copy_unused_marker"})

# "summon_mode" (ON_SUMMON and ON_OPP_SUMMON only): the row fires only for a summon of that mode. Each value is an
# EFFECT_SUMMON_* bit (include/effect_events.h); ev.flags holds the bits of the summon. A row with no key fires for any summon.
SUMMON_MODE_TRIGGERS = frozenset({"ON_SUMMON", "ON_OPP_SUMMON", "ON_MY_SUMMON", "TRAP_ON_OPP_SUMMON"})
# ON_MY_SUMMON (Spell or Trap): the card must be a face-up Spell or Trap that stays on the field (a Continuous card).
MY_SUMMON_TRIGGERS = frozenset({"ON_MY_SUMMON"})
# "summon_from" (ON_SUMMON, summon_mode SPECIAL): the zone the Special Summon came from. Stored as the EFFECT_SUMMON_FROM_* bits
# in the summonMode byte (0xE0; include/effect_events.h). An event with no known source matches no such row.
SUMMON_FROM_BITS = {"HAND": 0x20, "DECK": 0x40, "GRAVEYARD": 0x80}
SUMMON_MODE_BITS = {"NORMAL": 0x01, "TRIBUTE": 0x02, "SPECIAL": 0x04, "FUSION": 0x08, "SYNCHRO": 0x10}
# "tributes" and "tributed_filter" (ON_SUMMON only, with summon_mode TRIBUTE): "tributes" is the exact tribute count 1..3,
# stored in the summonMode byte's 0xC0 bits (count << 6, so 0 = any count; the mode bits stay in 0x1F). "tributed_filter" is
# a card-data filter that one card paid as a tribute must match; it is stored in the row's eventFilter (ON_SUMMON has no
# event_filter), so no table column is added. The runtime reads the record in EffectCond_SkelSelfSummoned.
SUMMON_TRIBUTE_KEYS = frozenset({"tributes", "tributed_filter"})
SUMMON_TRIBUTE_MAX = 3
SUMMON_TRIBUTE_SHIFT = 6

# "from" and "cause" (ON_SENT_TO_GY only): the row fires only for a send that holds one of the named bits (a list is any of
# them). The bits are the EFFECT_EVENT_SENT_* flags (include/effect_events.h); a row stores the from bits in the low three
# bits of its summonMode byte and the cause bits in 0x30, so no table column is added.
SENT_TO_GY_TRIGGER = "ON_SENT_TO_GY"
# PG44: the Field Spell row that reads any card's send (ON_ANY_SENT_TO_GY) takes from / cause like ON_SENT_TO_GY.
SENT_TO_GY_TRIGGERS = frozenset({"ON_SENT_TO_GY", "ON_ANY_SENT_TO_GY"})
SENT_TO_GY_FROM_BITS = {"FIELD": 0x01, "HAND": 0x02, "DECK": 0x04}
# DT3: "OPP_EFFECT" is EFFECT_EVENT_SENT_BY_OPPONENT (0x40): the send was made by the opposing duelist's effect (Despair from the Dark).
SENT_TO_GY_CAUSE_BITS = {"BATTLE": 0x10, "EFFECT": 0x20, "OPP_EFFECT": 0x40,
                         # DT6 (Statue of the Wicked): a destruction by anyone (EFFECT_EVENT_SENT_BY_DESTROY, battle or effect).
                         "DESTROYED": 0x08,
                         # DT7 (Dark Magician the Magician of Black Magic): a destruction by a card effect, both bits (0x28). The
                         # runtime (SentByGroupHolds, effect_skeleton_triggers.c) reads these two bits together; it is not a list item.
                         "DESTROYED_BY_EFFECT": 0x28}
SENT_TO_GY_BOTH_CAUSE = "DESTROYED_BY_EFFECT"
SENT_TO_GY_KEYS = frozenset({"from", "cause", "was_face_down"})
# DT6: "was_face_down": true (ON_SENT_TO_GY only): the card was face-down on the field when it was sent (summonMode 0x80).
SENT_TO_GY_FACE_DOWN_BIT = 0x80
# PG30: summonMode bit of a TRAP_ON_CARD_SENT_TO_GY row with "to_opp_gy": true (the sent card's owner is the copy's opponent).
TO_OPP_GY_ROW_BIT = 0x40
# Triggers that fire on the same destruction as ON_SENT_TO_GY: a card may not carry both.
SENT_TO_GY_DOUBLE_FIRE = frozenset({"ON_DESTROYED", "ON_BATTLE_DESTROYED"})

# "while" (any scripts entry with a trigger): one condition that the row needs to hold. Exactly one key per entry.
# Each key maps to an EFFECT_WHILE_* kind (include/effect.h); the bool forms take true only. Effect_WhileHolds reads it.
WHILE_KIND_OF = {
    "field": "FIELD",
    "self_position": "SELF_POSITION",
    "opp_only_defense": "OPP_ONLY_DEFENSE",
    "opp_only_faceup_atk_min": "OPP_ONLY_FACEUP_ATK_MIN",
    "self_hand_and_backrow_empty": "SELF_HAND_AND_BACKROW_EMPTY",
    "opp_turn": "OPP_TURN",
    # PG24: no other face-up monster of the owner's side has the type (no_other_own_type: a TYPE name, e.g. INSECT).
    "no_other_own_type": "NO_OTHER_OWN_TYPE",
    # PG24: the owner was Summoned (face-up) or flipped face-up this turn (the marker cleared at the turn boundary).
    "self_summoned_or_flipped_this_turn": "SUMMONED_OR_FLIPPED_THIS_TURN",
    # PG30 (Tornado Wall): Umi is on the field (the legacy FieldHasUmi test). true: on; false: the negation (param 1).
    "umi_on_field": "UMI_ON_FIELD",
    # PG32 (Mask of Dispel): the card the Mask marked is gone from its cell (true); false is the negation (param 1).
    "marked_gone": "MARKED_GONE",
    # PG37 (Armed Dragon LV5, Horus LV4): the owner destroyed a monster by battle this turn (true only).
    "self_battle_killed_this_turn": "BATTLE_KILLED_THIS_TURN",
    # GB1 (Gladiator Beast tag-out, stat clauses, on-summon clauses): the owner was Special Summoned by the effect of a Gladiator
    # Beast (the legacy TAG_SS zone mark, set by PlaceMonsterFromId for "summon_tag": "GB"), and the owner attacked or was attacked
    # this turn (the legacy battled mark, cleared at the turn start). Bool forms, true only.
    "self_summoned_by_gb": "SUMMONED_BY_GB",
    "self_battled_this_turn": "BATTLED_THIS_TURN",
    # GB2: the owner's monster was Special Summoned (any special mode; gEffectSpecialSummoned), and both GB marks at once
    # (summoned by a Gladiator Beast effect and battled this turn: Torax, Secutor). Bool forms, true only.
    "self_special_summoned": "SELF_SPECIAL_SUMMONED",
    "self_summoned_by_gb_and_battled": "SUMMONED_BY_GB_AND_BATTLED",
    # B2 (Aromage Cananga, Bergamot): the owner's controller's LP is higher / lower than the opponent's (fixed LP slots,
    # Effect_WhileHolds). Bool forms, true only.
    "lp_higher": "LP_HIGHER",
    "lp_lower": "LP_LOWER",
    # INF8 (Elemental HERO Mariner): the owner controls at least one face-down card in its Spell & Trap zones (a backrow zone
    # with a card that is not face-up). Bool form, true only.
    "self_backrow_face_down": "SELF_BACKROW_FACE_DOWN",
    # INF8 (Boot Up Soldier Dread Dynamo): the owner controls a monster matching a filter object (the owner's own monster row,
    # the owner excluded; face-down monsters count, as the approved text and the legacy). The param is the filter index.
    "self_controls_monster": "SELF_CONTROLS_MONSTER",
    # INF9 (Captain Gold's destroy clause): the field is NOT the named field (a vanilla or a FIELD_CUSTOM_* name; the
    # param is the field index, compared with gDuel.field). Bool forms take a field name only.
    "field_not": "FIELD_NOT",
    # INF9 (Evil HERO Adusted Gold's attack clause): the owner controls no monster matching a filter object (the owner
    # excluded, face-down monsters count; the negation of self_controls_monster). The param is the filter index.
    "self_controls_no_monster": "SELF_CONTROLS_NO_MONSTER",
}
WHILE_ALWAYS_KIND = "ALWAYS"
WHILE_ALWAYS = (WHILE_ALWAYS_KIND, "0")
WHILE_POSITION_ENUM = {"ATTACK": "EFFECT_POS_ATTACK", "DEFENSE": "EFFECT_POS_DEFENSE"}
WHILE_ATK_MIN = 1
WHILE_ATK_MAX = 10000
WHILE_KIND_NAMES = ("ALWAYS",) + tuple(WHILE_KIND_OF.values())
DUEL_FIELDS_H = ROOT / "include" / "constants" / "duel_fields.h"
TRIGGER_ENTRY_KEYS = TRIGGER_ONLY_KEYS | frozenset({"cardId", "kind", "meta", "steps",
                                                    "canActivate", "afterSteps"})
# Monster / continuous trigger kinds allowed from the manifest (ACTIVATED is IGNITION only).
MANIFEST_TRIGGER_KINDS = frozenset({"SPELL", "TRAP", "PERMANENT", "TURN"})

# RULE entries: passive restriction / permission flags of a monster. No steps, no script, no registry
# row. The names are EFFECT_RULE_<name> in include/effect.h (check_rule_enum). One RULE entry per card.
RULE_TRIGGER = "RULE"
# Zone flags: the ones Effect_ZoneHasRule reads on a monster zone. A monster carries them itself; a
# bound target (SK_BIND) or a grant (a face-up Spell or Trap "grant" row) can carry any of them too.
ZONE_RULE_NAMES = ("PIERCING", "CANNOT_ATTACK", "EXTRA_ATTACK", "DIRECT_ATTACK",
                   "CANNOT_BE_DESTROYED_BY_BATTLE", "CANNOT_CHANGE_POSITION",
                   "UNTARGETABLE_BY_SPELLS", "NO_TRAPS_ON_YOUR_TURN",
                   "ATTACK_ONLY_IF_ALONE", "EXTRA_ATTACK_MONSTERS_ONLY",
                   "CANNOT_BE_ATTACKED", "MUST_BE_ATTACKED", "IMMUNE_TO_SPELLS", "IMMUNE_TO_OPP_SPELLS",
                   # INF16 (Evil HERO Infernal Sniper): a zone flag, read by Duel_DestroyZone while a Spell resolves (effect.h bit 41).
                   "CANNOT_BE_DESTROYED_BY_SPELLS",
                   # INF23 (Elemental HERO Wildheart): a zone flag, read while a Trap resolves (effect.h bit 42).
                   "IMMUNE_TO_TRAPS")
# PG12 self-only zone flags: read by battle code on the monster's own zone. They take no grant or bind (the value is per card).
# PG33 Cat's Ear Tribe: self only too (no grant, no bind); the battle reads it in effect_opp_battler_atk.c.
SELF_ONLY_RULE_NAMES = ("BATTLE_IMMUNE_VS_ATK_MIN", "DOUBLE_DIRECT_BATTLE_DAMAGE", "BATTLE_DAMAGE_AS_EFFECT",
                        "MUST_ATTACK", "OPP_BATTLER_ORIGINAL_ATK_200", "CANNOT_SWITCH_CONTROL",
                        # B1 (Ancient Gear Soldier): the attacker's zone locks the opponent's Spells and Traps (effect_attack_lock.c).
                        "ATTACK_LOCKS_OPP_SPELL_TRAP")
ZONE_RULE_NAMES = ZONE_RULE_NAMES + SELF_ONLY_RULE_NAMES
# Global flags: an activation lock while the card is face-up, for any card kind (no grant, no target).
# PG5 global rules: a face-up card on either side (monster or backrow) locks for both duelists, or for the opponent of its
# controller (OPP_*). Read by Effect_GlobalRuleActive / Effect_GlobalRuleAgainstDuelist (effect_global_rules.c).
# PG9: NO_SPELL_LP_COST (Spell Economics) helps only its controller: the rule is read for the duelist whose side holds the card
# (Effect_GlobalRuleOfDuelist), not for both sides.
# PG12: BATTLE_IMMUNE_EQUAL_ATK (Kishido Spirit) helps only its controller (OfDuelist reader, like NO_SPELL_LP_COST).
# BATTLE_DAMAGE_ZERO_FOR_TYPE and SS_ONLY_ATTRIBUTE restrict both players (param readers, effect_global_rules.c).
# PG16: ATTACK_COST_LP and HAND_PLAY_COST_LP charge both players (the active duelist pays the summed param, effect_cost_rules.c);
# ATTACK_COST_MILL_OPP is read for the attacker against the side opposite its owner (AgainstDuelist, MaxParamAgainst).
GLOBAL_RULE_NAMES = ("NO_TRAPS", "NO_SPELLS", "NO_ATTACK_ON_SUMMON_TURN", "OPP_NO_TRAPS_IN_BATTLE_PHASE",
                     "OPP_DRAW_ONLY_IN_DRAW_PHASE", "NO_TRIBUTES", "ONE_ATTACK_PER_BATTLE_PHASE", "NO_SPELL_LP_COST",
                     "BATTLE_IMMUNE_EQUAL_ATK", "BATTLE_DAMAGE_ZERO_FOR_TYPE", "SS_ONLY_ATTRIBUTE",
                     "ATTACK_COST_LP", "ATTACK_COST_MILL_OPP", "HAND_PLAY_COST_LP",
                     # PG30 (Tornado Wall): the controller of a face-up card with this flag takes no battle damage (own side only).
                     "NO_BATTLE_DAMAGE_TO_CONTROLLER",
                     # PG32 (Kaiser Colosseum): the controller's monster cap on the opponent's placements (effect_global_rules.c).
                     "OPP_MONSTER_CAP_BY_MINE",
                     # PG43 (Imperial Order): every Spell's effect is negated while a face-up card with this flag stands.
                     "NEGATE_SPELL_EFFECTS",
                     # PG44 (Pandemonium, a Field Spell): no LP is paid in a Standby Phase for an Archfiend monster (both sides).
                     "NO_ARCHFIEND_UPKEEP",
                     # INF16 (Power Filter): no monster at or below the param's ATK can be Special Summoned (both players).
                     "SS_BLOCK_ATK_MAX")
RULE_FLAG_NAMES = ZONE_RULE_NAMES + GLOBAL_RULE_NAMES
RULE_ENUM = {name: f"EFFECT_RULE_{name}" for name in RULE_FLAG_NAMES}
# The flags a "grant" row (a Spell or Trap that gives rules to matching monsters) may carry.
GRANT_RULE_NAMES = tuple(n for n in ZONE_RULE_NAMES if n not in SELF_ONLY_RULE_NAMES)
# SK_BIND rules: the zone flags a binding reaches (Effect_ZoneHasRule reads the binding in every zone-aware
# reader). The global activation locks (NO_TRAPS, NO_SPELLS) are not per monster, so they are refused here.
BIND_RULE_NAMES = tuple(n for n in ZONE_RULE_NAMES if n not in SELF_ONLY_RULE_NAMES)
RULE_ENTRY_KEYS = frozenset({"cardId", "trigger", "rules", "grant", "while", "param"})
# PG12: the flags that read the RULE row's "param" (one per card), and how the param is written in the manifest:
# "int" = a plain number 1..65535 (an ATK); "TYPE" / "ATTRIBUTE" = a short name (FAIRY, WIND) mapped to the TYPE_* /
# ATTRIBUTE_* constant in include/constants/card_enums.h. The row emits the C constant (or the number) in its param column.
PARAM_RULE_KINDS = {"BATTLE_IMMUNE_VS_ATK_MIN": "int", "BATTLE_DAMAGE_ZERO_FOR_TYPE": "TYPE",
                    "SS_ONLY_ATTRIBUTE": "ATTRIBUTE", "SS_BLOCK_ATK_MAX": "int", "ATTACK_COST_LP": "int", "ATTACK_COST_MILL_OPP": "int",
                    "HAND_PLAY_COST_LP": "int"}
PARAM_NAMES = {"TYPE": {"FAIRY": "TYPE_FAIRY"}, "ATTRIBUTE": {"WIND": "ATTRIBUTE_WIND"}}
GRANT_KEYS = frozenset({"who", "filter"})
GRANT_WHO = ("SELF", "OPP", "BOTH")
# Keys a RULE entry may not carry: it is not a script, so these have no meaning on it.
RULE_FORBIDDEN_KEYS = ("steps", "opt", "optional", "show_text", "stays_on_field", "kind", "meta",
                       "canActivate", "afterSteps")
RULE_ONLY_KEYS = frozenset({"rules", "grant"})
# Card colors in tools/card_data_manifest.json that cannot take RULE flags.
NON_MONSTER_COLORS = frozenset({"SPELL_CARD", "TRAP_CARD"})


def _load_name_set(path: Path, enum_name: str) -> frozenset[str]:
    return frozenset(name for name, _ in _enum_items(path, enum_name))


TYPE_NAMES = None  # filled lazily from include/card.h (enum CardType)
ATTRIBUTE_NAMES = None  # filled lazily from include/card.h (enum CardAttribute)
CARD_H = ROOT / "include" / "card.h"
CARD_ENUMS_H = ROOT / "include" / "constants" / "card_enums.h"


def _type_name(value: str, where: str) -> str:
    global TYPE_NAMES
    if TYPE_NAMES is None:
        # card.h's enum, plus the card_enums.h macros (TYPE_SEA_SERPENT is only there; the card data uses both headers).
        TYPE_NAMES = _load_name_set(CARD_H, "CardType") | _load_define_names(CARD_ENUMS_H, "TYPE_")
    if not isinstance(value, str) or not value.isupper() or f"TYPE_{value}" not in TYPE_NAMES:
        raise SystemExit(f"{where}: unknown card type {value!r}")
    return f"TYPE_{value}"


def _load_define_names(path: Path, prefix: str) -> frozenset[str]:
    """Names of the object-like #defines in path that start with prefix (e.g. TYPE_FISH 12)."""
    text = path.read_text(encoding="utf-8")
    return frozenset(m.group(1) for m in re.finditer(r"^\s*#define\s+(" + prefix + r"\w+)\s+\d+", text, re.M))


def _attribute_name(value: str, where: str) -> str:
    global ATTRIBUTE_NAMES
    if ATTRIBUTE_NAMES is None:
        ATTRIBUTE_NAMES = _load_name_set(CARD_H, "CardAttribute")
    if not value.isupper() or f"ATTRIBUTE_{value}" not in ATTRIBUTE_NAMES:
        raise SystemExit(f"{where}: unknown attribute {value!r}")
    return f"ATTRIBUTE_{value}"


def _enum_value(table: dict, value, field: str, where: str) -> str:
    if not isinstance(value, str) or value not in table:
        raise SystemExit(f"{where}: {field} {value!r} is not one of {sorted(table)}")
    return table[value]


def _int_in(value, lo: int, hi: int, field: str, where: str) -> int:
    if isinstance(value, bool) or not isinstance(value, int) or not lo <= value <= hi:
        raise SystemExit(f"{where}: {field} must be an integer in {lo}..{hi}, got {value!r}")
    return value


def _count_value(value, where: str) -> str:
    if value == "ALL":
        return COUNT_ALL
    return str(_int_in(value, 1, 254, "count", where))


def _max_c(value: int, unbounded: int, sentinel: str) -> str:
    return sentinel if value == unbounded else str(value)


def _c_string(value: str, where: str) -> str:
    if not all(32 <= ord(ch) < 127 for ch in value):
        raise SystemExit(f"{where}: name_contains must be printable ASCII, got {value!r}")
    escaped = value.replace("\\", "\\\\").replace('"', '\\"')
    return f'"{escaped}"'


# TYPE_RITUAL (include/card.h, the 24th CardType). The three Ritual Spells carry it as a number in the card data.
RITUAL_TYPE_VALUE = 23
_CARD_DATA: Optional[dict[str, dict]] = None


def _card_data() -> dict[str, dict]:
    """card_const -> {name, type, attribute, level, atk, def, color, text} from tools/card_data_manifest.json (read once).
    text is the card's description: all pages joined with a space (the pre-GX cards with no description have "")."""
    global _CARD_DATA
    if _CARD_DATA is None:
        data = json.loads(CARD_DATA_MANIFEST.read_text(encoding="utf-8"))
        table: dict[str, dict] = {}
        for c in data.get("cards", []):
            if "card_const" not in c:
                continue
            pages = (c.get("description") or {}).get("pages")
            if isinstance(pages, list):
                text = " ".join(pages)
            elif isinstance(pages, str):
                text = pages
            else:
                text = ""
            table[c["card_const"]] = {
                "name": c.get("card_name", ""), "type": c.get("type", 0), "attribute": c.get("attribute", 0),
                "level": c.get("level", 0), "atk": c.get("atk", 65535), "def": c.get("def", 65535),
                "color": c.get("color", ""), "text": text,
            }
        _CARD_DATA = table
    return _CARD_DATA


def _card_type_name(card: dict):
    """The card's type as a TYPE_* name (the Ritual number becomes TYPE_RITUAL); 0 for CARD_NONE."""
    t = card["type"]
    if t == RITUAL_TYPE_VALUE:
        return "TYPE_RITUAL"
    return t


def _card_kind(card: dict) -> str:
    """The filter card_kind of a card: SPELL (a Ritual Spell too), TRAP, or MONSTER."""
    t = _card_type_name(card)
    if t == "TYPE_SPELL" or t == "TYPE_RITUAL":
        return "SPELL"
    if t == "TYPE_TRAP":
        return "TRAP"
    return "MONSTER"


def _id_set_rows(card_ids: dict[str, int]) -> list[tuple[int, str, dict]]:
    """(numeric id, card_const, card data) for every card of the manifest that has a card id (CARD_NONE left out),
    sorted by id then name, so the sets come out in the same order every build."""
    rows = []
    for const, card in _card_data().items():
        if const == "CARD_NONE" or const not in card_ids:
            continue
        rows.append((card_ids[const], const, card))
    rows.sort(key=lambda r: (r[0], r[1]))
    return rows


def _static_predicate(spec: dict, where: str, card_ids: dict[str, int]):
    """A card-data test for one any_of sub-filter. Only the static keys of ANY_OF_KEYS; the values are checked the same
    way as the FilterTable keys (a bad value is a SystemExit here too)."""
    if not isinstance(spec, dict):
        raise SystemExit(f"{where}: any_of sub-filter must be an object")
    unknown = set(spec) - ANY_OF_KEYS
    if unknown:
        raise SystemExit(f"{where}: any_of sub-filter has keys {sorted(unknown)}; only static card-data keys "
                         f"are allowed there: {sorted(ANY_OF_KEYS)}")
    kind = spec.get("card_kind", "ANY")
    _enum_value(FILTER_KIND_ENUM, kind, "card_kind", where)
    checks = []
    if kind != "ANY":
        checks.append(lambda c, k=kind: _card_kind(c) == k)
    if "type" in spec:
        want = _type_name(spec["type"], where)
        checks.append(lambda c, w=want: _card_type_name(c) == w)
    if "types" in spec:
        if not isinstance(spec["types"], list) or not spec["types"]:
            raise SystemExit(f"{where}: types must be a non-empty list of card types")
        wants = {_type_name(v, where) for v in spec["types"]}
        checks.append(lambda c, w=wants: _card_type_name(c) in w)
    if "attribute" in spec:
        want = _attribute_name(spec["attribute"], where)
        checks.append(lambda c, w=want: c["attribute"] == w)
    if "color" in spec:
        if spec["color"] not in FILTER_COLOR:
            raise SystemExit(f"{where}: color {spec['color']!r} is not one of {sorted(FILTER_COLOR)}")
        want = FILTER_COLOR[spec["color"]]
        checks.append(lambda c, w=want: c["color"] == w)
    lmin = _int_in(spec.get("level_min", 0), 0, 255, "level_min", where)
    lmax = _int_in(spec.get("level_max", 255), 0, 255, "level_max", where)
    amin = _int_in(spec.get("atk_min", 0), 0, 65535, "atk_min", where)
    amax = _int_in(spec.get("atk_max", 65535), 0, 65535, "atk_max", where)
    dmin = _int_in(spec.get("def_min", 0), 0, 65535, "def_min", where)
    dmax = _int_in(spec.get("def_max", 65535), 0, 65535, "def_max", where)
    checks.append(lambda c: lmin <= c["level"] <= lmax)
    checks.append(lambda c: amin <= c["atk"] <= amax)
    checks.append(lambda c: dmin <= c["def"] <= dmax)
    if "card_id" in spec:
        if spec["card_id"] not in card_ids:
            raise SystemExit(f"{where}: unknown card_id {spec['card_id']!r}")
        checks.append(lambda c, const=spec["card_id"]: c["const"] == const)
    if "name_contains" in spec:
        needle = spec["name_contains"]
        _c_string(needle, where)
        checks.append(lambda c, n=needle: n in c["name"])
    return lambda c: all(check(c) for check in checks)


def _id_set_ids(key: str, value, where: str, card_ids: dict[str, int]) -> tuple[list[str], str]:
    """The card constants of one id set (sorted by id) and a label for the log. Raises SystemExit when the set is empty."""
    rows = _id_set_rows(card_ids)
    if key in ("mentions", "mentions_or_named"):
        if not isinstance(value, str) or not value:
            raise SystemExit(f"{where}: {key} must be a card name")
        _c_string(value, where)
        named = {const for _, const, card in rows if card["name"] == value}
        if not named:
            raise SystemExit(f"{where}: {key} {value!r} is not the name of a card in tools/card_data_manifest.json")
        chosen = [const for _, const, card in rows
                  if value in card["text"] and card["name"] != value]
        if key == "mentions_or_named":
            chosen = sorted(set(chosen) | named, key=lambda c: (card_ids[c], c))
        label = f"{key} {value!r}"
    elif key == "coin_toss":
        if value is not True:
            raise SystemExit(f"{where}: coin_toss must be true")
        chosen = [const for _, const, card in rows if "coin" in card["text"].lower()]
        label = "coin_toss"
    elif key == "coin_tossing":
        # DT5 (Arcana Force XIX): the cards whose approved text has an effect that tosses a coin ("toss a coin", any case).
        # Unlike coin_toss, a card that only refers to a coin toss's result (Arcana Call, Reversal of Fate) is not in it.
        if value is not True:
            raise SystemExit(f"{where}: coin_tossing must be true")
        chosen = [const for _, const, card in rows if "toss a coin" in card["text"].lower()]
        label = "coin_tossing"
    else:  # any_of
        if not isinstance(value, list) or not (ANY_OF_MIN <= len(value) <= ANY_OF_MAX):
            raise SystemExit(f"{where}: any_of needs {ANY_OF_MIN}-{ANY_OF_MAX} sub-filters, got "
                             f"{len(value) if isinstance(value, list) else value!r}")
        tests = [_static_predicate(sub, f"{where} any_of[{i}]", card_ids) for i, sub in enumerate(value)]
        chosen = []
        for _, const, card in rows:
            view = dict(card, const=const)
            if any(test(view) for test in tests):
                chosen.append(const)
        label = f"any_of {len(value)} sub-filters"
    if not chosen:
        raise SystemExit(f"{where}: {key} matches no card (the id set is empty)")
    ordered = sorted(set(chosen), key=lambda c: (card_ids[c], c))
    return ordered, label


_SHARED_FILTERS = None
_SHARED_STEPS_RENDERED = False


def _shared_filters(card_table=None):
    """The one FilterTable of a generator run. The while conditions with a filter (self_controls_monster) index into it, so the
    registry and the scripts table share the sEffectFilters numbering (render_scripts_table renders the filters)."""
    global _SHARED_FILTERS
    if _SHARED_FILTERS is None:
        _SHARED_FILTERS = FilterTable(card_table if card_table is not None else load_card_ids())
    return _SHARED_FILTERS


class FilterTable:
    """Deduplicated sEffectFilters rows; index 0 is the empty (match anything) filter."""

    def __init__(self, card_ids: dict[str, int]):
        self.card_ids = card_ids
        self.keys: list[tuple[str, ...]] = [FILTER_EMPTY_KEY]
        self.names: dict[int, str] = {}  # index -> C string literal
        # Id sets (1-based; index 0 is "no id set"): (card constants in id order, the key's label).
        self.id_sets: list[tuple[list[str], str]] = []
        # SK_BIND / SK_EQUIP RULE masks (u64 C expressions). A step's s0 is an index here, because s0 is 32 bits and a
        # mask may use flags at bit 32 and up. Index 0 is the empty mask. Deduplicated, in first-use order.
        self.step_masks: list[str] = ["0"]

    def step_mask_index(self, mask: str) -> int:
        """Index of the u64 RULE mask expression in sEffectStepRuleMasks (EffectStep_RuleMask, effect_scripts.c)."""
        if mask not in self.step_masks:
            self.step_masks.append(mask)
        return self.step_masks.index(mask)

    def index_for(self, spec: dict, card_id: str) -> int:
        where = f"scripts ({card_id}) filter"
        if not isinstance(spec, dict):
            raise SystemExit(f"{where}: must be an object")
        unknown = set(spec) - FILTER_KEYS
        if unknown:
            raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")

        kind = _enum_value(FILTER_KIND_ENUM, spec.get("card_kind", "ANY"), "card_kind", where)
        flags: list[str] = []
        type_c = "0"
        if "type" in spec:
            type_c = _type_name(spec["type"], where)
            flags.append("EFFECT_FILTER_HAS_TYPE")
        mask_c = "0"
        if "types" in spec:
            if "type" in spec:
                raise SystemExit(f"{where}: type and types are exclusive; use one of them")
            mask_c = _type_mask(spec["types"], where)
            flags.append("EFFECT_FILTER_HAS_TYPES")
        attr_c = "0"
        if "attribute" in spec:
            attr_c = _attribute_name(spec["attribute"], where)
            flags.append("EFFECT_FILTER_HAS_ATTRIBUTE")
        color_c = "0"
        if "color" in spec:
            if spec["color"] not in FILTER_COLOR:
                raise SystemExit(f"{where}: color {spec['color']!r} is not one of {sorted(FILTER_COLOR)}")
            color_c = FILTER_COLOR[spec["color"]]
            flags.append("EFFECT_FILTER_HAS_COLOR")
        if "special_summoned" in spec:
            if not isinstance(spec["special_summoned"], bool):
                raise SystemExit(f"{where}: special_summoned must be true or false")
            if spec["special_summoned"]:
                flags.insert(0, "EFFECT_FILTER_SPECIAL_SUMMONED")
        if "highest_atk" in spec:
            if not isinstance(spec["highest_atk"], bool):
                raise SystemExit(f"{where}: highest_atk must be true or false")
            if spec["highest_atk"]:
                if kind != "EFFECT_FILTER_KIND_MONSTER":
                    raise SystemExit(f"{where}: highest_atk needs card_kind MONSTER")
                flags.insert(0, "EFFECT_FILTER_HIGHEST_ATK")
        if spec.get("face_up_only", False) is True:
            flags.insert(0, "EFFECT_FILTER_FACE_UP_ONLY")
        if spec.get("exclude_self", False) is True:
            flags.insert(0, "EFFECT_FILTER_EXCLUDE_SELF")
        if "except_self_name" in spec:
            if not isinstance(spec["except_self_name"], bool):
                raise SystemExit(f"{where}: except_self_name must be true or false")
            if spec["except_self_name"]:
                flags.insert(0, "EFFECT_FILTER_EXCEPT_SELF_NAME")
        if spec.get("face_down_only", False) is True:
            flags.insert(0, "EFFECT_FILTER_FACE_DOWN_ONLY")
        if spec.get("defense_only", False) is True:
            flags.insert(0, "EFFECT_FILTER_DEFENSE_ONLY")
        if "attack_only" in spec:
            if not isinstance(spec["attack_only"], bool):
                raise SystemExit(f"{where}: attack_only must be true or false")
            if spec["attack_only"]:
                if spec.get("defense_only", False) is True:
                    raise SystemExit(f"{where}: attack_only and defense_only are exclusive")
                flags.insert(0, "EFFECT_FILTER_ATTACK_ONLY")
        if "exclude_token" in spec:
            if not isinstance(spec["exclude_token"], bool):
                raise SystemExit(f"{where}: exclude_token must be true or false")
            if spec["exclude_token"]:
                flags.insert(0, "EFFECT_FILTER_EXCLUDE_TOKEN")
        if "atk_max_lp" in spec:
            if not isinstance(spec["atk_max_lp"], bool):
                raise SystemExit(f"{where}: atk_max_lp must be true or false")
            if spec["atk_max_lp"]:
                flags.insert(0, "EFFECT_FILTER_ATK_MAX_LP")
        # PG25 keys. normal_summonable: a monster that can be Normal Summoned or Set (the color and the placement lock, see
        # EFFECT_FILTER_NORMAL_SUMMONABLE). level_rel_last: the Level is LAST CARD's Level + N. deck_level_rel: a tribute candidate
        # whose Level L has a Deck card matching the sub-filter with Level L + its level_rel_last (the sub-filter's own key).
        if "normal_summonable" in spec:
            if spec["normal_summonable"] is not True:
                raise SystemExit(f"{where}: normal_summonable must be true, got {spec['normal_summonable']!r}")
            if spec.get("card_kind") != "MONSTER":
                raise SystemExit(f"{where}: normal_summonable needs card_kind MONSTER")
            flags.insert(0, "EFFECT_FILTER_NORMAL_SUMMONABLE")
        rel_c = "0"
        flags2: list[str] = []
        if "level_rel_last" in spec:
            rel = spec["level_rel_last"]
            if type(rel) is not int or not -12 <= rel <= 12:
                raise SystemExit(f"{where}: level_rel_last must be an integer from -12 to 12, got {rel!r}")
            if kind != "EFFECT_FILTER_KIND_MONSTER":
                raise SystemExit(f"{where}: level_rel_last needs card_kind MONSTER")
            rel_c = str(rel)
            flags2.append("EFFECT_FILTER2_LEVEL_REL_LAST")
        sub_c = "0"
        if "deck_level_rel" in spec:
            sub = spec["deck_level_rel"]
            if not isinstance(sub, dict) or "level_rel_last" not in sub:
                raise SystemExit(f"{where}: deck_level_rel must be a filter object with level_rel_last")
            if "deck_level_rel" in sub:
                raise SystemExit(f"{where}: deck_level_rel cannot nest")
            sub_c = str(self.index_for(sub, card_id))
            flags2.append("EFFECT_FILTER2_DECK_LEVEL_REL")
        # PG39 extra_level_rel (Metamorphosis): a tribute candidate whose Level L has an active Extra Deck card matching the
        # sub-filter with its Level at L + its level_rel_last (the candidate is LAST CARD for that match). Like deck_level_rel.
        if "extra_level_rel" in spec:
            if "deck_level_rel" in spec:
                raise SystemExit(f"{where}: extra_level_rel and deck_level_rel cannot be used together")
            sub = spec["extra_level_rel"]
            if not isinstance(sub, dict) or "level_rel_last" not in sub:
                raise SystemExit(f"{where}: extra_level_rel must be a filter object with level_rel_last")
            if "deck_level_rel" in sub or "extra_level_rel" in sub:
                raise SystemExit(f"{where}: extra_level_rel cannot nest")
            sub_c = str(self.index_for(sub, card_id))
            flags2.append("EFFECT_FILTER2_EXTRA_LEVEL_REL")
        # PG26 owned_by_self (Monster Recovery's "owned by you"): a candidate the controller owns (EffectSkeleton_ZoneOwnedBySelf).
        if "owned_by_self" in spec:
            if spec["owned_by_self"] is not True:
                raise SystemExit(f"{where}: owned_by_self must be true, got {spec['owned_by_self']!r}")
            flags2.append("EFFECT_FILTER2_OWNED_BY_SELF")
        # PG29 spell_kind "FIELD" (An Owl of Luck): a Field Spell (card_kind SPELL), FieldBarrier_IsFieldSpellCard at run time.
        if "spell_kind" in spec:
            if spec["spell_kind"] != "FIELD":
                raise SystemExit(f"{where}: spell_kind must be FIELD, got {spec['spell_kind']!r}")
            if spec.get("card_kind") != "SPELL":
                raise SystemExit(f"{where}: spell_kind needs card_kind SPELL")
            flags2.append("EFFECT_FILTER2_FIELD_SPELL")
        # PG37 atk_le_last (Armed Dragon LV5): a monster whose base ATK is at or below LAST CARD's base ATK (SK_DESTROY only).
        if "atk_le_last" in spec:
            if spec["atk_le_last"] is not True:
                raise SystemExit(f"{where}: atk_le_last must be true, got {spec['atk_le_last']!r}")
            if spec.get("card_kind") != "MONSTER":
                raise SystemExit(f"{where}: atk_le_last needs card_kind MONSTER")
            flags2.append("EFFECT_FILTER2_ATK_LE_LAST")
        # PG44 level_lt_last (Pandemonium's search): a monster whose base Level is below LAST CARD's (the sent Archfiend).
        if "level_lt_last" in spec:
            if spec["level_lt_last"] is not True:
                raise SystemExit(f"{where}: level_lt_last must be true, got {spec['level_lt_last']!r}")
            if kind != "EFFECT_FILTER_KIND_MONSTER":
                raise SystemExit(f"{where}: level_lt_last needs card_kind MONSTER")
            if "level_rel_last" in spec:
                raise SystemExit(f"{where}: level_lt_last and level_rel_last cannot be used together")
            flags2.append("EFFECT_FILTER2_LEVEL_LT_LAST")
        # B1 atk_final_max (0 only): a field monster whose current (final) ATK is zero (Reptilianne Viper, Reptilianne Hydra). The
        # zone is read at match time (EffectFilter_MatchCard), so it needs a field zone; the value is the zero, not a range.
        if "atk_final_max" in spec:
            if type(spec["atk_final_max"]) is not int or spec["atk_final_max"] != 0:
                raise SystemExit(f"{where}: atk_final_max must be 0 (a final ATK of zero), got {spec['atk_final_max']!r}")
            if spec.get("card_kind") != "MONSTER":
                raise SystemExit(f"{where}: atk_final_max needs card_kind MONSTER")
            flags2.append("EFFECT_FILTER2_FINAL_ATK_ZERO")
        # INF3 tuner (Viper's Rebirth "non-Tuner"): true = a Tuner, false = a non-Tuner monster (the card data Tuner flag).
        if "tuner" in spec:
            if spec["tuner"] is not True and spec["tuner"] is not False:
                raise SystemExit(f"{where}: tuner must be true or false, got {spec['tuner']!r}")
            if spec.get("card_kind") != "MONSTER":
                raise SystemExit(f"{where}: tuner needs card_kind MONSTER")
            flags2.append("EFFECT_FILTER2_TUNER" if spec["tuner"] else "EFFECT_FILTER2_NON_TUNER")
        # INF17 atk_lt_source (Elemental HERO Thunder Giant): a monster whose printed ATK is below the source card's final ATK
        # (SK_DESTROY only, see _inf17_filter_context). The source is the card whose effect runs (run->source).
        if "atk_lt_source" in spec:
            if spec["atk_lt_source"] is not True:
                raise SystemExit(f"{where}: atk_lt_source must be true, got {spec['atk_lt_source']!r}")
            if spec.get("card_kind") != "MONSTER":
                raise SystemExit(f"{where}: atk_lt_source needs card_kind MONSTER")
            flags2.append("EFFECT_FILTER2_ATK_LT_SOURCE")
        # DT8a battled_this_turn (Turbo Booster): a monster whose cell has the BATTLED mark (gEffectCellGbMarks, set when it battles
        # and cleared at the turn start). Battles are between the two sides, so on the opponent's monsters it means "battled one of
        # yours this turn". A zone is needed: a hand, Deck or Graveyard candidate never has the mark (EffectCellGb_Battled reads FALSE).
        if "battled_this_turn" in spec:
            if spec["battled_this_turn"] is not True:
                raise SystemExit(f"{where}: battled_this_turn must be true, got {spec['battled_this_turn']!r}")
            if spec.get("card_kind") != "MONSTER":
                raise SystemExit(f"{where}: battled_this_turn needs card_kind MONSTER")
            flags2.append("EFFECT_FILTER2_BATTLED_THIS_TURN")
        f2_c = " | ".join(flags2) if flags2 else "0"
        flag_c = " | ".join(flags) if flags else "0"

        # Max fields print as the sentinel spelling (0xFF / 0xFFFF) when unbounded, so that
        # an explicit "no bound" dedups to the empty filter at index 0.
        lmin = str(_int_in(spec.get("level_min", 0), 0, 255, "level_min", where))
        lmax = _max_c(_int_in(spec.get("level_max", 255), 0, 255, "level_max", where), 255, "0xFF")
        amin = str(_int_in(spec.get("atk_min", 0), 0, 65535, "atk_min", where))
        amax = _max_c(_int_in(spec.get("atk_max", 65535), 0, 65535, "atk_max", where), 65535, "0xFFFF")
        dmin = str(_int_in(spec.get("def_min", 0), 0, 65535, "def_min", where))
        dmax = _max_c(_int_in(spec.get("def_max", 65535), 0, 65535, "def_max", where), 65535, "0xFFFF")

        cid_c = "CARD_NONE"
        if "card_id" in spec:
            name = spec["card_id"]
            if name not in self.card_ids:
                raise SystemExit(f"{where}: unknown card_id {name!r}")
            cid_c = name

        name_c = "NULL"
        if "name_contains" in spec:
            name_c = _c_string(spec["name_contains"], where)

        set_c = "0"
        present = [k for k in ID_SET_KEYS if k in spec]
        if len(present) > 1:
            raise SystemExit(f"{where}: one id-set key per filter, got {present}")
        if present:
            set_c = str(self.id_set_for(present[0], spec[present[0]], where))
            flags.append("EFFECT_FILTER_HAS_ID_SET")
            flag_c = " | ".join(flags)

        key = (kind, flag_c, type_c, attr_c, color_c, lmin, lmax, amin, amax, dmin, dmax, cid_c, mask_c,
               set_c, name_c, f2_c, rel_c, sub_c)
        if key in self.keys:
            return self.keys.index(key)
        self.keys.append(key)
        index = len(self.keys) - 1
        if name_c != "NULL":
            self.names[index] = name_c
        return index

    def id_set_for(self, key: str, value, where: str) -> int:
        """The 1-based index of the id set that key/value compiles to, deduplicated by content."""
        ids, label = _id_set_ids(key, value, where, self.card_ids)
        for index, (have, _) in enumerate(self.id_sets, 1):
            if have == ids:
                return index
        if len(self.id_sets) >= 255:
            raise SystemExit(f"{where}: more than 255 id sets; EffectFilter.idSet is a u8")
        self.id_sets.append((ids, label))
        ID_SET_LOG.append((label, [self.card_ids[c] for c in ids], [_card_data()[c]["name"] for c in ids]))
        return len(self.id_sets)

    def render_id_sets(self) -> list[str]:
        """One const u16 array of card ids per set (sorted), and sEffectIdSets: {pointer, count} by index (0 = none).
        APPEND_RODATA like the other generated tables: a plain .rodata const is discarded at link time."""
        lines: list[str] = []
        for index, (ids, label) in enumerate(self.id_sets, 1):
            lines.append(f"/* id set {index}: {label}, {len(ids)} cards */")
            lines.append(f"static const u16 sEffectIdSet{index}[{len(ids)}] APPEND_RODATA = {{")
            for start in range(0, len(ids), 8):
                lines.append("  " + ", ".join(ids[start:start + 8]) + ",")
            lines.append("};")
        lines.append(f"static const struct EffectIdSet sEffectIdSets[{len(self.id_sets) + 1}] APPEND_RODATA = {{")
        lines.append("  { NULL, 0 }, /* 0: none */")
        for index, (ids, _) in enumerate(self.id_sets, 1):
            lines.append(f"  {{ sEffectIdSet{index}, {len(ids)} }}, /* {index} */")
        lines.append("};")
        lines.append("")
        return lines

    def render(self) -> list[str]:
        lines: list[str] = self.render_id_sets()
        lines.append(f"static const u64 sEffectStepRuleMasks[{len(self.step_masks)}] "
                     "__attribute__((section(\".text\"))) = {")
        for index, mask in enumerate(self.step_masks):
            lines.append(f"  {mask}, /* {index} */")
        lines.append("};")
        lines.append("")
        for index in sorted(self.names):
            # .text like every other table: ldscript.ld discards .rodata, so a name in .rodata
            # leaves sEffectFilters pointing at a discarded section (link error).
            lines.append(f"static const char sEffectFilterName{index}[] "
                         f"__attribute__((section(\".text\"))) = {self.names[index]};")
        if self.names:
            lines.append("")
        lines.append(
            f"static const struct EffectFilter sEffectFilters[{len(self.keys)}] "
            "__attribute__((section(\".text\"))) = {"
        )
        rows = list(self.keys)
        for index, key in enumerate(rows):
            # The 15 base fields, then the PG25 trailing fields when the row uses one (flags2, levelRel, subFilter).
            fields = list(key[:15])
            if fields[14] != "NULL":
                fields[14] = f"sEffectFilterName{index}"
            if tuple(key[15:]) != FILTER_TRAILING_EMPTY:
                fields += list(key[15:])
            lines.append("  { " + ", ".join(fields) + f" }}, /* {index} */")
        lines.append("};")
        lines.append("")
        return lines


def _legacy_step_args(step: dict) -> tuple[str, str, str, str]:
    a0 = step.get("a0", 0)
    a1 = step.get("a1", 0)
    a2 = step.get("a2", 0)
    s0 = step.get("s0", 0)
    a0_s = str(a0) if not isinstance(a0, bool) else bool_c(a0)
    a1_s = str(a1) if not isinstance(a1, bool) else bool_c(a1)
    a2_s = bool_c(a2) if isinstance(a2, bool) else str(a2)
    return a0_s, a1_s, a2_s, str(s0)


PICKER_VALUES = ("SELF", "OPP")
PICKER_OPS = frozenset({"SK_DISCARD", "SK_RETURN_TO_DECK"})


def _picker_a1(step: dict, a1: str, op: str, where: str) -> str:
    """Check the "picker" key (PG8). It goes with "pick": true on who OPP only; the encoding (EFFECT_STEP_PICKER_OPP) is set in
    the pick branch of _skeleton_args. Returns a1 unchanged."""
    if op not in PICKER_OPS:
        raise SystemExit(f"{where}: picker is only for SK_DISCARD and SK_RETURN_TO_DECK")
    if step["picker"] not in PICKER_VALUES:
        raise SystemExit(f"{where}: picker must be SELF or OPP, got {step['picker']!r}")
    if step.get("pick") is not True:
        raise SystemExit(f"{where}: picker needs pick true")
    if step.get("who") != "OPP":
        raise SystemExit(f"{where}: picker is only for who OPP (the controller's own hand is picked with no picker)")
    return a1


def _discard_ai_a1(step: dict, a1: str, where: str) -> str:
    """INF14 (Destiny Draw, Destiny HERO - Dunker): "ai": "FIRST_COLUMN" on a picked SELF discard of one card. The AI's automatic
    choice is the first matching hand card by column (the legacy AI), not the highest-ATK monster (EFFECT_DISCARD_AI_FIRST_COLUMN)."""
    if step["ai"] != "FIRST_COLUMN":
        raise SystemExit(f"{where}: ai must be \"FIRST_COLUMN\", got {step['ai']!r}")
    if step.get("pick") is not True or step.get("who") != "SELF" or step.get("count") != 1:
        raise SystemExit(f"{where}: ai needs pick true, who SELF and count 1 (a picked SELF discard)")
    if "all" in step or "event_card" in step or "picker" in step:
        raise SystemExit(f"{where}: ai cannot be used with all, event_card or picker")
    return f"({a1} | EFFECT_DISCARD_AI_FIRST_COLUMN)"


def _add_from_gy_flags(step: dict, a1: str, where: str) -> str:
    """INF14: a1 bits of SK_ADD_FROM_GY. ignore_necrovalley (true) skips the Necrovalley refusal (Gravekeeper's Stele).
    distinct_names (true, needs pick) makes a later pick skip the cards that share a name with a picked card (Oil)."""
    if "ignore_necrovalley" in step:
        if step["ignore_necrovalley"] is not True:
            raise SystemExit(f"{where}: ignore_necrovalley must be true, got {step['ignore_necrovalley']!r}")
        a1 = f"({a1} | EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY)"
    if "distinct_names" in step:
        if step["distinct_names"] is not True:
            raise SystemExit(f"{where}: distinct_names must be true, got {step['distinct_names']!r}")
        if step.get("pick") is not True:
            raise SystemExit(f"{where}: distinct_names needs pick true (the later picks are the ones it changes)")
        a1 = f"({a1} | EFFECT_ADD_FROM_GY_DISTINCT_NAMES)"
    return a1


def _pick_a1(op: str, step: dict, a1: str, where: str) -> str:
    """a1 for a "pick": true step: the zone / mode with EFFECT_STEP_PICK OR-ed in.

    Picks take exactly one target, so count must be 1; the zone must be a field zone (no
    GRAVEYARD); SK_STAGE takes the monster modes only (PERM, TEMP, TURN; self modes target the owning card).
    """
    # INF17 (Ace of Sword): SK_SELECT is one monster pick (the zone is always the monsters; no count). DT4: a zone FIELD pick (Blowback
    # Dragon) takes the zone in a1 (the monsters are the default), with the pick bit.
    if op == "SK_SELECT":
        return f"({a1} | EFFECT_STEP_PICK)"
    # DT4 (R - Righteous Justice): SK_DESTROY count FILTER_COUNT is one pick per counted card (_filter_count_check).
    if op == "SK_DESTROY" and step.get("count") == FILTER_COUNT:
        return f"({a1} | EFFECT_STEP_PICK)"
    # INF17 (Illusion Magic): SK_SEARCH "from" DECK and GRAVEYARD is a pick over both zones (count 1 or 2, _search_from_gy_args).
    if op == "SK_SEARCH" and "from" in step:
        return f"({a1} | EFFECT_STEP_PICK)"
    # INF5 (Pot of Avarice, Rinyan): a Graveyard return pick is count matches, one after another (_return_graveyard_check).
    if op == "SK_RETURN_TO_DECK" and step.get("zone") == "GRAVEYARD":
        _return_graveyard_check(step, f"scripts SK_RETURN_TO_DECK")
        return f"({a1} | EFFECT_STEP_PICK)"
    # PG42 (Forced Requisition): count EVENT is a pick of the event's count (one pick after another), checked by _discard_event_check.
    if op == "SK_DISCARD" and step.get("count") == DISCARD_EVENT_COUNT:
        return f"({a1} | EFFECT_STEP_PICK)"
    # PG42 (Guardian Eatos): a Graveyard pick takes up to count matches (1..ADD_FROM_GY_PICK_MAX), one after another; a cancel ends it.
    if op == "SK_BANISH" and step.get("zone") == "GRAVEYARD":
        count = step.get("count")
        if type(count) is not int or not 1 <= count <= ADD_FROM_GY_PICK_MAX:
            raise SystemExit(f"{where}: a Graveyard pick needs count 1..{ADD_FROM_GY_PICK_MAX} (the cards chosen)")
        if step.get("who") not in ("SELF", "OPP"):
            raise SystemExit(f"{where}: a Graveyard pick needs who SELF or OPP")
        return f"({a1} | EFFECT_STEP_PICK)"
    if op == "SK_STAGE" and step["mode"] in SELF_STAGE_MODES:
        raise SystemExit(f"{where}: pick is not allowed for mode {step['mode']}")
    if op == "SK_TRIBUTE":
        # Each tribute is picked one at a time, so count (1..TRIBUTE_COUNT_MAX) is allowed with pick.
        return f"({a1} | EFFECT_STEP_PICK)"
    if op == "SK_ADD_FROM_GY":
        # PG18 (Salvage): each Graveyard card is picked one at a time; count 1..ADD_FROM_GY_PICK_MAX (the C choice array).
        count = step.get("count")
        if type(count) is not int or not 1 <= count <= ADD_FROM_GY_PICK_MAX:
            raise SystemExit(f"{where}: pick needs count 1..{ADD_FROM_GY_PICK_MAX} (the Graveyard cards chosen)")
        return f"({a1} | EFFECT_STEP_PICK)"
    # INF9 (Moray of Greed): a SELF hand return pick takes an exact count of matching hand cards (1..RETURN_HAND_PICK_MAX), one
    # after another, all chosen before anything moves (ReturnHandToDeckPickSelf).
    if op == "SK_RETURN_TO_DECK" and step.get("who") == "SELF" and step.get("zone", "HAND") == "HAND":
        count = step.get("count")
        if step.get("exact") is not True or type(count) is not int or not 1 <= count <= RETURN_HAND_PICK_MAX:
            raise SystemExit(f"{where}: a SELF hand pick needs exact true and count 1..{RETURN_HAND_PICK_MAX}")
        return f"({a1} | EFFECT_STEP_PICK)"
    count = step.get("count")
    if type(count) is not int or count != 1:
        raise SystemExit(f"{where}: pick needs count 1")
    if op == "SK_BANISH" and step["zone"] == "HAND":
        raise SystemExit(f"{where}: pick is not allowed for zone {step['zone']}")
    if op == "SK_RETURN_TO_HAND" and "zone" not in step:
        a1 = ZONE_ENUM["MONSTERS"]
    if op == "SK_RETURN_TO_DECK":
        # PG26: the zone is a1 (HAND by default, MONSTERS for Monster Recovery); a pick keeps it.
        a1 = ZONE_ENUM.get(step.get("zone", "HAND"), ZONE_ENUM["HAND"])
    return f"({a1} | EFFECT_STEP_PICK)"


def _battled_row_bits(s: dict, trigger: Optional[str]) -> int:
    """summonMode bits of an ON_BATTLED row: one per BATTLED_KEY_BITS key the entry sets (true; checked by the caller)."""
    return sum(bit for key, bit in BATTLED_KEY_BITS.items() if s.get(key) is True) if trigger == "ON_BATTLED" else 0


def _bind_rules_s0(step: dict, card_id: str, filters: FilterTable, where: str) -> str:
    """The RULE mask index (s0) of an SK_BIND step's "rules" key (checked against BIND_RULE_NAMES)."""
    rules = step["rules"]
    if not isinstance(rules, list) or not rules:
        raise SystemExit(f"{where}: rules must be a non-empty list of {list(BIND_RULE_NAMES)}")
    for name in rules:
        if name not in BIND_RULE_NAMES:
            raise SystemExit(f"{where}: bind rule {name!r} is not wired to bindings; "
                             f"use one of {list(BIND_RULE_NAMES)}")
    if len(set(rules)) != len(rules):
        raise SystemExit(f"{where}: rules has a repeat")
    return str(filters.step_mask_index("(" + " | ".join(RULE_ENUM[n] for n in BIND_RULE_NAMES if n in rules) + ")"))


# SK_BIND "until": "OPP_NEXT_2_TURNS" with "target": "EVENT" (PG23, Harpie Lady #3, ON_BATTLED only): the event card (the other
# monster) cannot have the rules for its controller's next two turns. The lock is a monster lock (EffectBind_RecordMonsterLock),
# so the step has no who, pick, filter or destroy key. a2 = EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS.
BIND_EVENT_UNTIL = "OPP_NEXT_2_TURNS"


def _bind_event_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_BIND"
    if step["target"] != EVENT_TARGET:
        raise SystemExit(f"{where}: target {step['target']!r} is not {EVENT_TARGET}")
    if trigger != "ON_BATTLED":
        raise SystemExit(f"{where}: target {EVENT_TARGET} needs trigger ON_BATTLED, got {trigger!r}")
    unknown = set(step) - {"op", "target", "rules", "until"}
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (with target {EVENT_TARGET} only rules and until)")
    if step.get("until") != BIND_EVENT_UNTIL:
        raise SystemExit(f"{where}: with target {EVENT_TARGET} until must be {BIND_EVENT_UNTIL}, got {step.get('until')!r}")
    s0 = _bind_rules_s0(step, card_id, filters, where)
    return "EFFECT_STEP_EVENT", "0", "EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS", s0, "0"


# "this_card": true (the owning monster acts on itself, a0 = EFFECT_STEP_THIS_CARD; effect_skeleton_ops.c ThisCardStep). Each op
# has one trigger: SK_BANISH (PG23, D.D. Warrior) ON_BATTLED; SK_DESTROY (PG24, Berserk Gorilla) PERMANENT; SK_RETURN_TO_HAND
# (PG24, Yata-Garasu) ON_END_PHASE; SK_CHANGE_POSITION (PG24, Stealth Bird) IGNITION, with a position in a1.
# B3 (Flare / Air Neos): SK_RETURN_TO_EXTRA_DECK "this_card" (the owning monster goes to its owner's Extra Deck), ON_END_PHASE.
THIS_CARD_OPS = {"SK_BANISH": "ON_BATTLED", "SK_DESTROY": "PERMANENT", "SK_RETURN_TO_HAND": "ON_END_PHASE",
                 "SK_CHANGE_POSITION": "IGNITION", "SK_RETURN_TO_EXTRA_DECK": "ON_END_PHASE"}


def _this_card_banish_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_BANISH / SK_DESTROY / SK_RETURN_TO_HAND / SK_CHANGE_POSITION "this_card": true: the owning monster acts on itself.
    a0 = EFFECT_STEP_THIS_CARD (no who, no filter); a1 = the position (SK_CHANGE_POSITION) or 0; a2 = 1."""
    op = step["op"]
    where = f"scripts ({card_id}) {op}"
    if step["this_card"] is not True:
        raise SystemExit(f"{where}: this_card must be true, got {step['this_card']!r}")
    if trigger != THIS_CARD_OPS[op] and not (op == "SK_RETURN_TO_HAND" and trigger == "IGNITION"):
        raise SystemExit(f"{where}: this_card needs trigger {THIS_CARD_OPS[op]}, got {trigger!r}")
    allowed = {"op", "this_card"} | ({"position"} if op == "SK_CHANGE_POSITION" else set())
    unknown = set(step) - allowed
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (with this_card only the op and this_card are allowed"
                         f"{', and position' if op == 'SK_CHANGE_POSITION' else ''})")
    a1 = "0"
    if op == "SK_CHANGE_POSITION":
        if step.get("position") not in POSITION_ENUM or step["position"] == "TOGGLE":
            raise SystemExit(f"{where}: this_card needs position ATTACK, DEFENSE, FACE_DOWN_DEFENSE, FACE_UP_ATTACK or "
                             f"FACE_UP_DEFENSE, got {step.get('position')!r}")
        a1 = POSITION_ENUM[step["position"]]
    return "EFFECT_STEP_THIS_CARD", a1, "1", "0", "0"


# PG25 (Tribute Doll): SK_BIND "target": "LAST_CARD" binds the monster the run's Special Summon put out (EffectLastCard.zone). Its
# only keys are the rules and until END_OF_TURN; the entry must summon first (checked with the entry's steps).
LAST_CARD_TARGET = "LAST_CARD"


def _bind_last_card_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """binder true (the default): a backrow binder (a continuous Spell, or a Spell that resolves) binds the monster until the End of
    the turn. binder false (INF20, Instant Fusion): no binder card; a monster lock until the turn boundary (EFFECT_BIND_NO_BINDER)."""
    where = f"scripts ({card_id}) SK_BIND"
    unknown = set(step) - {"op", "target", "rules", "until", "binder"}
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (with target {LAST_CARD_TARGET} only rules, until and binder)")
    if step.get("until") != "END_OF_TURN":
        raise SystemExit(f"{where}: with target {LAST_CARD_TARGET} until must be END_OF_TURN, got {step.get('until')!r}")
    binder = step.get("binder", True)
    if not isinstance(binder, bool):
        raise SystemExit(f"{where}: binder must be true or false")
    s0 = _bind_rules_s0(step, card_id, filters, where)
    if not binder:
        return "EFFECT_WHO_SELF", "0", "EFFECT_BIND_LAST_CARD | EFFECT_BIND_UNTIL_END_OF_TURN | EFFECT_BIND_NO_BINDER", s0, "0"
    return "EFFECT_WHO_SELF", "0", "EFFECT_BIND_LAST_CARD | EFFECT_BIND_UNTIL_END_OF_TURN", s0, "0"


# B1 SK_BIND "target": "PICKED": the monster the run's earlier SK_STAT_DELTA pick chose (run->picked). Its keys are the rules and until.
# "until": END_OF_TURN binds it to the Spell (a Spell binder that resolves; Forbidden Lance's immunity). "until": TARGET_LEAVES makes a
# monster lock with no binder (the rules last while the target stays in its cell; Reptilianne Medusa's position lock, an IGNITION row).
PICKED_TARGET = "PICKED"
PICKED_UNTIL = {"END_OF_TURN": "EFFECT_BIND_UNTIL_END_OF_TURN", "TARGET_LEAVES": "EFFECT_BIND_UNTIL_TARGET_LEAVES"}


def _bind_picked_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_BIND"
    unknown = set(step) - {"op", "target", "rules", "until"}
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (with target {PICKED_TARGET} only rules and until)")
    if step.get("until") not in PICKED_UNTIL:
        raise SystemExit(f"{where}: with target {PICKED_TARGET} until must be one of {sorted(PICKED_UNTIL)}, got {step.get('until')!r}")
    s0 = _bind_rules_s0(step, card_id, filters, where)
    return "EFFECT_WHO_SELF", "0", "EFFECT_BIND_PICKED | " + PICKED_UNTIL[step["until"]], s0, "0"


def _bind_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str] = None) -> tuple[str, str, str, str, str]:
    """SK_BIND: a0 = who, a1 = EFFECT_STEP_PICK or 0, a2 = EFFECT_BIND_DESTROY_SELF or 0, s0 = rule mask. With target EVENT
    (ON_BATTLED): see _bind_event_args."""
    where = f"scripts ({card_id}) SK_BIND"
    if "target" in step and step["target"] == LAST_CARD_TARGET:
        return _bind_last_card_args(step, card_id, filters)
    if "target" in step and step["target"] == PICKED_TARGET:
        return _bind_picked_args(step, card_id, filters)
    if "target" in step:
        return _bind_event_args(step, card_id, filters, trigger)
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_BIND"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = SKELETON_SPECS["SK_BIND"]["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    a0 = _enum_value(WHO_ENUM, step["who"], "who", where)

    pick = step.get("pick", False)
    if not isinstance(pick, bool):
        raise SystemExit(f"{where}: pick must be true or false")
    a1 = "EFFECT_STEP_PICK" if pick else "0"

    destroy = step.get("destroy_self_when_target_leaves", False)
    if not isinstance(destroy, bool):
        raise SystemExit(f"{where}: destroy_self_when_target_leaves must be true or false")
    until = step.get("until")
    if until is not None and until != "END_OF_TURN":
        raise SystemExit(f"{where}: until must be END_OF_TURN, got {until!r}")
    a2_parts = (["EFFECT_BIND_DESTROY_SELF"] if destroy else []) + (
        ["EFFECT_BIND_UNTIL_END_OF_TURN"] if until == "END_OF_TURN" else [])
    a2 = " | ".join(a2_parts) if a2_parts else "0"

    rules = step["rules"]
    if not isinstance(rules, list) or not rules:
        raise SystemExit(f"{where}: rules must be a non-empty list of {list(BIND_RULE_NAMES)}")
    for name in rules:
        if name not in BIND_RULE_NAMES:
            raise SystemExit(f"{where}: bind rule {name!r} is not wired to bindings; "
                             f"use one of {list(BIND_RULE_NAMES)}")
    if len(set(rules)) != len(rules):
        raise SystemExit(f"{where}: rules has a repeat")
    s0 = str(filters.step_mask_index("(" + " | ".join(RULE_ENUM[n] for n in BIND_RULE_NAMES if n in rules) + ")"))

    filter_index = "0"
    if "filter" in step:
        filter_index = str(filters.index_for(step["filter"], card_id))
    return a0, a1, a2, s0, filter_index


# SK_STAGE "amount": "PER_PRIOR_COUNT" stages once per card the run's latest card-acting step moved (EffectPriorCount in
# effect_skeleton.h). It is the sentinel 0 in s0, and never the first step of an entry.
PRIOR_COUNT_AMOUNT = "PER_PRIOR_COUNT"
PRIOR_COUNT_C = "EFFECT_STAGE_PRIOR_COUNT"


def _stage_amount_s0(step: dict, where: str) -> str:
    """s0 of SK_STAGE from "amount": a non-zero integer, or PER_PRIOR_COUNT (the sentinel)."""
    amount = step["amount"]
    if amount == PRIOR_COUNT_AMOUNT:
        return PRIOR_COUNT_C
    if amount == 0:
        raise SystemExit(f"{where}: amount must be non-zero")
    return str(_int_in(amount, -32768, 32767, "amount", where))


def _attacker_args(step: dict, card_id: str) -> tuple[str, str, str, str, str]:
    """"target": "ATTACKER" step (TRAP_ON_ATTACK entries only). a0 = EFFECT_STEP_ATTACKER (the zone is the
    attacker, not a who); SK_STAGE: a1 = 0 perm / 1 temp, s0 = amount. The others need no more args."""
    op = step["op"]
    where = f"scripts ({card_id}) {op}"
    if op not in ATTACKER_OPS:
        raise SystemExit(f"{where}: target is not used by this op; use it on {sorted(ATTACKER_OPS)}")
    if step["target"] != ATTACKER_TARGET:
        raise SystemExit(f"{where}: target {step['target']!r} is not one of ['{ATTACKER_TARGET}']")
    unknown = set(step) - {"op", "target"} - ATTACKER_OPS[op]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (with target {ATTACKER_TARGET} only "
                         f"{sorted(ATTACKER_OPS[op])} are allowed)")
    missing = ATTACKER_OPS[op] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")

    a1 = "0"
    s0 = "0"
    if op == "SK_STAGE":
        mode = step["mode"]
        if mode not in MONSTER_STAGE_MODES:
            raise SystemExit(f"{where}: with target {ATTACKER_TARGET} mode must be PERM, TEMP or TURN")
        a1 = str(STAGE_MODE[mode])
        s0 = _stage_amount_s0(step, where)
    if op == "SK_ATK_SCALE":
        if step["factor"] == ATK_ADD_DEF_FACTOR:
            raise SystemExit(f"{where}: factor {ATK_ADD_DEF_FACTOR} is not used with target {ATTACKER_TARGET}")
        a1 = _atk_factor(step, where)
    return "EFFECT_STEP_ATTACKER", a1, "1", s0, "0"


def _atk_factor(step: dict, where: str) -> str:
    """a1 of SK_ATK_SCALE: the factor (DOUBLE, HALF, or ZERO on the ATTACKER form)."""
    if step.get("factor") not in ATK_FACTOR_ENUM:
        raise SystemExit(f"{where}: factor {step.get('factor')!r} is not one of {sorted(ATK_FACTOR_ENUM)}")
    return ATK_FACTOR_ENUM[step["factor"]]


def _event_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """"target": "EVENT" step (ON_OPP_SUMMON entries only): the monster the event names. a0 = EFFECT_STEP_EVENT (the zone
    is the event's monster, not a who); SK_STAGE: a1 = 0 perm / 1 temp, s0 = amount. A filter is matched against it."""
    op = step["op"]
    where = f"scripts ({card_id}) {op}"
    if op not in EVENT_OPS:
        raise SystemExit(f"{where}: target is not used by this op; use it on {sorted(EVENT_OPS)}")
    unknown = set(step) - {"op", "target"} - EVENT_OPS[op]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (with target {EVENT_TARGET} only "
                         f"{sorted(EVENT_OPS[op])} are allowed)")
    missing = ({"mode", "amount"} & EVENT_OPS[op]) - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")

    a1 = "0"
    s0 = "0"
    if op == "SK_STAGE":
        mode = step["mode"]
        if mode not in MONSTER_STAGE_MODES:
            raise SystemExit(f"{where}: with target {EVENT_TARGET} mode must be PERM, TEMP or TURN")
        a1 = str(STAGE_MODE[mode])
        s0 = _stage_amount_s0(step, where)
    filter_index = "0"
    if "filter" in step:
        filter_index = str(filters.index_for(step["filter"], card_id))
    return "EFFECT_STEP_EVENT", a1, "1", s0, filter_index


def _target_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """A step with "target": ATTACKER (_attacker_args) or EVENT (_event_args). Any other target is refused."""
    target = step["target"]
    if target == ATTACKER_TARGET:
        return _attacker_args(step, card_id)
    if target == EVENT_TARGET:
        return _event_args(step, card_id, filters)
    raise SystemExit(f"scripts ({card_id}) {step['op']}: target {target!r} is not one of "
                     f"['{ATTACKER_TARGET}', '{EVENT_TARGET}']")


def _who_value(who, op: str, trigger: Optional[str], where: str) -> str:
    """a0 for a who key. EVENT_CONTROLLER is SK_CHANGE_LP in a trigger whose event names the activating duelist;
    EVENT_OWNER is SK_CHANGE_LP in a trigger whose event names the card's owner (ON_SENT_TO_GY)."""
    if who == EVENT_WHO:
        if op not in ("SK_CHANGE_LP", "SK_DRAW") or trigger not in EVENT_CONTROLLER_TRIGGERS:
            raise SystemExit(f"{where}: who {EVENT_WHO} is only for SK_CHANGE_LP or SK_DRAW in an ON_ANY_SPELL, "
                             f"TRAP_ON_ANY_SPELL, ON_ANY_EQUIP or ON_ANY_EQUIP_LEAVE entry")
        return EVENT_WHO_ENUM
    if who == EVENT_OWNER_WHO:
        if op != "SK_CHANGE_LP" or trigger not in EVENT_OWNER_TRIGGERS:
            raise SystemExit(f"{where}: who {EVENT_OWNER_WHO} is only for SK_CHANGE_LP in a TRAP_ON_CARD_SENT_TO_GY "
                             f"entry")
        return EVENT_OWNER_ENUM
    if who == MARKED_CONTROLLER_WHO:
        # PG32 (Mask of Dispel): the controller of the Spell the Mask marked, on the Mask's own Standby only.
        if op != "SK_CHANGE_LP" or trigger != "ON_STANDBY":
            raise SystemExit(f"{where}: who {MARKED_CONTROLLER_WHO} is only for SK_CHANGE_LP in an ON_STANDBY entry")
        return MARKED_CONTROLLER_ENUM
    if who in TURN_PLAYER_WHO:
        # The row-level check (ON_END_PHASE "turn": "BOTH") is in _expand_trigger_entry, which sees the entry.
        if op not in TURN_PLAYER_OPS or trigger != "ON_END_PHASE":
            raise SystemExit(f"{where}: who {who} is only for SK_CHANGE_LP or SK_TRIBUTE in an ON_END_PHASE entry")
        return TURN_PLAYER_WHO[who]
    return _enum_value(WHO_ENUM, who, "who", where)


def _check_target_for_trigger(step: dict, trigger: Optional[str], where: str) -> None:
    """A step's "target" must be one the trigger supplies: ATTACKER (attack window / direct damage) or EVENT (summon).
    Other values are refused by _target_args."""
    target = step.get("target")
    if target == ATTACKER_TARGET and trigger not in ATTACKER_TRIGGERS:
        raise SystemExit(f"{where}: a step with target ATTACKER is only valid in a TRAP_ON_ATTACK or "
                         f"TRAP_ON_DIRECT_DAMAGE_TAKEN entry")
    if target == EVENT_TARGET and trigger not in EVENT_TRIGGERS:
        raise SystemExit(f"{where}: a step with target EVENT is only valid in an ON_OPP_SUMMON or ON_ATTACK_DECLARED entry "
                         f"(or an ON_BATTLED entry)")


def _require_entries(step: dict, card_id: str, filters: FilterTable,
                     trigger: Optional[str]) -> list[tuple[str, str, str, str]]:
    """SK_REQUIRE: one (a0, a1, s0) per condition key, in REQUIRE_CONDITIONS order. The gate checks every step
    before any step runs, so the keys are AND-ed and their position in the entry does not change the result.
    A step has room for one condition, so each key becomes its own C step. Gate only: no resolve effect."""
    where = f"scripts ({card_id}) SK_REQUIRE"
    if trigger not in REQUIRE_TRIGGERS:
        raise SystemExit(f"{where}: SK_REQUIRE is a gate; it needs trigger ACTIVATE, IGNITION, TRAP_ON_ATTACK, "
                         f"a TRAP_ON_* event or a gated monster trigger {sorted(GATED_TRIGGERS)} "
                         f"(the other triggers never check the gate)")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_REQUIRE"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    conditions = [key for key in REQUIRE_CONDITIONS if key in step]
    if not conditions:
        raise SystemExit(f"{where}: needs at least one condition key {sorted(REQUIRE_CONDITIONS)}")
    if "cost" in step:
        if step["cost"] is not True:
            raise SystemExit(f"{where}: cost must be true (omit the key for a plain gate)")
        if "lp_min" not in conditions:
            raise SystemExit(f"{where}: cost marks the lp_min condition, so it needs lp_min")
    who_keys = [key for key in conditions if key in REQUIRE_WHO_KEYS]
    if who_keys and "who" not in step:
        raise SystemExit(f"{where}: missing keys ['who'] (needed by {who_keys})")
    if "who" in step and not who_keys:
        raise SystemExit(f"{where}: who is not used without one of {sorted(REQUIRE_WHO_KEYS)}")
    # BOTH (either duelist) is a presence test, so it is allowed only for card_on_field alone. A count
    # (hand_min, hand_max, gy_min) needs one duelist, so BOTH is refused there.
    if "who" in step and step["who"] == "BOTH" and conditions not in (["card_on_field"], ["card_on_field_filter"]):
        raise SystemExit(f"{where}: who must be SELF or OPP (BOTH is only allowed with card_on_field or card_on_field_filter "
                         f"alone, not with {conditions}), got 'BOTH'")
    if "who" in step and step["who"] not in ("SELF", "OPP", "BOTH"):
        raise SystemExit(f"{where}: who must be SELF, OPP or BOTH, got {step['who']!r}")

    entries: list[tuple[str, str, str, str]] = []
    for key in conditions:
        req, fixed_who, lo, hi = REQUIRE_CONDITIONS[key]
        who = fixed_who if fixed_who is not None else step["who"]
        if key == "gy_all":
            if not isinstance(step[key], dict) or not step[key]:
                raise SystemExit(f"{where}: gy_all must be a non-empty filter object, got {step[key]!r}")
            if step[key].get("card_kind", "MONSTER") != "MONSTER":
                raise SystemExit(f"{where}: gy_all needs card_kind MONSTER (it checks the monsters of the Graveyard)")
            entries.append((WHO_ENUM[who], req, "0", str(filters.index_for({"card_kind": "MONSTER", **step[key]}, card_id))))
            continue
        if key == "own_monster":
            # PG29: a monster filter (the step's filter index); no who key (always the controller's own monsters).
            if not isinstance(step[key], dict):
                raise SystemExit(f"{where}: own_monster must be a filter object, got {step[key]!r}")
            if step[key].get("card_kind", "MONSTER") != "MONSTER":
                raise SystemExit(f"{where}: own_monster needs card_kind MONSTER")
            entries.append((WHO_ENUM[who], req, "0", str(filters.index_for({"card_kind": "MONSTER", **step[key]}, card_id))))
            continue
        if key == "lp_min" and step.get("cost") is True:
            # PG9: the LP minimum of a Spell's cost; waived with the cost under NO_SPELL_LP_COST (RequireHolds).
            entries.append((WHO_ENUM[who], COST_LP_REQUIRE_C, str(_int_in(step[key], lo, hi, key, where)), "0"))
            continue
        if key == "hand_no_opp_owned":
            if step[key] is not True:
                raise SystemExit(f"{where}: hand_no_opp_owned must be true, got {step[key]!r}")
            entries.append((WHO_ENUM[who], req, "0", "0"))
            continue
        if key in ("no_own_monster", "no_own_faceup_monster", "no_other_own_cards", "normal_summoned_this_turn"):
            if step[key] is not True:
                raise SystemExit(f"{where}: {key} must be true, got {step[key]!r}")
            entries.append((WHO_ENUM[who], req, "0", "0"))
            continue
        if key == "card_on_field_filter":
            # DT5: a filter object (any card kind; the id-set keys pick the cards). The face-up test is the runtime's.
            if not isinstance(step[key], dict) or not step[key]:
                raise SystemExit(f"{where}: card_on_field_filter must be a non-empty filter object, got {step[key]!r}")
            if step[key].get("card_kind", "ANY") not in ("ANY", "MONSTER", "SPELL", "TRAP", "SPELL_OR_TRAP"):
                raise SystemExit(f"{where}: card_on_field_filter has an unknown card_kind")
            # DT7: "except_event_zone" (ON_SENT_TO_GY only): the event's own zone (the card being sent) is not a match (s0 bit).
            s0 = "0"
            if "except_event_zone" in step:
                if step["except_event_zone"] is not True or trigger != "ON_SENT_TO_GY":
                    raise SystemExit(f"{where}: except_event_zone is true on an ON_SENT_TO_GY row only")
                s0 = "EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE"
            entries.append((WHO_ENUM[who], req, s0, str(filters.index_for({"card_kind": "ANY", **step[key]}, card_id))))
            continue
        if key == "card_on_field":
            name = step[key]
            if not isinstance(name, str) or name not in filters.card_ids:
                raise SystemExit(f"{where}: card_on_field {name!r} is not a card id")
            value = str(filters.card_ids[name])
        else:
            value = str(_int_in(step[key], lo, hi, key, where))
        entries.append((WHO_ENUM[who], req, value, "0"))
    return entries


PRIOR_STAT_FROM = "PRIOR"
STAT_DELTA_PRIOR_C = "EFFECT_STAT_DELTA_AMOUNT_PRIOR"
STAT_DELTA_PRIOR_MUL_MAX = 1000


def _prior_stat_amount(amount: dict, where: str) -> str:
    """PG42 (Guardian Eatos): the "amount" object from PRIOR: s0 = mul, times the cards the run's latest card-acting step moved."""
    unknown = set(amount) - {"from", "mul"}
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use ['from', 'mul']")
    if "mul" not in amount:
        raise SystemExit(f"{where}: amount PRIOR needs mul (1..{STAT_DELTA_PRIOR_MUL_MAX})")
    mul = amount["mul"]
    if type(mul) is not int or not 1 <= mul <= STAT_DELTA_PRIOR_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{STAT_DELTA_PRIOR_MUL_MAX}, got {mul!r}")
    return str(mul)


def _send_linked_equip_args(step: dict, card_id: str, trigger: str):
    """PG42 (Guardian Eatos): the IGNITION cost that sends the Equip Spell linked to this monster. No keys, no arguments."""
    where = f"scripts ({card_id}) SK_SEND_LINKED_EQUIP_TO_GY"
    if trigger != "IGNITION":
        raise SystemExit(f"{where}: needs trigger IGNITION (a monster's cost), got {trigger!r}")
    extra = set(step) - {"op"}
    if extra:
        raise SystemExit(f"{where}: unknown keys {sorted(extra)}")
    return ("0", "0", "0", "0", "0")


PAY_OR_DESTROY_MAX = 32767


def _pay_or_destroy_args(step: dict, card_id: str, trigger: Optional[str]):
    """PG43 SK_PAY_OR_DESTROY_SELF (Imperial Order): ON_STANDBY only, who SELF, amount 1..32767 LP. Encoded as
    (a0 = SELF, a1 = 0, a2 = 0, s0 = amount, filter 0). The runtime (effect_skeleton_ops.c, PayOrDestroySelfOp) pays the
    amount when the controller's LP covers it, else destroys the owning card. Not optional: no prompt, no decline."""
    where = f"scripts ({card_id}) SK_PAY_OR_DESTROY_SELF"
    if trigger != "ON_STANDBY":
        raise SystemExit(f"{where}: needs trigger ON_STANDBY, got {trigger!r}")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_PAY_OR_DESTROY_SELF"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = SKELETON_SPECS["SK_PAY_OR_DESTROY_SELF"]["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if step["who"] != "SELF":
        raise SystemExit(f"{where}: who must be SELF (the controller pays, the owning card is destroyed), got {step['who']!r}")
    amount = step["amount"]
    if type(amount) is not int or not 1 <= amount <= PAY_OR_DESTROY_MAX:
        raise SystemExit(f"{where}: amount must be an integer in 1..{PAY_OR_DESTROY_MAX}, got {amount!r}")
    return (WHO_ENUM["SELF"], "0", "0", str(amount), "0")


def _timed_watch_args(step: dict, card_id: str, trigger: str):
    """PG42 (Deck Destruction Virus): SK_TIMED_WATCH (ACTIVATE). who OPP, turns 1..255 (a2), atk_max 1..5000 (s0). Encoded as
    (a0 = who, a1 = 0, a2 = turns, s0 = atk_max, filter 0); effect_timed_watch.c keeps the watch."""
    where = f"scripts ({card_id}) SK_TIMED_WATCH"
    if trigger != "ACTIVATE":
        raise SystemExit(f"{where}: needs trigger ACTIVATE, got {trigger!r}")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_TIMED_WATCH"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = SKELETON_SPECS["SK_TIMED_WATCH"]["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if step["who"] != "OPP":
        raise SystemExit(f"{where}: who must be OPP (the watched duelist), got {step['who']!r}")
    turns = step["turns"]
    if type(turns) is not int or not 1 <= turns <= 255:
        raise SystemExit(f"{where}: turns must be an integer in 1..255, got {turns!r}")
    atk_max = step["atk_max"]
    if type(atk_max) is not int or not 1 <= atk_max <= 5000:
        raise SystemExit(f"{where}: atk_max must be an integer in 1..5000, got {atk_max!r}")
    return (WHO_ENUM["OPP"], "0", str(turns), str(atk_max), "0")


def _hand_count_amount(amount: dict, where: str) -> str:
    """INF13: the "amount" object from HAND_COUNT: s0 = mul, times the cards in the hand of both duelists (read when the step runs)."""
    unknown = set(amount) - {"from", "mul"}
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use ['from', 'mul']")
    if "mul" not in amount:
        raise SystemExit(f"{where}: amount HAND_COUNT needs mul (1..{HAND_COUNT_MUL_MAX})")
    mul = amount["mul"]
    if type(mul) is not int or not 1 <= mul <= HAND_COUNT_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{HAND_COUNT_MUL_MAX}, got {mul!r}")
    return str(mul)


def _die_amount(amount: dict, where: str) -> str:
    """The "amount" object from DIE (PG21): s0 = sign * mul, the die result multiplies it when the step runs."""
    unknown = set(amount) - DIE_AMOUNT_KEYS
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use {sorted(DIE_AMOUNT_KEYS)}")
    if amount.get("from") != DIE_AMOUNT_FROM:
        raise SystemExit(f"{where}: amount from must be {DIE_AMOUNT_FROM}, got {amount.get('from')!r}")
    if "mul" not in amount:
        raise SystemExit(f"{where}: amount DIE needs mul (1..{DIE_MUL_MAX})")
    mul = amount["mul"]
    if type(mul) is not int or not 1 <= mul <= DIE_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{DIE_MUL_MAX}, got {mul!r}")
    sign = amount.get("sign", 1)
    if type(sign) is not int or sign not in (-1, 1):
        raise SystemExit(f"{where}: amount sign must be -1 or 1, got {sign!r}")
    return str(sign * mul)


def _no_arg_op_args(step: dict, card_id: str, op: str) -> tuple[str, str, str, str, str]:
    """A PG21 op with no keys (SK_ROLL_DIE, SK_DICE_DUEL): every field is 0."""
    where = f"scripts ({card_id}) {op}"
    unknown = set(step) - {"op"}
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (the op takes none)")
    return "0", "0", "0", "0", "0"


# PG30: SK_TIMED_GRANT rules (the zone flags a grant may carry until the End Phase) and the entries it may sit in.
TIMED_GRANT_RULE_NAMES = ("CANNOT_BE_DESTROYED_BY_BATTLE",)
TIMED_GRANT_TRIGGERS = frozenset({"ACTIVATE", "IGNITION", HAND_IGNITION_TRIGGER})


def _timed_grant_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_TIMED_GRANT (PG30): a0 = SELF (the controller), s0 = the rule mask (CANNOT_BE_DESTROYED_BY_BATTLE), filter = the monsters
    it reaches, until END_PHASE only. An ACTIVATE, IGNITION or HAND_IGNITION entry (the card's own use)."""
    where = f"scripts ({card_id}) SK_TIMED_GRANT"
    spec = SKELETON_SPECS["SK_TIMED_GRANT"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if trigger not in TIMED_GRANT_TRIGGERS:
        raise SystemExit(f"{where}: SK_TIMED_GRANT is for an ACTIVATE, IGNITION or HAND_IGNITION entry, not {trigger}")
    if step["who"] != "SELF":
        raise SystemExit(f"{where}: who must be SELF, got {step['who']!r}")
    if step["until"] != TIMED_LOCK_UNTIL:
        raise SystemExit(f"{where}: until must be {TIMED_LOCK_UNTIL}, got {step['until']!r}")
    rules = step["rules"]
    if rules != list(TIMED_GRANT_RULE_NAMES):
        raise SystemExit(f"{where}: rules must be {list(TIMED_GRANT_RULE_NAMES)}, got {rules!r}")
    flt = step["filter"]
    if not isinstance(flt, dict) or flt.get("card_kind") != "MONSTER":
        raise SystemExit(f"{where}: filter needs card_kind MONSTER (the monsters you control)")
    s0 = str(filters.step_mask_index("(" + " | ".join(RULE_ENUM[n] for n in rules) + ")"))
    return "EFFECT_WHO_SELF", "0", "0", s0, str(filters.index_for(flt, card_id))


def _timed_lock_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_TIMED_LOCK (PG21): s0 = the rule mask (NO_SPELLS / NO_TRAPS), until END_PHASE only. Needs an ACTIVATE or IGNITION entry."""
    where = f"scripts ({card_id}) SK_TIMED_LOCK"
    spec = SKELETON_SPECS["SK_TIMED_LOCK"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if trigger not in TIMED_LOCK_TRIGGERS:
        raise SystemExit(f"{where}: SK_TIMED_LOCK is only for an ACTIVATE or IGNITION entry, not {trigger}")
    if step["until"] != TIMED_LOCK_UNTIL:
        raise SystemExit(f"{where}: until must be {TIMED_LOCK_UNTIL}, got {step['until']!r}")
    rules = step["rules"]
    if not isinstance(rules, list) or not rules:
        raise SystemExit(f"{where}: rules must be a non-empty list of {list(TIMED_LOCK_RULE_NAMES)}")
    for name in rules:
        if name not in TIMED_LOCK_RULE_NAMES:
            raise SystemExit(f"{where}: rule {name!r} is not a timed lock; use one of {list(TIMED_LOCK_RULE_NAMES)}")
    if len(set(rules)) != len(rules):
        raise SystemExit(f"{where}: rules has a repeat")
    if "who" in step:
        if step["who"] != "SELF":
            raise SystemExit(f"{where}: who must be SELF (the controller's own cards and effects), got {step['who']!r}")
        if rules != list(TIMED_LOCK_SELF_RULE_NAMES):
            raise SystemExit(f"{where}: a who SELF lock takes rules {list(TIMED_LOCK_SELF_RULE_NAMES)} only")
        s0 = str(filters.step_mask_index("(" + " | ".join(TIMED_LOCK_ENUM[n] for n in rules) + ")"))
        return "0", EFFECT_TIMED_LOCK_SELF_C, "0", s0, "0"
    if "NO_ACTIVATIONS" in rules:
        raise SystemExit(f"{where}: NO_ACTIVATIONS is a who SELF lock only (add \"who\": \"SELF\")")
    s0 = str(filters.step_mask_index("(" + " | ".join(TIMED_LOCK_ENUM[n] for n in TIMED_LOCK_RULE_NAMES if n in rules) + ")"))
    return "0", "0", "0", s0, "0"


def _last_card_amount(amount: dict, where: str) -> tuple[str, str]:
    """SK_CHANGE_LP "amount" object (LAST_CARD): (a2, s0) for the step. Validates every key and value."""
    unknown = set(amount) - LP_LAST_CARD_AMOUNT_KEYS
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use {sorted(LP_LAST_CARD_AMOUNT_KEYS)}")
    if amount.get("from") != "LAST_CARD":
        raise SystemExit(f"{where}: amount from must be LAST_CARD, got {amount.get('from')!r}")
    missing = {"stat", "sign"} - set(amount)
    if missing:
        raise SystemExit(f"{where}: amount missing keys {sorted(missing)}")
    stat = amount["stat"]
    if stat not in LAST_CARD_STAT:
        raise SystemExit(f"{where}: amount stat must be one of {sorted(LAST_CARD_STAT)}, got {stat!r}")
    sign = amount["sign"]
    if type(sign) is not int or sign not in (-1, 1):
        raise SystemExit(f"{where}: amount sign must be -1 or 1, got {sign!r}")
    div = amount.get("div", 1)
    if type(div) is not int or div not in (1, 2):
        raise SystemExit(f"{where}: amount div must be 1 or 2, got {div!r}")
    mul = amount.get("mul", 1)
    if type(mul) is not int or not 1 <= mul <= LAST_CARD_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{LAST_CARD_MUL_MAX}, got {mul!r}")
    # PG26 (Mystik Wok): CHOOSE_ATK_DEF is the tributed monster's final ATK or DEF, the player's choice. It takes no sign, div or mul.
    if stat == "CHOOSE_ATK_DEF" and (sign != 1 or "div" in amount or "mul" in amount):
        raise SystemExit(f"{where}: CHOOSE_ATK_DEF takes sign 1 with no div or mul")
    if stat == "MAX_ATK_DEF" and "final" in amount:
        raise SystemExit(f"{where}: MAX_ATK_DEF takes no final")
    a2 = [LAST_CARD_STAT[stat]]
    if div == 2:
        a2.append(LAST_CARD_DIV_2)
    # INF17 (Ace of Sword): "final": true reads the LAST CARD's final ATK (ATK only).
    if "final" in amount:
        if amount["final"] is not True or stat != "ATK":
            raise SystemExit(f"{where}: amount final must be true and needs stat ATK")
        a2.append("EFFECT_LAST_FINAL_ATK")
    # s0 = sign * mul: the C multiplies by s0 (ChangeLpLastCard), so the magnitude carries mul. -1000..1000 fits s16.
    s0 = _int_in(sign * mul, -LAST_CARD_MUL_MAX, LAST_CARD_MUL_MAX, "amount sign * mul", where)
    return " | ".join(a2), str(s0)


# SK_CHANGE_LP "amount": {"from": "EVENT", "sign": -1|1, "mul": 1..1000} (ON_LP_GAIN and ON_EFFECT_DAMAGE entries only):
# amount = sign * mul * the event's LP change (the event's param, |delta|). a1 = EFFECT_LP_EVENT, a2 = 0, s0 = sign * mul.
LP_EVENT_AMOUNT_FROM = "EVENT"
LP_EVENT_AMOUNT_KEYS = frozenset({"from", "sign", "mul"})
LP_EVENT_C = "EFFECT_LP_EVENT"
LP_EVENT_MUL_MAX = 1000


def _event_amount(amount: dict, where: str, trigger: Optional[str]) -> str:
    """SK_CHANGE_LP "amount" object from EVENT (ON_LP_GAIN and ON_EFFECT_DAMAGE only): s0 = sign * mul."""
    if trigger not in LP_WHO_TRIGGERS:
        raise SystemExit(f"{where}: an EVENT amount is only valid in an ON_LP_GAIN or ON_EFFECT_DAMAGE entry, "
                         f"not {trigger}")
    unknown = set(amount) - LP_EVENT_AMOUNT_KEYS
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use {sorted(LP_EVENT_AMOUNT_KEYS)}")
    missing = LP_EVENT_AMOUNT_KEYS - set(amount)
    if missing:
        raise SystemExit(f"{where}: amount missing keys {sorted(missing)}")
    sign = amount["sign"]
    if type(sign) is not int or sign not in (-1, 1):
        raise SystemExit(f"{where}: amount sign must be -1 or 1, got {sign!r}")
    mul = amount["mul"]
    if type(mul) is not int or not 1 <= mul <= LP_EVENT_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{LP_EVENT_MUL_MAX}, got {mul!r}")
    return str(_int_in(sign * mul, -LP_EVENT_MUL_MAX, LP_EVENT_MUL_MAX, "amount sign * mul", where))


# PG31 (Wave-Motion Cannon): SK_CHANGE_LP "amount": {"from": "THIS_COUNTER", "sign": -1|1, "mul": 1..1000} (SPELL_IGNITION entries
# only): amount = sign * mul * the owning Spell's counter (its permStage, the Standby Phases counted by the ON_STANDBY row).
# a1 = EFFECT_LP_THIS_COUNTER, a2 = 0, s0 = sign * mul. No counter (0) is NO_TARGET at run time.
# PG38 (Chaos Emperor Dragon): SK_CHANGE_LP "amount": {"from": "PRIOR_OPP", "sign": -1|1, "mul": 1..1000} with who OPP, after a
# card-acting step: sign * mul times the cards that step moved which the opponent owned (EffectPriorCount.countFor). a1 =
# EFFECT_LP_PRIOR_OPP, a2 = 0, s0 = sign * mul.
PRIOR_OPP_AMOUNT_FROM = "PRIOR_OPP"
PRIOR_OPP_AMOUNT_KEYS = frozenset({"from", "sign", "mul"})
PRIOR_OPP_LP_C = "EFFECT_LP_PRIOR_OPP"
PRIOR_OPP_MUL_MAX = 1000


def _prior_opp_amount(amount: dict, where: str) -> str:
    """SK_CHANGE_LP "amount" from PRIOR_OPP: s0 = sign * mul (the sign and mul keys are both required)."""
    unknown = set(amount) - PRIOR_OPP_AMOUNT_KEYS
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use {sorted(PRIOR_OPP_AMOUNT_KEYS)}")
    missing = PRIOR_OPP_AMOUNT_KEYS - set(amount)
    if missing:
        raise SystemExit(f"{where}: amount missing keys {sorted(missing)}")
    sign = amount["sign"]
    if type(sign) is not int or sign not in (-1, 1):
        raise SystemExit(f"{where}: amount sign must be -1 or 1, got {sign!r}")
    mul = amount["mul"]
    if type(mul) is not int or not 1 <= mul <= PRIOR_OPP_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{PRIOR_OPP_MUL_MAX}, got {mul!r}")
    return str(_int_in(sign * mul, -PRIOR_OPP_MUL_MAX, PRIOR_OPP_MUL_MAX, "amount sign * mul", where))


THIS_COUNTER_AMOUNT_FROM = "THIS_COUNTER"
THIS_COUNTER_AMOUNT_KEYS = frozenset({"from", "sign", "mul"})
THIS_COUNTER_C = "EFFECT_LP_THIS_COUNTER"
THIS_COUNTER_MUL_MAX = 1000


def _this_counter_amount(amount: dict, where: str, trigger: Optional[str]) -> str:
    """SK_CHANGE_LP "amount" object from THIS_COUNTER (SPELL_IGNITION only): s0 = sign * mul."""
    if trigger != SPELL_IGNITION_TRIGGER:
        raise SystemExit(f"{where}: a THIS_COUNTER amount is only valid in a SPELL_IGNITION entry, not {trigger}")
    unknown = set(amount) - THIS_COUNTER_AMOUNT_KEYS
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use {sorted(THIS_COUNTER_AMOUNT_KEYS)}")
    missing = THIS_COUNTER_AMOUNT_KEYS - set(amount)
    if missing:
        raise SystemExit(f"{where}: amount missing keys {sorted(missing)}")
    sign = amount["sign"]
    if type(sign) is not int or sign not in (-1, 1):
        raise SystemExit(f"{where}: amount sign must be -1 or 1, got {sign!r}")
    mul = amount["mul"]
    if type(mul) is not int or not 1 <= mul <= THIS_COUNTER_MUL_MAX:
        raise SystemExit(f"{where}: amount mul must be an integer in 1..{THIS_COUNTER_MUL_MAX}, got {mul!r}")
    return str(_int_in(sign * mul, -THIS_COUNTER_MUL_MAX, THIS_COUNTER_MUL_MAX, "amount sign * mul", where))


def _attacker_amount(amount: dict, where: str, trigger: Optional[str]) -> tuple[str, str, str]:
    """SK_CHANGE_LP "amount" object from ATTACKER (TRAP_ON_ATTACK only): (a1, a2, s0) for the step. The attacker's final ATK,
    times the sign. Validates every key and value."""
    if trigger != ATTACKER_AMOUNT_TRIGGER:
        raise SystemExit(f"{where}: an ATTACKER amount is only valid in a TRAP_ON_ATTACK entry")
    unknown = set(amount) - ATTACKER_AMOUNT_KEYS
    if unknown:
        raise SystemExit(f"{where}: amount keys {sorted(unknown)} are not allowed; use {sorted(ATTACKER_AMOUNT_KEYS)}")
    missing = ATTACKER_AMOUNT_KEYS - set(amount)
    if missing:
        raise SystemExit(f"{where}: amount missing keys {sorted(missing)}")
    if amount["stat"] != ATTACKER_AMOUNT_STAT:
        raise SystemExit(f"{where}: an ATTACKER amount stat must be {ATTACKER_AMOUNT_STAT}, got {amount['stat']!r}")
    sign = amount["sign"]
    if type(sign) is not int or sign not in (-1, 1):
        raise SystemExit(f"{where}: amount sign must be -1 or 1, got {sign!r}")
    return LP_ATTACKER_C, "0", str(sign)


def _change_lp_per_count_args(step: dict, card_id: str, filters: "FilterTable") -> tuple[str, str, str, str, str]:
    """SK_CHANGE_LP_PER_COUNT: a0 = who (SELF / OPP), a1 = zone, a2 = count_who (a WHO value), s0 = each (non-zero), filter."""
    where = f"scripts ({card_id}) SK_CHANGE_LP_PER_COUNT"
    spec = SKELETON_SPECS["SK_CHANGE_LP_PER_COUNT"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if step["who"] not in LP_PER_COUNT_WHO:
        raise SystemExit(f"{where}: who must be SELF or OPP (the duelist whose LP changes), got {step['who']!r}")
    if step["count_who"] not in LP_PER_COUNT_COUNT_WHO:
        raise SystemExit(f"{where}: count_who must be SELF, OPP or BOTH, got {step['count_who']!r}")
    zone = step["zone"]
    if not isinstance(zone, str) or zone not in spec["zones"]:
        raise SystemExit(f"{where}: zone {zone!r} not allowed (use {sorted(spec['zones'])})")
    each = _int_in(step["each"], -32768, 32767, "each", where)
    if each == 0:
        raise SystemExit(f"{where}: each must be non-zero")
    filter_index = "0"
    if "filter" in step:
        filter_index = str(filters.index_for(step["filter"], card_id))
    return (WHO_ENUM[step["who"]], ZONE_ENUM[zone], WHO_ENUM[step["count_who"]], str(each), filter_index)


def _summon_duelist(value, key: str, where: str) -> str:
    """SK_SPECIAL_SUMMON from_who / to_who: SELF (default) or OPP, relative to the controller."""
    if value not in ("SELF", "OPP"):
        raise SystemExit(f"{where}: {key} must be SELF or OPP, got {value!r}")
    return WHO_ENUM[value]


# SK_SPECIAL_SUMMON position: the summon position, in the HIGH byte of s0 (the low byte is from_who). ATTACK is 0, so
# an entry without the key keeps the bare from_who s0 it always had. Names from enum EffectSummonPosition (effect_skeleton.h).
# SK_SPECIAL_SUMMON "from": a list of 2 or 3 distinct zones (HAND, DECK, GRAVEYARD) is one a1 = EFFECT_ZONE_MULTI_FLAG | the mask
# of the zones (effect_skeleton.h). A string keeps its single-zone enum value. Order in the mask is fixed; the player does not pick.
SUMMON_FROM_ORDER = ("HAND", "DECK", "GRAVEYARD")
SUMMON_FROM_MULTI_BIT = {"HAND": "EFFECT_ZONE_MULTI_HAND", "DECK": "EFFECT_ZONE_MULTI_DECK",
                         "GRAVEYARD": "EFFECT_ZONE_MULTI_GRAVEYARD"}
SUMMON_FROM_MULTI_MIN = 2


def _summon_from_a1(value, where: str) -> str:
    """SK_SPECIAL_SUMMON a1 from "from": one zone name (its ZONE_ENUM) or a list of 2 or 3 distinct zones (the multi-zone mask)."""
    allowed = SKELETON_SPECS["SK_SPECIAL_SUMMON"]["from"]
    if isinstance(value, str):
        if value not in allowed:
            raise SystemExit(f"{where}: from {value!r} not allowed")
        return ZONE_ENUM[value]
    if not isinstance(value, list):
        raise SystemExit(f"{where}: from must be a zone name or a list of zones, got {value!r}")
    if not SUMMON_FROM_MULTI_MIN <= len(value) <= len(SUMMON_FROM_ORDER):
        raise SystemExit(f"{where}: from list needs 2 or 3 zones, got {len(value)}")
    for zone in value:
        if not isinstance(zone, str) or zone not in allowed or zone not in SUMMON_FROM_ORDER:
            raise SystemExit(f"{where}: from {zone!r} is not one of {list(SUMMON_FROM_ORDER)}")
    if len(set(value)) != len(value):
        raise SystemExit(f"{where}: from repeats a zone")
    bits = [SUMMON_FROM_MULTI_BIT[z] for z in SUMMON_FROM_ORDER if z in value]
    return "(EFFECT_ZONE_MULTI_FLAG | " + " | ".join(bits) + ")"


SUMMON_POSITION_ENUM = {
    "ATTACK": "EFFECT_SUMMON_POS_ATTACK",
    "DEFENSE": "EFFECT_SUMMON_POS_DEFENSE",
    "FACE_DOWN_DEFENSE": "EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE",
    "CHOICE": "EFFECT_SUMMON_POS_CHOICE",
}


# PG39: the two new SK_SPECIAL_SUMMON sources. BANISHED = the controller's removed-from-play list (Dimension Fusion); who BOTH
# makes one step over both duelists' lists. EXTRA_DECK = the active Extra Deck of the player (Metamorphosis, as the legacy reads it).
PG39_ZONE_FILTER_KEYS = frozenset({"face_up_only", "face_down_only", "exclude_self", "defense_only", "attack_only",
                                   "special_summoned", "highest_atk", "atk_max_lp", "owned_by_self"})


def _summon_zone_rules(step: dict, where: str) -> None:
    """PG39: the keys the BANISHED and EXTRA_DECK sources take. who is only for BANISHED, and only BOTH. BANISHED takes no pick,
    event_card or remembered. EXTRA_DECK takes count 1 and no from_who, to_who, who, pick, event_card, remembered or position.
    Neither takes a position (the summon is face-up Attack Position, as the legacy)."""
    frm = step.get("from")
    if frm in ("BANISHED", "EXTRA_DECK") and isinstance(step.get("filter"), dict):
        # The matched card has no zone (EffectFilter_MatchCard gets NULL): the zone keys would read nothing.
        zoned = sorted(PG39_ZONE_FILTER_KEYS & set(step["filter"]))
        if zoned:
            raise SystemExit(f"{where}: {frm} takes no zone filter keys, got {zoned}")
    if "who" in step:
        if frm != "BANISHED":
            raise SystemExit(f"{where}: who is only for SK_SPECIAL_SUMMON from BANISHED")
        if step["who"] != "BOTH":
            raise SystemExit(f"{where}: who must be BOTH, got {step['who']!r}")
        if "from_who" in step or "to_who" in step:
            raise SystemExit(f"{where}: who BOTH takes no from_who or to_who")
    if frm == "BANISHED":
        for key in ("event_card", "remembered", "pick", "position"):
            if key in step:
                raise SystemExit(f"{where}: BANISHED takes no {key}")
    if frm == "EXTRA_DECK":
        if step.get("count") != 1:
            raise SystemExit(f"{where}: EXTRA_DECK needs count 1")
        for key in ("from_who", "to_who", "pick", "event_card", "remembered"):
            if key in step:
                raise SystemExit(f"{where}: EXTRA_DECK takes no {key}")
        # PG40 (Magical Scientist): position CHOICE is the player's Attack or Defense pick (the AI: Attack, as the legacy).
        if step.get("position") not in (None, "ATTACK", "CHOICE"):
            raise SystemExit(f"{where}: EXTRA_DECK position must be ATTACK or CHOICE, got {step.get('position')!r}")
        if "return_to_extra_at_end" in step and step["return_to_extra_at_end"] is not True:
            raise SystemExit(f"{where}: return_to_extra_at_end must be true")
    if step.get("position") == "CHOICE" and frm != "EXTRA_DECK":
        raise SystemExit(f"{where}: position CHOICE is only for SK_SPECIAL_SUMMON from EXTRA_DECK")
    if "return_to_extra_at_end" in step and frm != "EXTRA_DECK":
        raise SystemExit(f"{where}: return_to_extra_at_end is only for SK_SPECIAL_SUMMON from EXTRA_DECK")


def _summon_both_gy_pick(step: dict, where: str) -> None:
    """INF24 (Colossal Fighter): from_who BOTH is only the Graveyard pick of one card (from GRAVEYARD, pick true, count 1): the
    controller picks from either duelist's Graveyard (the AI the highest ATK). Every other shape keeps the SELF / OPP refusal."""
    if step.get("from") != "GRAVEYARD" or step.get("pick") is not True or step.get("count") != 1:
        raise SystemExit(f"{where}: from_who must be SELF or OPP, got 'BOTH' (BOTH is only for from GRAVEYARD with pick and count 1)")
    for key in ("event_card", "remembered"):
        if key in step:
            raise SystemExit(f"{where}: from_who BOTH takes no {key}")


def _summon_s0(step: dict, where: str, from_who: Optional[str] = None) -> str:
    """SK_SPECIAL_SUMMON s0 = from_who | (position << EFFECT_SUMMON_POS_SHIFT). ATTACK (the default) is the bare from_who.
    from_who (PG39) overrides the key: the who BOTH encoding is EFFECT_WHO_BOTH."""
    if from_who is None and step.get("from_who") == "BOTH":
        _summon_both_gy_pick(step, where)
        from_who = WHO_ENUM["BOTH"]
    who = from_who if from_who is not None else _summon_duelist(step.get("from_who", "SELF"), "from_who", where)
    position = _enum_value(SUMMON_POSITION_ENUM, step.get("position", "ATTACK"), "position", where)
    if position == SUMMON_POSITION_ENUM["ATTACK"]:
        return who
    return f"({who} | ({position} << EFFECT_SUMMON_POS_SHIFT))"


def _event_card_check(step: dict, trigger: Optional[str], where: str) -> None:
    """SK_SPECIAL_SUMMON event_card (PG7): the monster summoned is the ON_BATTLE_DESTROYS event's card, the battle loser,
    taken from its owner's Graveyard (the loser is the opponent of the controller, so from_who must be OPP). Only in an
    ON_BATTLE_DESTROYS entry; no count (the summon takes the one card) and no filter."""
    if step["event_card"] is not True:
        raise SystemExit(f"{where}: event_card must be true, got {step['event_card']!r}")
    if trigger != "ON_BATTLE_DESTROYS":
        raise SystemExit(f"{where}: event_card needs trigger ON_BATTLE_DESTROYS, got {trigger!r}")
    if "count" in step:
        raise SystemExit(f"{where}: event_card is exclusive with count")
    if "filter" in step:
        raise SystemExit(f"{where}: event_card is exclusive with filter")
    if step.get("from") != "GRAVEYARD":
        raise SystemExit(f"{where}: event_card needs from GRAVEYARD, got {step.get('from')!r}")
    if step.get("from_who") != "OPP":
        raise SystemExit(f"{where}: event_card needs from_who OPP (the battle loser's Graveyard), got "
                         f"{step.get('from_who')!r}")


# PG28 (Drop Off): SK_DISCARD "event_card": true discards the card the event names (the drawn card of a normal draw), from the
# drawing duelist's hand. a1 bit (effect_skeleton.h EFFECT_DISCARD_EVENT_CARD). Only in a TRAP_ON_OPP_DRAW entry with normal_draw.
DISCARD_EVENT_CARD_A1 = "EFFECT_DISCARD_EVENT_CARD"
# PG42 (Forced Requisition): SK_DISCARD "count": "EVENT" (a pick of the ON_DISCARD event's count, TRAP_ON_MY_DISCARD only): the a2
# marker EFFECT_COUNT_EVENT (0xFC, include/effect_skeleton.h). Numeric counts stay below its value.
DISCARD_EVENT_COUNT = "EVENT"
DISCARD_EVENT_C = "EFFECT_COUNT_EVENT"
DISCARD_EVENT_C_VALUE = 0xFC


def _discard_event_check(step: dict, trigger, where: str) -> None:
    """PG42 (Forced Requisition): count EVENT is for TRAP_ON_MY_DISCARD only, with who OPP, pick true and picker OPP (the opponent
    chooses each card it discards, as many as the event's count); no filter, all, exact or event_card."""
    if trigger != "TRAP_ON_MY_DISCARD":
        raise SystemExit(f"{where}: count EVENT is only for TRAP_ON_MY_DISCARD, not {trigger}")
    if step.get("who") != "OPP" or step.get("pick") is not True or step.get("picker") != "OPP":
        raise SystemExit(f"{where}: count EVENT needs who OPP, pick true and picker OPP")
    extra = {"filter", "all", "exact", "event_card"} & set(step)
    if extra:
        raise SystemExit(f"{where}: count EVENT takes no {sorted(extra)}")


def _discard_event_card_check(step: dict, trigger: Optional[str], where: str) -> None:
    if step["event_card"] is not True:
        raise SystemExit(f"{where}: event_card must be true, got {step['event_card']!r}")
    if trigger != "TRAP_ON_OPP_DRAW":
        raise SystemExit(f"{where}: event_card needs trigger TRAP_ON_OPP_DRAW, got {trigger!r}")
    if step.get("who") != "OPP":
        raise SystemExit(f"{where}: event_card needs who OPP (the drawing duelist), got {step.get('who')!r}")
    if "count" in step:
        raise SystemExit(f"{where}: event_card is exclusive with count (the drawn card is the one card)")
    if "filter" in step or "pick" in step or "picker" in step or "exact" in step or "all" in step:
        raise SystemExit(f"{where}: event_card is exclusive with filter, pick, picker, exact and all")


# PG28 (Vampire Baby): SK_SPECIAL_SUMMON "remembered": the card the controller's Vampire Baby remembered (SK_NOTE_BATTLE_KILL), from
# the other duelist's Graveyard. Only in an ON_END_OF_BATTLE_PHASE entry; exclusive with count, filter, pick and event_card.
REMEMBERED_KILL_A2 = "EFFECT_COUNT_REMEMBERED_KILL"


def _remembered_kill_check(step: dict, trigger: Optional[str], where: str) -> None:
    if step["remembered"] is not True:
        raise SystemExit(f"{where}: remembered must be true, got {step['remembered']!r}")
    if trigger != "ON_END_OF_BATTLE_PHASE":
        raise SystemExit(f"{where}: remembered needs trigger ON_END_OF_BATTLE_PHASE, got {trigger!r}")
    if step.get("from") != "GRAVEYARD":
        raise SystemExit(f"{where}: remembered needs from GRAVEYARD, got {step.get('from')!r}")
    if step.get("from_who") != "OPP":
        raise SystemExit(f"{where}: remembered needs from_who OPP (the battle loser's Graveyard), got {step.get('from_who')!r}")
    if "count" in step:
        raise SystemExit(f"{where}: remembered is exclusive with count")
    if "filter" in step or "pick" in step or "event_card" in step:
        raise SystemExit(f"{where}: remembered is exclusive with filter, pick and event_card")


# SK_TRIBUTE "count": how many monsters are sent (1..TRIBUTE_COUNT_MAX, default 1). Encoded in a2 (the runtime reads it there).
TRIBUTE_COUNT_MAX = 5


def _set_lp_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG26 SK_SET_LP (Self-Destruct Button): a0 = who (SELF, OPP or BOTH), amount 0 only (the LP becomes 0). No other keys."""
    where = f"scripts ({card_id}) SK_SET_LP"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SET_LP"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if type(step["amount"]) is not int or step["amount"] != 0:
        raise SystemExit(f"{where}: amount must be 0 (the LP becomes 0), got {step['amount']!r}")
    a0 = _who_value(step["who"], "SK_SET_LP", trigger, where)
    return a0, "0", "0", "0", "0"


def _swap_deck_gy_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG31 SK_SWAP_DECK_GRAVEYARD (Exchange of the Spirit): who BOTH only, in an ACTIVATE entry (the one activation). No other keys."""
    where = f"scripts ({card_id}) SK_SWAP_DECK_GRAVEYARD"
    if trigger != "ACTIVATE":
        raise SystemExit(f"{where}: SK_SWAP_DECK_GRAVEYARD is only for an ACTIVATE entry, got {trigger!r}")
    if step.get("who") != "BOTH":
        raise SystemExit(f"{where}: who must be BOTH (each duelist swaps its Graveyard and Deck), got {step.get('who')!r}")
    return WHO_ENUM["BOTH"], "0", "0", "0", "0"


def _mark_target_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG32 SK_MARK_TARGET (Mask of Dispel): an ACTIVATE entry only, who BOTH, pick true, and a filter for a face-up Spell
    (card_kind SPELL, face_up_only true, exclude_self true: the Mask does not mark itself). a0 = BOTH, a1 = EFFECT_STEP_PICK,
    a2 = 0, s0 = 0, filter = the candidate filter. The mark is kept per Spell zone (effect_mark_target.c)."""
    where = f"scripts ({card_id}) SK_MARK_TARGET"
    spec = SKELETON_SPECS["SK_MARK_TARGET"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if trigger != "ACTIVATE":
        raise SystemExit(f"{where}: SK_MARK_TARGET is only for an ACTIVATE entry, got {trigger!r}")
    if step["who"] != "BOTH":
        raise SystemExit(f"{where}: who must be BOTH (either side's Spell), got {step['who']!r}")
    if step["pick"] is not True:
        raise SystemExit(f"{where}: pick must be true (the controller chooses the Spell)")
    flt = step["filter"]
    if (not isinstance(flt, dict) or flt.get("card_kind") != "SPELL" or flt.get("face_up_only") is not True
            or flt.get("exclude_self") is not True):
        raise SystemExit(f"{where}: filter needs card_kind SPELL, face_up_only true and exclude_self true")
    return WHO_ENUM["BOTH"], "EFFECT_STEP_PICK", "0", "0", str(filters.index_for(flt, card_id))


def _lock_zones_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG32 SK_LOCK_ZONES (Ground Collapse): an ACTIVATE entry only, count 2 (the two zones), no other keys. a0 = BOTH (either side may be
    asked for a zone), a2 = 2. The zones are picked among the empty Main Monster Zones (effect_skeleton_ops.c)."""
    where = f"scripts ({card_id}) SK_LOCK_ZONES"
    spec = SKELETON_SPECS["SK_LOCK_ZONES"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if trigger != "ACTIVATE":
        raise SystemExit(f"{where}: SK_LOCK_ZONES is only for an ACTIVATE entry, got {trigger!r}")
    if step["count"] != 2:
        raise SystemExit(f"{where}: count must be 2 (the two locked Main Monster Zones), got {step['count']!r}")
    return WHO_ENUM["BOTH"], "EFFECT_STEP_PICK", "2", "0", "0"


def _level_delta_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG33 SK_LEVEL_DELTA_HAND_TURN (Cost Down): an ACTIVATE entry of a Spell Card only, who SELF only, and an amount from -9 to -1.
    a0 = SELF, a2 = the reduction (the magnitude; effect_skeleton_ops.c LevelDeltaHandTurnOp). No other keys."""
    where = f"scripts ({card_id}) SK_LEVEL_DELTA_HAND_TURN"
    spec = SKELETON_SPECS["SK_LEVEL_DELTA_HAND_TURN"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if trigger != "ACTIVATE" or _card_color(card_id, where) != "SPELL_CARD":
        raise SystemExit(f"{where}: only for a Spell Card's ACTIVATE entry, got {trigger!r}")
    if step.get("who") != "SELF":
        raise SystemExit(f"{where}: who must be SELF (the controller's hand), got {step.get('who')!r}")
    amount = step.get("amount")
    if type(amount) is not int or not (-9 <= amount <= -1):
        raise SystemExit(f"{where}: amount must be an integer from -9 to -1, got {amount!r}")
    return WHO_ENUM["SELF"], "0", str(-amount), "0", "0"


def _no_effect_damage_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """DT9 SK_NO_EFFECT_DAMAGE_THIS_TURN (Cyber Kirin): an IGNITION entry only (the controller's own turn; the card's text has no
    timing clause), who SELF only, and no other keys. The flag is per fixed duelist and is cleared at the turn start (effect_no_effect_damage.c)."""
    where = f"scripts ({card_id}) SK_NO_EFFECT_DAMAGE_THIS_TURN"
    spec = SKELETON_SPECS["SK_NO_EFFECT_DAMAGE_THIS_TURN"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if trigger != "IGNITION":
        raise SystemExit(f"{where}: only for an IGNITION entry, got {trigger!r}")
    if step.get("who") != "SELF":
        raise SystemExit(f"{where}: who must be SELF (the controller), got {step.get('who')!r}")
    return WHO_ENUM["SELF"], "0", "0", "0", "0"


def _swap_atk_def_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG29 SK_SWAP_ATK_DEF (ON_STANDBY only): who SELF, a picked monster (a1 EFFECT_STEP_PICK, count 1), the filter, and until
    OPP_NEXT_TURN_END (the swap ends at the opponent's End Phase; the runtime's rule, no s0 value)."""
    where = f"scripts ({card_id}) SK_SWAP_ATK_DEF"
    if trigger != "ON_STANDBY":
        raise SystemExit(f"{where}: SK_SWAP_ATK_DEF is only for an ON_STANDBY entry, got {trigger!r}")
    if step.get("who") != "SELF":
        raise SystemExit(f"{where}: who must be SELF (the controller's monster), got {step.get('who')!r}")
    if step.get("pick") is not True:
        raise SystemExit(f"{where}: pick must be true")
    if step.get("until") != "OPP_NEXT_TURN_END":
        raise SystemExit(f"{where}: until must be OPP_NEXT_TURN_END, got {step.get('until')!r}")
    if not isinstance(step.get("filter"), dict) or step["filter"].get("card_kind") != "MONSTER":
        raise SystemExit(f"{where}: filter needs card_kind MONSTER")
    filter_index = str(filters.index_for(step["filter"], card_id))
    return "EFFECT_WHO_SELF", "EFFECT_STEP_PICK", "0", "0", filter_index


def _deck_to_top_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG29 SK_DECK_TO_TOP (ON_FLIP only): the controller picks the filter's card from its Deck. a0 = SELF, a1 = the or_hand_if flag
    (EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD) or 0, s0 = the or_hand_if card id, filter index."""
    where = f"scripts ({card_id}) SK_DECK_TO_TOP"
    if trigger != "ON_FLIP":
        raise SystemExit(f"{where}: SK_DECK_TO_TOP is only for an ON_FLIP entry, got {trigger!r}")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_DECK_TO_TOP"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if not isinstance(step.get("filter"), dict) or step["filter"].get("card_kind") not in ("SPELL", "TRAP"):
        raise SystemExit(f"{where}: filter needs card_kind SPELL or TRAP")
    a1 = "0"
    s0 = "0"
    if "or_hand_if" in step:
        cond = step["or_hand_if"]
        if not isinstance(cond, dict) or set(cond) != {"card_on_field"}:
            raise SystemExit(f"{where}: or_hand_if takes exactly one key, card_on_field (a card constant)")
        name = cond["card_on_field"]
        if not isinstance(name, str) or name not in filters.card_ids:
            raise SystemExit(f"{where}: or_hand_if card_on_field {name!r} is not a card id")
        a1 = "EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD"
        s0 = str(filters.card_ids[name])
    filter_index = str(filters.index_for(step["filter"], card_id))
    return "EFFECT_WHO_SELF", a1, "0", s0, filter_index


def _tribute_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str] = None) -> tuple[str, str, str, str, str]:
    """SK_TRIBUTE: a0 = SELF (the controller's monsters, the default) or TURN_PLAYER / OPP_OF_TURN_PLAYER (PG21, Ectoplasmer),
    a1 = EFFECT_STEP_PICK or 0, a2 = count (default 1), filter."""
    where = f"scripts ({card_id}) SK_TRIBUTE"
    spec = SKELETON_SPECS["SK_TRIBUTE"]
    # PG21: "who" is a key only as TURN_PLAYER or OPP_OF_TURN_PLAYER (the Ectoplasmer End Phase tribute); any other who is unknown.
    turn_who = {"who"} if step.get("who") in TURN_PLAYER_WHO else set()
    unknown = set(step) - {"op"} - spec["keys"] - turn_who
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    a0 = "EFFECT_WHO_SELF"
    if turn_who:
        a0 = _who_value(step["who"], "SK_TRIBUTE", trigger, where)
    # DT8a (Turbo Booster, "Tribute this card"): "this_card": true tributes the owning monster itself (a0 EFFECT_STEP_THIS_CARD,
    # checked before who, as the other this_card ops). An IGNITION cost only: no filter, pick, count or who.
    if "this_card" in step:
        if step["this_card"] is not True:
            raise SystemExit(f"{where}: this_card must be true, got {step['this_card']!r}")
        if trigger != "IGNITION":
            raise SystemExit(f"{where}: this_card needs trigger IGNITION (the owner tributes itself as its cost), got {trigger!r}")
        extra = set(step) - {"op", "this_card"}
        if extra:
            raise SystemExit(f"{where}: this_card takes only the op and this_card, not {sorted(extra)}")
        return "EFFECT_STEP_THIS_CARD", "0", "1", "0", "0"
    a1 = "0"
    if "pick" in step:
        if not isinstance(step["pick"], bool):
            raise SystemExit(f"{where}: pick must be true or false")
        if step["pick"]:
            a1 = "EFFECT_STEP_PICK"
    if "note_last" in step:
        # PG26 (Mystik Wok): the tributed monster is noted as LAST CARD with its final ATK / DEF (TributeNotingLastCard).
        if step["note_last"] is not True:
            raise SystemExit(f"{where}: note_last must be true, got {step['note_last']!r}")
        a1 = "EFFECT_TRIBUTE_NOTE_LAST" if a1 == "0" else f"{a1} | EFFECT_TRIBUTE_NOTE_LAST"
    # PG25: a tribute whose filter names a Deck summon by level (deck_level_rel) notes LAST CARD for that summon (Insect Imitation).
    if isinstance(step.get("filter"), dict) and ("deck_level_rel" in step["filter"] or "extra_level_rel" in step["filter"]):
        a1 = "EFFECT_TRIBUTE_NOTE_LAST" if a1 == "0" else f"{a1} | EFFECT_TRIBUTE_NOTE_LAST"
    count = 1
    if "count" in step:
        count = _int_in(step["count"], 1, TRIBUTE_COUNT_MAX, "count", where)
    # PG29 (Magical Dimension): a cancelled tribute pick ends the row's remaining steps (the Spell's last step still runs). Set
    # in s0; effect_scripts.c (EffectScript_RunAsCancellable) reads it. Only with a picked tribute.
    s0 = "0"
    if "cancel_ends_row" in step:
        if step["cancel_ends_row"] is not True:
            raise SystemExit(f"{where}: cancel_ends_row must be true, got {step['cancel_ends_row']!r}")
        if step.get("pick") is not True:
            raise SystemExit(f"{where}: cancel_ends_row needs pick true")
        s0 = "EFFECT_STEP_CANCEL_ENDS_ROW"
    filter_index = "0"
    if "filter" in step:
        filter_index = str(filters.index_for(step["filter"], card_id))
    return a0, a1, str(count), s0, filter_index


def _token_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_TOKEN: a0 = who (SELF / OPP), a1 = EFFECT_POS_*, a2 = count, s0 = the token's card id, no filter.

    A token id above 0x7FFF (the removed-card stubs, 0xE000 + n) is cast to s16; the runtime reads it back as u16."""
    where = f"scripts ({card_id}) SK_TOKEN"
    spec = SKELETON_SPECS["SK_TOKEN"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if trigger == "PERMANENT":
        raise SystemExit(f"{where}: SK_TOKEN is not allowed in a PERMANENT entry (it would summon on every scan)")
    if step["who"] not in ("SELF", "OPP"):
        raise SystemExit(f"{where}: who must be SELF or OPP (one duelist's monster row), got {step['who']!r}")
    count = step["count"]
    if type(count) is not int or not 1 <= count <= TOKEN_COUNT_MAX:
        raise SystemExit(f"{where}: count must be an integer in 1..{TOKEN_COUNT_MAX}, got {count!r}")
    if step["position"] not in TOKEN_POSITION_ENUM:
        raise SystemExit(f"{where}: position must be ATTACK or DEFENSE, got {step['position']!r}")
    token = step["token"]
    if not isinstance(token, str) or token not in filters.card_ids:
        raise SystemExit(f"{where}: token {token!r} is not a card id")
    value = filters.card_ids[token]
    s0 = str(value) if value <= 0x7FFF else f"(s16){value}"
    a1 = TOKEN_POSITION_ENUM[step["position"]]
    if "all_or_nothing" in step:
        if step["all_or_nothing"] is not True:
            raise SystemExit(f"{where}: all_or_nothing must be true, got {step['all_or_nothing']!r}")
        a1 = f"({a1} | EFFECT_TOKEN_ALL_OR_NOTHING)"
    if "ready" in step:
        if step["ready"] is not True:
            raise SystemExit(f"{where}: ready must be true, got {step['ready']!r}")
        a1 = f"({a1} | EFFECT_TOKEN_READY)"
    return WHO_ENUM[step["who"]], a1, str(count), s0, "0"


# SK_FUSION_SUMMON (effect_skeleton_fusion.c). from: a non-empty list of zones, no repeats; a1 = their EFFECT_FUSION_FROM_* mask,
# written in FUSION_FROM_ORDER. materials: SEND (default) or BANISH, s0 = EFFECT_FUSION_*. a0 = a2 = 0.
FUSION_FROM_ORDER = ("HAND", "FIELD", "GRAVEYARD")
FUSION_FROM_ENUM = {"HAND": "EFFECT_FUSION_FROM_HAND", "FIELD": "EFFECT_FUSION_FROM_FIELD",
                    "GRAVEYARD": "EFFECT_FUSION_FROM_GRAVEYARD"}
FUSION_MATERIALS_ENUM = {"SEND": "EFFECT_FUSION_SEND", "BANISH": "EFFECT_FUSION_BANISH"}
# The filter matches the Fusion result (a monster): card_kind ANY or MONSTER only.
FUSION_RESULT_KINDS = ("ANY", "MONSTER")
# Filter flags that need a zone (the result has none, so they could never match). Refused when true.
FUSION_FILTER_ZONE_KEYS = ("face_up_only", "face_down_only", "exclude_self", "defense_only", "special_summoned",
                           "highest_atk", "atk_max_lp")
# Filter flags that need the owning card (a run). The Fusion match passes no run, so they are refused too.
FUSION_FILTER_OWNER_KEYS = ("except_self_name",)


def _fusion_summon_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """SK_FUSION_SUMMON: (a0, a1, a2, s0, filter index). Refuses any key but from, materials and filter."""
    where = f"scripts ({card_id}) SK_FUSION_SUMMON"
    spec = SKELETON_SPECS["SK_FUSION_SUMMON"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    zones = step["from"]
    if not isinstance(zones, list) or not zones:
        raise SystemExit(f"{where}: from must be a non-empty list of HAND, FIELD or GRAVEYARD")
    for zone in zones:
        if not isinstance(zone, str) or zone not in FUSION_FROM_ENUM:
            raise SystemExit(f"{where}: from {zone!r} is not one of {list(FUSION_FROM_ORDER)}")
    if len(set(zones)) != len(zones):
        raise SystemExit(f"{where}: from repeats a zone")
    a1 = "(" + " | ".join(FUSION_FROM_ENUM[z] for z in FUSION_FROM_ORDER if z in zones) + ")"

    materials = step.get("materials", "SEND")
    if not isinstance(materials, str) or materials not in FUSION_MATERIALS_ENUM:
        raise SystemExit(f"{where}: materials {materials!r} is not one of {sorted(FUSION_MATERIALS_ENUM)}")

    filter_index = "0"
    if "filter" in step:
        fspec = step["filter"]
        if not isinstance(fspec, dict):
            raise SystemExit(f"{where}: filter must be an object")
        if fspec.get("card_kind", "ANY") not in FUSION_RESULT_KINDS:
            raise SystemExit(f"{where}: filter card_kind must be ANY or MONSTER (the Fusion result is a monster)")
        for key in FUSION_FILTER_ZONE_KEYS:
            if fspec.get(key) is True:
                raise SystemExit(f"{where}: filter flag {key} needs a zone; the Fusion result has none")
        for key in FUSION_FILTER_OWNER_KEYS:
            if fspec.get(key) is True:
                raise SystemExit(f"{where}: filter flag {key} needs the owning card; the Fusion match has none")
        filter_index = str(filters.index_for(fspec, card_id))
    return "0", a1, "0", FUSION_MATERIALS_ENUM[materials], filter_index


# SK_EQUIP (effect_skeleton_equip.c, effect_skeleton_ops.c): who = SELF (default), OPP or BOTH; pick (default true: the cursor
# for the player, the first match for the AI); amount = stat stages 0..5; rules = zone RULE flags the monster has while
# equipped (the names SK_BIND takes). At least one of amount > 0 or rules. The filter is on the target monster.
EQUIP_WHO = ("SELF", "OPP", "BOTH")
EQUIP_MAX_STAGES = 5


def _equip_spec(step: dict, card_id: str) -> tuple[str, bool, int, list[str], Optional[dict]]:
    """SK_EQUIP keys: (who, pick, amount, rules, filter). Refuses any key but who, filter, pick, amount and rules."""
    where = f"scripts ({card_id}) SK_EQUIP"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_EQUIP"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    who = step.get("who", "SELF")
    if not isinstance(who, str) or who not in EQUIP_WHO:
        raise SystemExit(f"{where}: who {who!r} is not one of {list(EQUIP_WHO)}")
    pick = step.get("pick", True)
    if not isinstance(pick, bool):
        raise SystemExit(f"{where}: pick must be true or false")
    amount = step.get("amount", 0)
    if type(amount) is not int or not 0 <= amount <= EQUIP_MAX_STAGES:
        raise SystemExit(f"{where}: amount must be an integer 0..{EQUIP_MAX_STAGES} (1 stage = 500 ATK and DEF)")
    stat_row = step.get("stat_row", False)
    if not isinstance(stat_row, bool):
        raise SystemExit(f"{where}: stat_row must be true or false")
    rules = step.get("rules", [])
    if "rules" in step and (not isinstance(rules, list) or not rules):
        raise SystemExit(f"{where}: rules must be a non-empty list of {list(BIND_RULE_NAMES)}")
    for name in rules:
        if name not in BIND_RULE_NAMES:
            raise SystemExit(f"{where}: rule {name!r} is not wired to equips; use one of {list(BIND_RULE_NAMES)}")
    if len(set(rules)) != len(rules):
        raise SystemExit(f"{where}: rules has a repeat")
    if amount == 0 and not rules and not stat_row:
        raise SystemExit(f"{where}: needs amount above 0 or rules (an Equip Spell must change something; "
                         f"stat_row takes its stats from the card's equipped SK_STAT_DELTA row instead)")
    fspec = step.get("filter")
    if fspec is not None:
        if not isinstance(fspec, dict):
            raise SystemExit(f"{where}: filter must be an object")
        if fspec.get("card_kind", "MONSTER") != "MONSTER":
            raise SystemExit(f"{where}: filter card_kind must be MONSTER (the target is a monster)")
    return who, pick, amount, list(rules), fspec


def _equip_mask(rules: list[str]) -> str:
    return "(" + " | ".join(RULE_ENUM[n] for n in BIND_RULE_NAMES if n in rules) + ")" if rules else "0"


def _equip_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """SK_EQUIP: a0 = who, a1 = EFFECT_STEP_PICK or 0, a2 = amount (stages), s0 = index of the rule mask, filter index."""
    who, pick, amount, rules, fspec = _equip_spec(step, card_id)
    a1 = "EFFECT_STEP_PICK" if pick else "0"
    filter_index = str(filters.index_for(fspec, card_id)) if fspec is not None else "0"
    return WHO_ENUM[who], a1, str(amount), str(filters.step_mask_index(_equip_mask(rules))), filter_index


def _equip_rows(scripts: list[dict], card_ids: dict[str, int]) -> list[tuple[int, str, int, list[str]]]:
    """(card value, card macro, stages, rules) for each SK_EQUIP step, sorted by card value. One Equip Spell per card."""
    rows = []
    for s in _expand_all(scripts):
        for st in s["steps"]:
            if st.get("op") != "SK_EQUIP":
                continue
            card = s["cardId"]
            _, _, amount, rules, _ = _equip_spec(st, card)
            rows.append((_card_value(card, card_ids, f"scripts ({card}) SK_EQUIP"), card, amount, rules))
    cards = [r[1] for r in rows]
    if len(set(cards)) != len(cards):
        raise SystemExit(f"SK_EQUIP: a card has more than one equip row: {sorted(set(c for c in cards if cards.count(c) > 1))}")
    return sorted(rows, key=lambda r: r[0])


def render_equip_table(scripts: list[dict], card_ids: dict[str, int]) -> list[str]:
    """Lines for sEffectEquipRows and EFFECT_EQUIP_ROW_COUNT: { cardId, stages, rules } per Equip Spell, sorted by cardId."""
    entries = _equip_rows(scripts, card_ids)
    lines = [
        "/* SK_EQUIP rows: one row per Equip Spell, sorted by cardId. stages = the stat stages it gives the equipped monster, "
        "rules = the EFFECT_RULE_* bits it gives. Read by Effect_EquipRowOfCard (effect.c) and dynamic_equip.c. */",
        "static const struct EffectEquipRow sEffectEquipRows[] "
        "__attribute__((section(\".text\"))) = {",
    ]
    if not entries:
        lines.append("  { CARD_NONE, 0, 0 }, /* placeholder: the manifest has no SK_EQUIP entries */")
    for _, card, stages, rules in entries:
        lines.append(f"  {{ {card}, {stages}, {_equip_mask(rules)} }},")
    lines.append("};")
    lines.append(f"#define EFFECT_EQUIP_ROW_COUNT {len(entries)}")
    lines.append("")
    return lines


COIN_HEADS_RANGE = (1, 4)  # SK_COIN "heads": steps after the toss that run on heads
COIN_TAILS_RANGE = (0, 4)  # SK_COIN "tails": steps after the heads steps that run on tails


COIN_TOSSES_RANGE = (1, 3)  # DT4 SK_COIN "tosses": the coins tossed (1 is the single toss of every older row)


def _coin_tosses(step: dict, where: str) -> tuple[int, int]:
    """DT4: (tosses, heads_min) of an SK_COIN. tosses 1..3 (default 1); heads_min 1..tosses (default 1: one head is enough). A
    heads_min is only written with tosses above 1, so a single toss keeps its row."""
    tosses = step.get("tosses", 1)
    lo, hi = COIN_TOSSES_RANGE
    if isinstance(tosses, bool) or not isinstance(tosses, int) or not lo <= tosses <= hi:
        raise SystemExit(f"{where}: tosses must be an integer {lo}..{hi}, got {tosses!r}")
    heads_min = step.get("heads_min", 1)
    if isinstance(heads_min, bool) or not isinstance(heads_min, int) or not 1 <= heads_min <= tosses:
        raise SystemExit(f"{where}: heads_min must be an integer 1..tosses ({tosses}), got {heads_min!r}")
    if tosses == 1 and "heads_min" in step:
        raise SystemExit(f"{where}: heads_min needs tosses above 1")
    return tosses, heads_min


def _coin_branch_counts(step: dict, where: str) -> tuple[int, int]:
    """(heads, tails) of an SK_COIN: the keys are heads (default 1) and tails (default 0), integers in their ranges. DT4: tosses
    and heads_min (see _coin_tosses) are the other keys."""
    unknown = set(step) - {"op", "heads", "tails", "tosses", "heads_min"}
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (SK_COIN takes heads and tails only; tosses and heads_min are the multi-toss keys)")
    counts = []
    for name, default, (lo, hi) in (("heads", 1, COIN_HEADS_RANGE), ("tails", 0, COIN_TAILS_RANGE)):
        val = step.get(name, default)
        if isinstance(val, bool) or not isinstance(val, int) or not lo <= val <= hi:
            raise SystemExit(f"{where}: {name} must be an integer {lo}..{hi}, got {val!r}")
        counts.append(val)
    return counts[0], counts[1]


def _coin_args(step: dict, where: str) -> tuple[str, str, str, str, str]:
    """SK_COIN encoding: a0 = tails count (0 today), a1 = heads count - 1 (0 today), so the default row is unchanged. DT4: with
    tosses above 1, a2 = heads_min and s0 = tosses (the runner tosses that many and takes heads at heads_min or more)."""
    heads, tails = _coin_branch_counts(step, where)
    tosses, heads_min = _coin_tosses(step, where)
    if tosses == 1:
        return str(tails), str(heads - 1), "0", "0", "0"
    return str(tails), str(heads - 1), str(heads_min), str(tosses), "0"


CHOICE_FIRST_RANGE = (1, 4)  # SK_CHOICE "first": steps of branch 1
CHOICE_SECOND_RANGE = (1, 4)  # SK_CHOICE "second": steps of branch 2
CHOICE_AI_BRANCHES = (1, 2)  # SK_CHOICE "ai_branch": the branch the AI takes


def _choice_branch_counts(step: dict, where: str) -> tuple[int, int, int]:
    """(first, second, ai_branch) of an SK_CHOICE: first and second default to 1; ai_branch is required (1 or 2)."""
    unknown = set(step) - {"op", "first", "second", "ai_branch"}
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)} (SK_CHOICE takes first, second and ai_branch only)")
    counts = []
    for name, default, (lo, hi) in (("first", 1, CHOICE_FIRST_RANGE), ("second", 1, CHOICE_SECOND_RANGE)):
        val = step.get(name, default)
        if isinstance(val, bool) or not isinstance(val, int) or not lo <= val <= hi:
            raise SystemExit(f"{where}: {name} must be an integer {lo}..{hi}, got {val!r}")
        counts.append(val)
    ai = step.get("ai_branch")
    if isinstance(ai, bool) or not isinstance(ai, int) or ai not in CHOICE_AI_BRANCHES:
        raise SystemExit(f"{where}: SK_CHOICE needs ai_branch 1 or 2 (the branch the AI takes), got {ai!r}")
    return counts[0], counts[1], ai


def _choice_args(step: dict, where: str) -> tuple[str, str, str, str, str]:
    """SK_CHOICE encoding: a0 = second branch count, a1 = first branch count - 1, a2 = the AI's branch (1 or 2)."""
    first, second, ai = _choice_branch_counts(step, where)
    return str(second), str(first - 1), str(ai), "0", "0"


# The ops whose two branches follow them in the entry (heads / tails for SK_COIN, first / second for SK_CHOICE).
BRANCH_OPS = ("SK_COIN", "SK_CHOICE")


def _check_coin_branches(steps: list[dict], where: str) -> None:
    """Each SK_COIN (or SK_CHOICE) needs its two branches' steps after it, none of them a coin, a choice, a SK_DESTROY_SELF
    or END. The branches are the steps after the op in order: the first branch, then the second. Steps after both are not
    checked here."""
    for idx, st in enumerate(steps):
        op = st.get("op")
        if op not in BRANCH_OPS:
            continue
        if op == "SK_COIN":
            heads, tails = _coin_branch_counts(st, where)
            needs = f"needs {heads + tails} step(s) after it (heads {heads}, tails {tails})"
            names = ("heads", "tails")
        else:
            heads, tails, _ = _choice_branch_counts(st, where)
            needs = f"needs {heads + tails} step(s) after it (first {heads}, second {tails})"
            names = ("first", "second")
        branch = steps[idx + 1: idx + 1 + heads + tails]
        if len(branch) < heads + tails:
            raise SystemExit(f"{where}: {op} {needs}; the entry has {len(steps) - idx - 1} after it")
        where_in = f"a {names[0]} or {names[1]} branch" if op == "SK_CHOICE" else "a heads or tails branch"
        for b in branch:
            if b.get("op") in BRANCH_OPS:
                raise SystemExit(f"{where}: {b.get('op')} cannot be inside {where_in}")
            if b.get("op") == "SK_DESTROY_SELF":
                raise SystemExit(f"{where}: SK_DESTROY_SELF cannot be inside {where_in} (it ends the entry)")
            if b.get("op") == "END":
                raise SystemExit(f"{where}: END cannot be inside {where_in}")


SKIP_DRAW_COUNT_MAX = 3

# SK_TAKE_CONTROL "until": s0 (effect_skeleton.h EFFECT_TAKE_*). SK_SWAP_CONTROL "mine": s0 (EFFECT_SWAP_*).
TAKE_UNTIL_ENUM = {"PERMANENT": "EFFECT_TAKE_PERMANENT", "END_OF_TURN": "EFFECT_TAKE_END_OF_TURN"}
SWAP_MINE_ENUM = {"SELF": "EFFECT_SWAP_SELF", "PICK": "EFFECT_SWAP_PICK"}


def _take_control_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_TAKE_CONTROL: a0 = EFFECT_WHO_OPP (the only side), a1 = EFFECT_STEP_PICK or 0, a2 = count (1 or EFFECT_COUNT_ALL), s0 =
    the until value, filter index. A PERMANENT entry would take on every scan, so it is refused."""
    where = f"scripts ({card_id}) SK_TAKE_CONTROL"
    spec = SKELETON_SPECS["SK_TAKE_CONTROL"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if trigger == "PERMANENT":
        raise SystemExit(f"{where}: not allowed in a PERMANENT entry (it would take control on every scan)")
    who = step.get("who", "OPP")
    if who != "OPP":
        raise SystemExit(f"{where}: who {who!r} is not OPP (the monsters taken are the other duelist's)")
    count = step.get("count", 1)
    if count == "ALL":
        a2 = COUNT_ALL
    elif type(count) is int and count == 1:
        a2 = "1"
    else:
        raise SystemExit(f"{where}: count must be 1 or ALL, got {count!r}")
    pick = step.get("pick", False)
    if not isinstance(pick, bool):
        raise SystemExit(f"{where}: pick must be true or false")
    if pick and count != 1:
        raise SystemExit(f"{where}: pick needs count 1")
    until = step.get("until", "PERMANENT")
    if until not in TAKE_UNTIL_ENUM:
        raise SystemExit(f"{where}: until {until!r} is not one of {sorted(TAKE_UNTIL_ENUM)}")
    # PG25 "direct_attack": the taken monster may attack the opponent directly this turn (Jowls of Dark Demise). END_OF_TURN only:
    # the flag is set on the taken monster and cleared when it goes back (effect_skeleton_control.c).
    s0 = TAKE_UNTIL_ENUM[until]
    if "direct_attack" in step:
        if step["direct_attack"] is not True:
            raise SystemExit(f"{where}: direct_attack must be true, got {step['direct_attack']!r}")
        if until != "END_OF_TURN":
            raise SystemExit(f"{where}: direct_attack needs until END_OF_TURN, got {until!r}")
        s0 = f"{s0} | EFFECT_TAKE_DIRECT_ATTACK"
    filter_index = str(filters.index_for(step["filter"], card_id)) if "filter" in step else "0"
    return WHO_ENUM["OPP"], "EFFECT_STEP_PICK" if pick else "0", a2, s0, filter_index


def _pg25_filter_context(step: dict, op: str, card_id: str, where: str) -> None:
    """PG25: the filter keys that only make sense in one op. level_rel_last reads LAST CARD, so it is a Special Summon from the Deck
    (its tribute comes first, see _pg25_entry_order). deck_level_rel is a tribute candidate's check (SK_TRIBUTE only)."""
    filt = step.get("filter")
    if not isinstance(filt, dict):
        return
    if "level_rel_last" in filt and not (op == "SK_SPECIAL_SUMMON" and step.get("from") in ("DECK", "EXTRA_DECK")):
        raise SystemExit(f"{where}: level_rel_last is only for SK_SPECIAL_SUMMON from DECK or EXTRA_DECK (it reads the LAST CARD tributed before it)")
    if "deck_level_rel" in filt and op != "SK_TRIBUTE":
        raise SystemExit(f"{where}: deck_level_rel is only for SK_TRIBUTE (a tribute candidate needs a summon target in the Deck)")
    if "extra_level_rel" in filt and op != "SK_TRIBUTE":
        raise SystemExit(f"{where}: extra_level_rel is only for SK_TRIBUTE (a tribute candidate needs a summon target in the Extra Deck)")


# PG44 (Pandemonium, Double Spell): the ACTIVATE SPELL steps. SK_COPY_SPELL_FROM_OPP_GY copies only after the Double Spell's own discard.
PG44_ACTIVATE_SPELL_OPS = ("SK_REVERT_FIELD", "SK_COPY_SPELL_FROM_OPP_GY")
PG44_SENT_ANY_KIND = "SPELL"


def _pg44_entry_checks(s: dict, trigger: str, steps: list, where: str) -> None:
    """PG44: SK_REVERT_FIELD and SK_COPY_SPELL_FROM_OPP_GY need an ACTIVATE entry of a Spell. SK_COPY needs a picked SK_DISCARD of one
    card before it (the Double Spell's discard, the cost of its copy). ON_ANY_SENT_TO_GY is a Field Spell row (kind SPELL)."""
    if trigger == "ON_ANY_SENT_TO_GY" and s.get("kind") != PG44_SENT_ANY_KIND:
        raise SystemExit(f"{where}: ON_ANY_SENT_TO_GY needs kind SPELL (a Field Spell), got {s.get('kind')!r}")
    for index, st in enumerate(steps):
        op = st.get("op")
        if op in PG44_ACTIVATE_SPELL_OPS and (trigger != "ACTIVATE" or s.get("kind") != "SPELL"):
            raise SystemExit(f"{where}: {op} needs an ACTIVATE SPELL entry, got {trigger} on {s.get('kind')!r}")
        if op == "SK_COPY_SPELL_FROM_OPP_GY":
            if not any(p.get("op") == "SK_DISCARD" and p.get("count") == 1 and p.get("pick") is True for p in steps[:index]):
                raise SystemExit(f"{where}: SK_COPY_SPELL_FROM_OPP_GY needs a picked SK_DISCARD (count 1) before it")


def _pg37_entry_order(steps: list, where: str) -> None:
    """PG37: an atk_le_last destroy needs an SK_DISCARD before it (the card that sets LAST CARD)."""
    for index, st in enumerate(steps):
        filt = st.get("filter")
        if st.get("op") == "SK_DESTROY" and isinstance(filt, dict) and "atk_le_last" in filt:
            if not any(prev.get("op") == "SK_DISCARD" for prev in steps[:index]):
                raise SystemExit(f"{where}: an atk_le_last destroy needs an SK_DISCARD before it")


def _pg37_filter_context(step: dict, op: str, card_id: str, where: str) -> None:
    """PG37: atk_le_last reads LAST CARD, so it is an SK_DESTROY filter (the monster the discard sent is LAST CARD)."""
    filt = step.get("filter")
    if isinstance(filt, dict) and "atk_le_last" in filt and op != "SK_DESTROY":
        raise SystemExit(f"{where}: atk_le_last is only for SK_DESTROY (it reads the LAST CARD sent before it)")


def _distinct_count_check(step: dict, card_id: str, where: str) -> None:
    """INF17 (Cocoon Party): SK_SPECIAL_SUMMON "count": "DISTINCT_NAMES_IN_GY" is an automatic summon from your Deck of the cards
    the count filter does not limit: one per distinct name of the count_filter monsters in your Graveyard (the summon filter is
    the step's filter). No pick, no who BOTH, no event or remembered source; the count filter must be a monster filter."""
    cf = step.get("count_filter")
    if not isinstance(cf, dict) or not cf or cf.get("card_kind") != "MONSTER":
        raise SystemExit(f"{where}: count {DISTINCT_COUNT} needs count_filter, a dict with card_kind MONSTER")
    if step.get("from") != "DECK" or step.get("who", "SELF") != "SELF":
        raise SystemExit(f"{where}: count {DISTINCT_COUNT} needs from DECK and who SELF")
    if step.get("pick") or step.get("event_card") or step.get("remembered") or "filter" not in step:
        raise SystemExit(f"{where}: count {DISTINCT_COUNT} takes no pick, event_card or remembered, and needs a summon filter")


def _inf17_filter_context(step: dict, op: str, card_id: str, where: str) -> None:
    """INF17: atk_lt_source compares with the source card's final ATK, so it is an SK_DESTROY filter only."""
    filt = step.get("filter")
    if isinstance(filt, dict) and "atk_lt_source" in filt and op != "SK_DESTROY":
        raise SystemExit(f"{where}: atk_lt_source is only for SK_DESTROY (it reads the source card's final ATK)")


def _last_target_destroy_args(step: dict, card_id: str) -> tuple[str, str, str, str, str]:
    """DT4 (Blowback Dragon, "destroy that target"): SK_DESTROY "target": "LAST_CARD" destroys the card the SK_SELECT before it
    recorded, if it still stands in its zone (DestroyLastCardTarget). It takes no other key: a0, a1 and a2 are 0 and s0 is
    EFFECT_STEP_LAST_TARGET."""
    where = f"scripts ({card_id}) SK_DESTROY"
    if step["target"] != LAST_CARD_TARGET:
        raise SystemExit(f"{where}: target {step['target']!r} is not {LAST_CARD_TARGET} (SK_DESTROY takes {LAST_CARD_TARGET} only)")
    extra = set(step) - {"op", "target"}
    if extra:
        raise SystemExit(f"{where}: target {LAST_CARD_TARGET} takes no keys but target, got {sorted(extra)}")
    return "0", "0", "0", "EFFECT_STEP_LAST_TARGET", "0"


def _last_target_destroy_order(steps: list, where: str) -> None:
    """DT4: an SK_DESTROY with target LAST_CARD follows an SK_SELECT in the same entry (the card the select recorded)."""
    for index, st in enumerate(steps):
        if st.get("op") == "SK_DESTROY" and st.get("target") == LAST_CARD_TARGET:
            if not any(prev.get("op") == "SK_SELECT" for prev in steps[:index]):
                raise SystemExit(f"{where}: SK_DESTROY target {LAST_CARD_TARGET} needs an SK_SELECT before it (the card it destroys)")


def _filter_count_check(step: dict, card_id: str, where: str) -> None:
    """DT4 (R - Righteous Justice): count FILTER_COUNT is a pick of SK_DESTROY (one pick per counted card), with a count_filter of
    face-up or any monsters of the controller (card_kind MONSTER). It takes no count ALL, no all and no event."""
    if step.get("pick") is not True:
        raise SystemExit(f"{where}: count {FILTER_COUNT} needs pick true (one pick per counted card)")
    cf = step.get("count_filter")
    if not isinstance(cf, dict) or cf.get("card_kind") != "MONSTER":
        raise SystemExit(f"{where}: count {FILTER_COUNT} needs count_filter, a dict with card_kind MONSTER (the controller's monsters)")
    if step.get("zone") not in ("SPELL_TRAP", "FIELD"):
        raise SystemExit(f"{where}: count {FILTER_COUNT} needs zone SPELL_TRAP or FIELD (the cards destroyed)")
    if "filter" not in step:
        raise SystemExit(f"{where}: count {FILTER_COUNT} needs a filter (the cards destroyed)")


def _pg25_entry_order(steps: list, where: str) -> None:
    """PG25: the step order a LAST CARD step needs. A level_rel_last summon follows the SK_TRIBUTE that sets its LAST CARD; a
    bind with target LAST_CARD follows a Special Summon that sets it."""
    for index, st in enumerate(steps):
        if st.get("op") == "SK_SPECIAL_SUMMON" and isinstance(st.get("filter"), dict) and "level_rel_last" in st["filter"]:
            if index == 0 or steps[index - 1].get("op") != "SK_TRIBUTE":
                raise SystemExit(f"{where}: a level_rel_last summon needs the SK_TRIBUTE right before it")
        if st.get("op") == "SK_BIND" and st.get("target") == LAST_CARD_TARGET:
            if not any(prev.get("op") == "SK_SPECIAL_SUMMON" for prev in steps[:index]):
                raise SystemExit(f"{where}: SK_BIND target {LAST_CARD_TARGET} needs an SK_SPECIAL_SUMMON before it")


def _excavate_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """PG25 SK_EXCAVATE_UNTIL: a0 = EFFECT_WHO_SELF (the controller's Deck; who may only be SELF), a1 = EFFECT_EXCAVATE_HAND or
    EFFECT_EXCAVATE_SUMMON ("dest"), a2 = 0, s0 = 0, filter index (required: the match)."""
    where = f"scripts ({card_id}) SK_EXCAVATE_UNTIL"
    spec = SKELETON_SPECS["SK_EXCAVATE_UNTIL"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if step.get("who", "SELF") != "SELF":
        raise SystemExit(f"{where}: who {step.get('who')!r} is not SELF (the controller's Deck)")
    dest = {"HAND": "EFFECT_EXCAVATE_HAND", "SUMMON": "EFFECT_EXCAVATE_SUMMON",
            "SUMMON_UNLESS_DECLARED": "EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED"}.get(step["dest"])
    if dest is None:
        raise SystemExit(f"{where}: dest {step['dest']!r} is not HAND, SUMMON or SUMMON_UNLESS_DECLARED")
    return "EFFECT_WHO_SELF", dest, "0", "0", str(filters.index_for(step["filter"], card_id))


def _swap_control_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_SWAP_CONTROL: a0 = EFFECT_WHO_OPP, a1 = EFFECT_STEP_PICK or 0 (the opponent's monster), a2 = 0, s0 = mine (SELF or
    PICK), filter index on the opponent's monster. mine PICK needs pick: the human picks the controller's monster first."""
    where = f"scripts ({card_id}) SK_SWAP_CONTROL"
    spec = SKELETON_SPECS["SK_SWAP_CONTROL"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if trigger == "PERMANENT":
        raise SystemExit(f"{where}: not allowed in a PERMANENT entry (it would swap on every scan)")
    if "mine" not in step:
        raise SystemExit(f"{where}: missing keys ['mine']")
    mine = step["mine"]
    if mine not in SWAP_MINE_ENUM:
        raise SystemExit(f"{where}: mine {mine!r} is not SELF or PICK")
    pick = step.get("pick", False)
    if not isinstance(pick, bool):
        raise SystemExit(f"{where}: pick must be true or false")
    if mine == "PICK" and not pick:
        raise SystemExit(f"{where}: mine PICK needs pick true (the human picks the monster of the controller)")
    filter_index = str(filters.index_for(step["filter"], card_id)) if "filter" in step else "0"
    return WHO_ENUM["OPP"], "EFFECT_STEP_PICK" if pick else "0", "0", SWAP_MINE_ENUM[mine], filter_index


def _skip_draw_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """SK_SKIP_DRAW_PHASE: a0 = who (SELF or OPP, the duelist whose Draw Phases are skipped), a2 = count (1..3, default 1).
    The step has no target, so it has no filter and no pick."""
    where = f"scripts ({card_id}) SK_SKIP_DRAW_PHASE"
    if trigger == "PERMANENT":
        raise SystemExit(f"{where}: not allowed in a PERMANENT entry (it would skip on every scan)")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SKIP_DRAW_PHASE"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if "who" not in step:
        raise SystemExit(f"{where}: missing keys ['who']")
    if step["who"] not in ("SELF", "OPP"):
        raise SystemExit(f"{where}: who {step['who']!r} is not SELF or OPP (a skip is for one duelist)")
    count = _int_in(step.get("count", 1), 1, SKIP_DRAW_COUNT_MAX, "count", where)
    return _enum_value(WHO_ENUM, step["who"], "who", where), "0", str(count), "0", "0"


# SK_STAT_DELTA (layout in effect_skeleton.h): stat, mode and per are names here; the numbers are the C flags.
STAT_DELTA_STAT = {"ATK": "EFFECT_STAT_DELTA_ATK", "DEF": "EFFECT_STAT_DELTA_DEF", "BOTH": "EFFECT_STAT_DELTA_BOTH"}
# B2 (Aromage Bergamot): UNTIL_OPP_TURN_END is a one-shot on this card, ended at the End Phase of the controller's opponent
# (the first one at or after the change). Only this_card, only an ON_LP_GAIN entry (see _stat_delta_args).
STAT_DELTA_MODES = ("SCAN", "LASTING", "UNTIL_EOT", "UNTIL_OPP_TURN_END")
STAT_DELTA_WHO = ("SELF", "OPP", "BOTH")
# INF6: BANISHED = the removed-from-play lists (Golden Homunculus, Helios).
STAT_DELTA_PER_ZONES = ("MONSTERS", "SPELL_TRAP", "FIELD", "HAND", "GRAVEYARD", "BANISHED")
STAT_DELTA_AMOUNT_MAX = 5000


def _stat_delta_args(step: dict, card_id: str, filters: FilterTable,
                     trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """(a0, a1, a2, s0, filter index) of SK_STAT_DELTA. The mode is checked against the entry: SCAN only in a PERMANENT entry
    (re-applied by every scan), LASTING only in any other (a one-shot). per is SCAN only."""
    where = f"scripts ({card_id}) SK_STAT_DELTA"
    spec = SKELETON_SPECS["SK_STAT_DELTA"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if ("amount" in step) == ("set_to" in step):
        raise SystemExit(f"{where}: needs exactly one of amount and set_to")

    stat = step["stat"]
    if stat not in STAT_DELTA_STAT:
        raise SystemExit(f"{where}: stat must be one of {sorted(STAT_DELTA_STAT)}, got {stat!r}")
    hand_count = False
    if isinstance(step.get("set_to"), dict):
        # PG37 (Maju Garzett): ATK becomes the printed ATK sum of the monsters the Tribute Summon paid (the tribute record). A LASTING
        # change of this card on its ON_SUMMON row (summon_mode TRIBUTE), so it holds while the monster is face-up.
        if step["set_to"] != {"from": "TRIBUTED_ORIGINAL_ATK_SUM"}:
            raise SystemExit(f"{where}: set_to object must be {{\"from\": \"TRIBUTED_ORIGINAL_ATK_SUM\"}}, got {step['set_to']!r}")
        if stat != "ATK" or step.get("mode") != "LASTING" or trigger != "ON_SUMMON" or step.get("this_card") is not True:
            raise SystemExit(f"{where}: the tribute ATK sum needs stat ATK, mode LASTING, this_card true, on an ON_SUMMON entry")
        if {"who", "filter", "per", "per_level", "equipped"} & set(step):
            raise SystemExit(f"{where}: the tribute ATK sum takes no who, filter, per, per_level or equipped")
        return (WHO_ENUM["SELF"], f"{STAT_DELTA_STAT[stat]} | EFFECT_STAT_DELTA_LASTING | EFFECT_STAT_DELTA_THIS_CARD",
                "EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_TRIBUTE_SUM", "1", "0")
    if isinstance(step.get("amount"), dict) and step["amount"].get("from") == LP_DIFF_FROM:
        return _stat_delta_lp_diff_args(step, card_id, filters, trigger)
    if isinstance(step.get("amount"), dict) and step["amount"].get("from") == STAT_DELTA_LAST_CARD_FROM:
        return _stat_delta_last_card_args(step, card_id, filters, trigger)
    if isinstance(step.get("amount"), dict) and step["amount"].get("from") == STAT_DELTA_HALF_CURRENT_FROM:
        return _stat_delta_half_current_args(step, card_id, filters, trigger)
    die_amount = False
    prior_amount = False
    pick = step.get("pick", False)
    if not isinstance(pick, bool):
        raise SystemExit(f"{where}: pick must be true or false")
    if pick and step.get("mode") not in ("LASTING", "UNTIL_EOT"):
        raise SystemExit(f"{where}: pick is only for mode LASTING or UNTIL_EOT (a one-shot change on the chosen monster)")
    if pick and step.get("this_card", False):
        raise SystemExit(f"{where}: pick and this_card are exclusive")
    if pick and {"per", "per_level", "equipped"} & set(step):
        raise SystemExit(f"{where}: pick takes no per, per_level or equipped")
    if pick and "amount" in step and isinstance(step["amount"], dict) and step["amount"].get("from") != HAND_COUNT_FROM:
        raise SystemExit(f"{where}: pick takes a number amount (no DIE or PRIOR amount)")
    any_face = step.get("any_face", False)
    if not isinstance(any_face, bool):
        raise SystemExit(f"{where}: any_face must be true or false")
    if any_face and not pick:
        raise SystemExit(f"{where}: any_face is only for a pick (the candidates of pick need not be face-up)")
    if pick and stat != "ATK" and "set_to" in step:
        raise SystemExit(f"{where}: set_to 0 with pick is for stat ATK")
    if pick and "set_to" in step and type(step["set_to"]) is int and step["set_to"] != 0:
        # INF9 (Cybernetic Magician): the chosen face-up monster's ATK becomes set_to N until the End Phase (mode UNTIL_EOT,
        # one-shot, ATK only). The runtime applies N minus its final ATK (StatDeltaOp, the pick branch); the AI takes the highest
        # final ATK of both sides (StatDeltaSetToAiPick, the legacy AiPickTarget).
        if not 1 <= step["set_to"] <= STAT_DELTA_AMOUNT_MAX or stat != "ATK" or step.get("mode") != "UNTIL_EOT":
            raise SystemExit(f"{where}: set_to with pick needs stat ATK, mode UNTIL_EOT, and set_to 1..{STAT_DELTA_AMOUNT_MAX}")
        if {"per", "per_level", "equipped", "this_card"} & set(step):
            raise SystemExit(f"{where}: set_to with pick takes no per, per_level, equipped or this_card")
        who = step.get("who", "SELF")
        if who not in STAT_DELTA_WHO:
            raise SystemExit(f"{where}: who must be one of {list(STAT_DELTA_WHO)}, got {who!r}")
        filter_index = str(filters.index_for(step["filter"], card_id)) if "filter" in step else "0"
        return (WHO_ENUM[who], f"{STAT_DELTA_STAT[stat]} | EFFECT_STAT_DELTA_UNTIL_EOT",
                "EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_PICK", str(step["set_to"]), filter_index)
    if "set_to" in step and type(step["set_to"]) is int and step["set_to"] == 0:
        # B1 (Reptilianne Medusa): the chosen monster's ATK becomes 0 (a one-shot change of minus its current final ATK).
        if not pick or stat != "ATK" or step.get("mode") not in ("LASTING", "UNTIL_EOT"):
            raise SystemExit(f"{where}: set_to 0 needs stat ATK, mode LASTING or UNTIL_EOT, and pick true")
        if {"per", "per_level", "equipped", "this_card"} & set(step):
            raise SystemExit(f"{where}: set_to 0 takes no per, per_level, equipped or this_card")
        who = step.get("who", "SELF")
        if who not in STAT_DELTA_WHO:
            raise SystemExit(f"{where}: who must be one of {list(STAT_DELTA_WHO)}, got {who!r}")
        mode_c = "EFFECT_STAT_DELTA_LASTING" if step["mode"] == "LASTING" else "EFFECT_STAT_DELTA_UNTIL_EOT"
        filter_index = str(filters.index_for(step["filter"], card_id)) if "filter" in step else "0"
        return (WHO_ENUM[who], f"{STAT_DELTA_STAT[stat]} | {mode_c}", "EFFECT_STAT_DELTA_TO_ZERO | EFFECT_STAT_DELTA_PICK",
                "1", filter_index)
    if "set_to" in step:
        # PG24 (Arsenal Bug): the monster's ATK / DEF become set_to. The runtime turns it into the change from the card's
        # printed ATK / DEF (effect_skeleton_ops.c StatDeltaSetTo); SCAN on the source monster only.
        if step["set_to"] is True or step["set_to"] is False or not isinstance(step["set_to"], int) \
                or not 1 <= step["set_to"] <= STAT_DELTA_AMOUNT_MAX:
            raise SystemExit(f"{where}: set_to must be an integer 1..{STAT_DELTA_AMOUNT_MAX}, got {step['set_to']!r}")
        if step.get("mode") != "SCAN" or trigger != "PERMANENT" or step.get("this_card") is not True:
            raise SystemExit(f"{where}: set_to needs mode SCAN in a PERMANENT entry with this_card true")
        if "per" in step or step.get("per_level") or step.get("equipped"):
            raise SystemExit(f"{where}: set_to takes no per, per_level or equipped")
        amount = step["set_to"]
    else:
        amount = step["amount"]
        # PG42 (Guardian Eatos): "amount": {"from": "PRIOR", "mul": N} is the cards the run's latest card-acting step moved, times N.
        prior_amount = isinstance(amount, dict) and amount.get("from") == PRIOR_STAT_FROM
        hand_count = isinstance(amount, dict) and amount.get("from") == HAND_COUNT_FROM
        die_amount = isinstance(amount, dict) and not prior_amount and not hand_count
        if die_amount:
            amount = _die_amount(amount, where)
        elif prior_amount:
            amount = _prior_stat_amount(amount, where)
        elif hand_count:
            amount = _hand_count_amount(amount, where)
        elif amount == 0:
            raise SystemExit(f"{where}: amount must be non-zero")
        else:
            amount = _int_in(amount, -STAT_DELTA_AMOUNT_MAX, STAT_DELTA_AMOUNT_MAX, "amount", where)
    mode = step["mode"]
    if mode not in STAT_DELTA_MODES:
        raise SystemExit(f"{where}: mode must be one of {list(STAT_DELTA_MODES)}, got {mode!r}")
    if prior_amount:
        if mode == "SCAN":
            raise SystemExit(f"{where}: amount PRIOR is not for mode SCAN (a scan re-applies every turn, with no moves)")
        if "per" in step or step.get("per_level") or step.get("equipped"):
            raise SystemExit(f"{where}: amount PRIOR takes no per, per_level or equipped")
    if die_amount:
        # PG21: a die amount is a one-shot change (the roll is the run's), never a permanent scan.
        if mode == "SCAN":
            raise SystemExit(f"{where}: amount DIE is not for mode SCAN (a scan re-applies every turn, with no roll)")
        if "per" in step or step.get("per_level") or step.get("equipped"):
            raise SystemExit(f"{where}: amount DIE takes no per, per_level or equipped")
    if hand_count:
        # INF13: only a pick, one-shot UNTIL_EOT change, with no PER, THIS_CARD, EQUIPPED, PER_LEVEL or set_to.
        if not pick or mode != "UNTIL_EOT":
            raise SystemExit(f"{where}: amount HAND_COUNT needs pick true and mode UNTIL_EOT")
        if {"per", "per_level", "equipped", "this_card", "set_to"} & set(step):
            raise SystemExit(f"{where}: amount HAND_COUNT takes no per, per_level, equipped, this_card or set_to")
    if any_face and not pick:
        raise SystemExit(f"{where}: any_face is only for a pick")
    if mode == "SCAN" and trigger != "PERMANENT":
        raise SystemExit(f"{where}: mode SCAN is only valid in a PERMANENT entry (it is re-applied by every scan); "
                         f"use LASTING or UNTIL_EOT here")
    if mode == "UNTIL_OPP_TURN_END":
        if trigger != "ON_LP_GAIN" or step.get("this_card") is not True:
            raise SystemExit(f"{where}: mode UNTIL_OPP_TURN_END needs this_card true in an ON_LP_GAIN entry")
        if {"who", "filter", "per", "per_level", "equipped", "set_to", "pick"} & set(step):
            raise SystemExit(f"{where}: mode UNTIL_OPP_TURN_END takes no who, filter, per, per_level, equipped, set_to or pick")
        if prior_amount or die_amount:
            raise SystemExit(f"{where}: mode UNTIL_OPP_TURN_END takes a plain amount")
    if mode in ("LASTING", "UNTIL_EOT", "UNTIL_OPP_TURN_END") and trigger == "PERMANENT":
        raise SystemExit(f"{where}: mode {mode} is not valid in a PERMANENT entry (it would apply on every scan); "
                         f"use SCAN here")
    this_card = step.get("this_card", False)
    if not isinstance(this_card, bool):
        raise SystemExit(f"{where}: this_card must be true or false")
    equipped = step.get("equipped", False)
    if not isinstance(equipped, bool):
        raise SystemExit(f"{where}: equipped must be true or false")
    per_level = step.get("per_level", False)
    if not isinstance(per_level, bool):
        raise SystemExit(f"{where}: per_level must be true or false")
    if this_card and ("who" in step or "filter" in step):
        raise SystemExit(f"{where}: this_card takes no who or filter (it changes the source monster only)")
    if equipped and this_card:
        raise SystemExit(f"{where}: equipped and this_card are exclusive (one is the linked monster, one the source)")
    if equipped and ("who" in step or "filter" in step):
        raise SystemExit(f"{where}: equipped takes no who or filter (the target is the linked monster)")
    if equipped and mode != "SCAN":
        raise SystemExit(f"{where}: equipped is only for mode SCAN (the link is read by every permanent scan)")
    if per_level and mode != "SCAN":
        raise SystemExit(f"{where}: per_level is only for mode SCAN")
    if per_level and ("per" in step or this_card):
        raise SystemExit(f"{where}: per_level is exclusive with per and this_card")
    who = step.get("who", "SELF")
    if not this_card and not equipped and who not in STAT_DELTA_WHO:
        raise SystemExit(f"{where}: who must be one of {list(STAT_DELTA_WHO)}, got {who!r}")

    a1_parts = [STAT_DELTA_STAT[stat]]
    if mode == "LASTING":
        a1_parts.append("EFFECT_STAT_DELTA_LASTING")
    if mode == "UNTIL_EOT":
        a1_parts.append("EFFECT_STAT_DELTA_UNTIL_EOT")
    if this_card:
        a1_parts.append("EFFECT_STAT_DELTA_THIS_CARD")
    if per_level:
        a1_parts.append("EFFECT_STAT_DELTA_PER_LEVEL")
    if equipped:
        a1_parts.append("EFFECT_STAT_DELTA_EQUIPPED")
    a2 = STAT_DELTA_DIE_C if die_amount else (STAT_DELTA_PRIOR_C if prior_amount else (HAND_COUNT_C if hand_count else "0"))
    if "set_to" in step:
        a2 = "EFFECT_STAT_DELTA_SET_TO"
    if mode == "UNTIL_OPP_TURN_END":
        a2 = "EFFECT_STAT_DELTA_UNTIL_OPP_END"
    if "per" in step:
        if mode != "SCAN":
            raise SystemExit(f"{where}: per is only for mode SCAN")
        per = step["per"]
        if not isinstance(per, dict) or not {"who", "zone"} <= set(per) <= {"who", "zone", "face_up_only", "filter", "exclude_self"}:
            raise SystemExit(f"{where}: per must be an object with who and zone (face_up_only, filter, exclude_self optional)")
        if per["who"] not in STAT_DELTA_WHO:
            raise SystemExit(f"{where}: per who must be one of {list(STAT_DELTA_WHO)}, got {per['who']!r}")
        if per["zone"] not in STAT_DELTA_PER_ZONES:
            raise SystemExit(f"{where}: per zone must be one of {list(STAT_DELTA_PER_ZONES)}, got {per['zone']!r}")
        face_up = per.get("face_up_only", False)
        if not isinstance(face_up, bool):
            raise SystemExit(f"{where}: per face_up_only must be true or false")
        a1_parts.append("EFFECT_STAT_DELTA_PER")
        a2 = (f"({WHO_ENUM[per['who']]} | ({ZONE_ENUM[per['zone']]} << EFFECT_STAT_DELTA_PER_ZONE_SHIFT))")
        if face_up:
            a2 += " | EFFECT_STAT_DELTA_PER_FACE_UP"
    if pick:
        if mode == "SCAN" or this_card or equipped:
            raise SystemExit(f"{where}: pick is for one-shot modes on a chosen monster (not SCAN, this_card or equipped)")
        if "set_to" in step or "per" in step:
            raise SystemExit(f"{where}: pick with set_to or per is not supported")
        # INF13: PICK | PICK_ANY_FACE (0x08) | AMOUNT_HAND_COUNT (0x20) are the pick's own bits (no PER).
        pick_bits = ["EFFECT_STAT_DELTA_PICK"]
        if any_face:
            pick_bits.append(PICK_ANY_FACE_C)
        if hand_count:
            pick_bits.append(HAND_COUNT_C)
        a2 = " | ".join(pick_bits)
    a0 = WHO_ENUM[who] if not this_card and not equipped else WHO_ENUM["SELF"]
    filter_index = "0"
    if "filter" in step and not this_card:
        filter_index = str(filters.index_for(step["filter"], card_id))
    return a0, " | ".join(a1_parts), a2, str(amount), filter_index


# B3 (Air Neos): "amount": {"from": "LP_DIFF"} is the Life Point gap while the source's controller is lower (the scan row's
# "while": {"lp_lower": true}): the opponent's LP minus its own, read by StatDeltaTotal (a2 EFFECT_STAT_DELTA_AMOUNT_LP_DIFF).
# A SCAN on the source only, in a PERMANENT entry, ATK only, with no other key but the amount, stat, mode and this_card.
LP_DIFF_FROM = "LP_DIFF"


def _stat_delta_lp_diff_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_STAT_DELTA"
    if step["amount"] != {"from": LP_DIFF_FROM}:
        raise SystemExit(f"{where}: the LP_DIFF amount takes only {{\"from\": \"LP_DIFF\"}}, got {step['amount']!r}")
    if step.get("stat") != "ATK" or step.get("mode") != "SCAN" or trigger != "PERMANENT" or step.get("this_card") is not True:
        raise SystemExit(f"{where}: LP_DIFF needs stat ATK, mode SCAN, this_card true, in a PERMANENT entry")
    if {"who", "filter", "per", "per_level", "equipped", "pick", "set_to"} & set(step):
        raise SystemExit(f"{where}: LP_DIFF takes no who, filter, per, per_level, equipped, pick or set_to")
    return WHO_ENUM["SELF"], "EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_THIS_CARD", "EFFECT_STAT_DELTA_AMOUNT_LP_DIFF", "1", "0"


# DT2 (Terra Firma): "amount": {"from": "LAST_CARD", "stat": "ATK"} is the LAST CARD's final ATK (the Tributed monster, noted by an SK_TRIBUTE
# with note_last). A one-shot change of this card only (mode UNTIL_EOT or LASTING, this_card true). Runtime: StatDeltaTotal, a2 0x01|0x02.
STAT_DELTA_LAST_CARD_FROM = "LAST_CARD"


def _stat_delta_last_card_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_STAT_DELTA"
    amount = step["amount"]
    if set(amount) != {"from", "stat"} or amount["stat"] != "ATK":
        raise SystemExit(f"{where}: the LAST_CARD amount takes only {{\"from\": \"LAST_CARD\", \"stat\": \"ATK\"}}, got {amount!r}")
    if step.get("stat") != "ATK" or step.get("this_card") is not True or trigger == "PERMANENT":
        raise SystemExit(f"{where}: LAST_CARD needs stat ATK, this_card true, in a non-PERMANENT entry")
    if step.get("mode") not in ("UNTIL_EOT", "LASTING"):
        raise SystemExit(f"{where}: LAST_CARD needs mode UNTIL_EOT or LASTING, got {step.get('mode')!r}")
    if {"who", "filter", "per", "per_level", "equipped", "pick", "set_to", "any_face"} & set(step):
        raise SystemExit(f"{where}: LAST_CARD takes no who, filter, per, per_level, equipped, pick, set_to or any_face")
    mode_c = "EFFECT_STAT_DELTA_UNTIL_EOT" if step["mode"] == "UNTIL_EOT" else "EFFECT_STAT_DELTA_LASTING"
    return (WHO_ENUM["SELF"], f"EFFECT_STAT_DELTA_ATK | {mode_c} | EFFECT_STAT_DELTA_THIS_CARD",
            "EFFECT_STAT_DELTA_AMOUNT_LAST_CARD", "1", "0")


# DT2 (Great Tornado): "amount": {"from": "HALF_CURRENT"}: each matched monster loses half its own current ATK (stat ATK) and/or DEF
# (stat BOTH or DEF) on the LASTING store (a monster summoned later is not changed). who and filter, no pick, PER or this_card.
STAT_DELTA_HALF_CURRENT_FROM = "HALF_CURRENT"


def _stat_delta_half_current_args(step: dict, card_id: str, filters: FilterTable, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_STAT_DELTA"
    if step["amount"] != {"from": STAT_DELTA_HALF_CURRENT_FROM}:
        raise SystemExit(f"{where}: the HALF_CURRENT amount takes only {{\"from\": \"HALF_CURRENT\"}}, got {step['amount']!r}")
    if step.get("mode") != "LASTING" or trigger == "PERMANENT" or step.get("stat") not in ("ATK", "DEF", "BOTH"):
        raise SystemExit(f"{where}: HALF_CURRENT needs mode LASTING, a non-PERMANENT entry and stat ATK, DEF or BOTH")
    if {"pick", "per", "per_level", "equipped", "set_to", "this_card", "any_face"} & set(step):
        raise SystemExit(f"{where}: HALF_CURRENT takes no pick, per, per_level, equipped, set_to, this_card or any_face")
    if "filter" not in step or "who" not in step or step["who"] not in STAT_DELTA_WHO:
        raise SystemExit(f"{where}: HALF_CURRENT needs who (one of {list(STAT_DELTA_WHO)}) and a filter")
    filter_index = str(filters.index_for(step["filter"], card_id))
    return (WHO_ENUM[step["who"]], f"{STAT_DELTA_STAT[step['stat']]} | EFFECT_STAT_DELTA_LASTING",
            "EFFECT_STAT_DELTA_AMOUNT_HALF_CURRENT", "1", filter_index)


# INF3: SK_STAT_DELTA "per" with a filter (or exclude_self): the filter of the counted cards, in the step's perFilter (0 = any).
# "exclude_self": true is the filter's own EXCLUDE_SELF (the source is not counted). Returns None when the per has neither.
def _stat_delta_per_filter_index(step: dict, card_id: str, filters: "FilterTable") -> Optional[str]:
    per = step.get("per")
    if not isinstance(per, dict) or ("filter" not in per and "exclude_self" not in per):
        return None
    spec = dict(per.get("filter", {}))
    if "exclude_self" in per:
        if per["exclude_self"] is not True:
            raise SystemExit(f"scripts ({card_id}) SK_STAT_DELTA: per exclude_self must be true")
        spec["exclude_self"] = True
    if not spec:
        return None
    return str(filters.index_for(spec, card_id))


# SK_STAT_COPY (layout in effect_skeleton.h): mode names and their C values.
STAT_COPY_MODES = {
    "SWAP_ORIGINAL_ATK_DEF": "EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_DEF",
    "SWAP_ORIGINAL_ATK_PICKED": "EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_PICKED",
    "HALVE_AND_GIVE": "EFFECT_STAT_COPY_HALVE_AND_GIVE",
    "TO_SELF": "EFFECT_STAT_COPY_TO_SELF",
}
# The side a0 of a mode fixes (the picking modes); SWAP_ORIGINAL_ATK_DEF takes who instead.
STAT_COPY_FIXED_SIDE = {"SWAP_ORIGINAL_ATK_PICKED": "SELF", "HALVE_AND_GIVE": "BOTH", "TO_SELF": "OPP"}
STAT_COPY_ACTIVATE_MODES = frozenset({"SWAP_ORIGINAL_ATK_DEF", "SWAP_ORIGINAL_ATK_PICKED", "HALVE_AND_GIVE"})


def _stat_copy_args(step: dict, card_id: str, filters: FilterTable,
                    trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """(a0, a1, a2, s0, filter index) of SK_STAT_COPY. The modes that swap or halve are ACTIVATE only; TO_SELF is ON_SUMMON
    only (the monster copies on its own Summon). Keys: mode, who (SWAP_ORIGINAL_ATK_DEF only) and filter."""
    where = f"scripts ({card_id}) SK_STAT_COPY"
    spec = SKELETON_SPECS["SK_STAT_COPY"]
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    mode = step["mode"]
    if mode not in STAT_COPY_MODES:
        raise SystemExit(f"{where}: mode must be one of {list(STAT_COPY_MODES)}, got {mode!r}")
    if mode in STAT_COPY_ACTIVATE_MODES and trigger != "ACTIVATE":
        raise SystemExit(f"{where}: mode {mode} is only valid in an ACTIVATE SPELL entry")
    if mode == "TO_SELF" and trigger != "ON_SUMMON":
        raise SystemExit(f"{where}: mode TO_SELF is only valid in an ON_SUMMON entry (the monster copies on its own Summon)")
    if mode == "SWAP_ORIGINAL_ATK_DEF":
        who = step.get("who", "BOTH")
        if who not in STAT_DELTA_WHO:
            raise SystemExit(f"{where}: who must be one of {list(STAT_DELTA_WHO)}, got {who!r}")
        a0 = WHO_ENUM[who]
    else:
        if "who" in step:
            raise SystemExit(f"{where}: mode {mode} takes no who (its side is fixed to {STAT_COPY_FIXED_SIDE[mode]})")
        a0 = WHO_ENUM[STAT_COPY_FIXED_SIDE[mode]]
    filter_index = "0"
    if "filter" in step:
        filter_index = str(filters.index_for(step["filter"], card_id))
    return a0, STAT_COPY_MODES[mode], "0", "0", filter_index


WIN_COUNTDOWN_TURNS_MAX = 255


def _win_countdown_args(step: dict, card_id: str) -> tuple[str, str, str, str, str]:
    """SK_WIN_COUNTDOWN (PG18): a2 = the turns to count (1..255; the activation turn is the 1st). Nothing else is encoded."""
    where = f"scripts ({card_id}) SK_WIN_COUNTDOWN"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_WIN_COUNTDOWN"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    turns = step["turns"]
    if type(turns) is not int or not 1 <= turns <= WIN_COUNTDOWN_TURNS_MAX:
        raise SystemExit(f"{where}: turns must be an integer in 1..{WIN_COUNTDOWN_TURNS_MAX}, got {turns!r}")
    return "0", "0", str(turns), "0", "0"


# PG20 ops: the Dust Tornado Set, the Exchange hand swap and the Painful Choice Deck pick.
PG20_ACTIVATE_OPS = frozenset({"SK_SET_FROM_HAND", "SK_HAND_EXCHANGE", "SK_DECK_SELECT_OPP_PICK"})
DECK_SELECT_COUNT = 5


def _discard_all_args(step: dict, card_id: str, where_op: str) -> str:
    """SK_DISCARD "all" (PG20): every matching card of who's hand (a2 = COUNT_ALL, the runtime's EFFECT_DISCARD_ALL). It is
    exclusive with count, pick, picker and exact; the filter is the step's own filter key."""
    if step["all"] is not True:
        raise SystemExit(f"{where_op}: all must be true, got {step['all']!r}")
    if "count" in step:
        raise SystemExit(f"{where_op}: all and count are exclusive")
    for key in ("pick", "picker", "exact"):
        if key in step:
            raise SystemExit(f"{where_op}: all and {key} are exclusive")
    return COUNT_ALL


def _pg20_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """a0 / a2 / filter of the PG20 ops. SK_SET_FROM_HAND: a0 SELF, filter (on the hand card). SK_HAND_EXCHANGE: nothing.
    SK_DECK_SELECT_OPP_PICK: a2 = 5 (the cards the controller selects; the count is fixed by the card)."""
    op = step["op"]
    where = f"scripts ({card_id}) {op}"
    unknown = set(step) - {"op"} - SKELETON_SPECS[op]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if op == "SK_SET_FROM_HAND":
        if "filter" not in step:
            raise SystemExit(f"{where}: missing keys ['filter']")
        if not isinstance(step["filter"], dict):
            raise SystemExit(f"{where}: filter must be a filter object")
        return "EFFECT_WHO_SELF", "0", "0", "0", str(filters.index_for(step["filter"], card_id))
    if op == "SK_DECK_SELECT_OPP_PICK":
        if "count" not in step or type(step["count"]) is not int or step["count"] != DECK_SELECT_COUNT:
            raise SystemExit(f"{where}: count must be {DECK_SELECT_COUNT} (the cards the controller selects)")
        return "0", "0", str(DECK_SELECT_COUNT), "0", "0"
    return "0", "0", "0", "0", "0"


def _send_field_card_args(step: dict, card_id: str, filters: FilterTable,
                          trigger: Optional[str] = None) -> tuple[str, str, str, str, str]:
    """PG37 SK_SEND_FIELD_CARD_TO_GY (Levia-Dragon - Daedalus): the IGNITION cost. who is SELF (the controller's field cards: monster
    and Spell & Trap zones), count 1, a filter (face-up is checked at run time). or_field "UMI": with no matching card, a Umi field
    (the Umi card's field or A Legendary Ocean's) is paid for by reverting the field to the Arena (the legacy cost). a0 = SELF,
    a1 = EFFECT_STEP_OR_FIELD or 0, a2 = 1, s0 = FIELD_UMI or 0, filter index."""
    where = f"scripts ({card_id}) SK_SEND_FIELD_CARD_TO_GY"
    if trigger != "IGNITION":
        raise SystemExit(f"{where}: only an IGNITION entry (the monster's effect cost)")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SEND_FIELD_CARD_TO_GY"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if "who" in step and step["who"] != "SELF":
        raise SystemExit(f"{where}: who is SELF only (the controller's own field cards)")
    a1 = "0"
    s0 = "0"
    if "or_field" in step:
        field = step["or_field"]
        if field != "UMI":
            raise SystemExit(f"{where}: or_field must be UMI, got {field!r}")
        if step["filter"].get("card_id") != "UMI":
            raise SystemExit(f"{where}: or_field UMI needs the filter card_id UMI (the card it can stand in for)")
        a1 = "EFFECT_STEP_OR_FIELD"
        s0 = "FIELD_UMI"
    if "filter" not in step:
        raise SystemExit(f"{where}: missing keys ['filter']")
    return WHO_ENUM["SELF"], a1, "1", s0, str(filters.index_for(step["filter"], card_id))


def _send_all_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    """PG38 SK_SEND_ALL_TO_GY (Chaos Emperor Dragon): an IGNITION or ACTIVATE cost. who BOTH; zone exactly HAND and FIELD. The
    runtime sends every hand and field card (not the owning card, not God cards) to its owner's Graveyard and notes PRIOR per
    owner (a0 = EFFECT_WHO_BOTH, the rest 0)."""
    where = f"scripts ({card_id}) SK_SEND_ALL_TO_GY"
    if trigger not in ("IGNITION", "ACTIVATE"):
        raise SystemExit(f"{where}: only an IGNITION or ACTIVATE entry, not {trigger}")
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SEND_ALL_TO_GY"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if step["who"] != "BOTH":
        raise SystemExit(f"{where}: who must be BOTH, got {step['who']!r}")
    if sorted(step["zone"]) != ["FIELD", "HAND"]:
        raise SystemExit(f"{where}: zone must be HAND and FIELD, got {step['zone']!r}")
    return WHO_ENUM["BOTH"], "0", "0", "0", "0"


# PG40 (De-Fusion): SK_RETURN_TO_EXTRA_DECK and SK_SPECIAL_SUMMON_MATERIALS. The Fusion's Materials are read from the recipe of
# the LAST CARD (FusionRecipe_FindByResult, concrete materials only, as the legacy card), not from a per-cell record.
RETURN_EXTRA_FILTER_KEYS = frozenset({"card_kind", "color"})
# DT8b: the colors SK_RETURN_TO_EXTRA_DECK takes (De-Fusion FUSION, De-Synchro SYNCHRO).
RETURN_EXTRA_COLORS = ("FUSION", "SYNCHRO")
# DT8b: the materials source of SK_SPECIAL_SUMMON_MATERIALS "source" (a1 EFFECT_MATERIALS_SYNCHRO_RECORD); absent = the recipe.
SUMMON_MATERIALS_SOURCES = {"SYNCHRO_RECORD": "(EFFECT_MATERIALS_SYNCHRO_RECORD)"}


def _return_extra_deck_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """SK_RETURN_TO_EXTRA_DECK: a0 = BOTH, a1 = EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK (always a pick), a2 = 1, filter index.
    The filter is card_kind MONSTER and color FUSION only (the card has no zone to test)."""
    where = f"scripts ({card_id}) SK_RETURN_TO_EXTRA_DECK"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_RETURN_TO_EXTRA_DECK"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if step.get("who") != "BOTH":
        raise SystemExit(f"{where}: who must be BOTH (either side's Fusion Monster), got {step.get('who')!r}")
    filt = step.get("filter")
    if not isinstance(filt, dict) or set(filt) != RETURN_EXTRA_FILTER_KEYS:
        raise SystemExit(f"{where}: filter must be exactly card_kind MONSTER and color FUSION or SYNCHRO")
    if filt.get("card_kind") != "MONSTER" or filt.get("color") not in RETURN_EXTRA_COLORS:
        raise SystemExit(f"{where}: filter must be card_kind MONSTER and color FUSION or SYNCHRO")
    filter_index = str(filters.index_for(filt, card_id))
    return WHO_ENUM["BOTH"], "(EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK)", "1", "0", filter_index


def _summon_materials_args(step: dict, card_id: str) -> tuple[str, str, str, str, str]:
    """SK_SPECIAL_SUMMON_MATERIALS: a0 = SELF (the controller's Graveyard and field), a1 = a2 = 0, s0 = EFFECT_STEP_OPTIONAL when
    optional_step is true (the controller may decline it), filter 0."""
    where = f"scripts ({card_id}) SK_SPECIAL_SUMMON_MATERIALS"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SPECIAL_SUMMON_MATERIALS"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    optional = step.get("optional_step", False)
    if not isinstance(optional, bool):
        raise SystemExit(f"{where}: optional_step must be true or false")
    source = step.get("source")
    if source is not None and source not in SUMMON_MATERIALS_SOURCES:
        raise SystemExit(f"{where}: source must be one of {sorted(SUMMON_MATERIALS_SOURCES)}, got {source!r}")
    a1 = SUMMON_MATERIALS_SOURCES[source] if source else "0"
    return WHO_ENUM["SELF"], a1, "0", "EFFECT_STEP_OPTIONAL" if optional else "0", "0"


# B3 (Thunder End Dragon): SK_DETACH_MATERIAL is the cost of an IGNITION entry: one Xyz Material detached from the owning monster
# (a0 = EFFECT_STEP_THIS_CARD, the owner acts on itself; a2 = the count, 1). The gate needs a material (ThisCardStepHasTarget).
DETACH_MATERIAL_COUNT = 1


def _detach_material_args(step: dict, card_id: str, trigger: Optional[str]) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_DETACH_MATERIAL"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_DETACH_MATERIAL"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if step.get("count") != DETACH_MATERIAL_COUNT:
        raise SystemExit(f"{where}: count must be {DETACH_MATERIAL_COUNT}, got {step.get('count')!r}")
    if trigger != "IGNITION":
        raise SystemExit(f"{where}: SK_DETACH_MATERIAL is an IGNITION cost (trigger IGNITION), got {trigger!r}")
    return "EFFECT_STEP_THIS_CARD", "0", str(DETACH_MATERIAL_COUNT), "0", "0"


# B3 (Snake Rain): SK_SEND_FROM_DECK, the controller's Deck cards matching filter go to its Graveyard, count of them chosen by the
# controller (pick true; the AI takes the first matches). a0 = SELF, a1 = EFFECT_ZONE_DECK | EFFECT_STEP_PICK, a2 = count, s0 = EXACT
# (all or nothing: the gate needs count matches). Runs in effect_skeleton_ops.c SendFromDeck.
SEND_FROM_DECK_MAX = 5


def _send_from_deck_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_SEND_FROM_DECK"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SEND_FROM_DECK"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if step.get("who", "SELF") != "SELF":
        raise SystemExit(f"{where}: who must be SELF, got {step.get('who')!r}")
    if step.get("pick") is not True:
        raise SystemExit(f"{where}: pick must be true")
    count = step["count"]
    if isinstance(count, bool) or not isinstance(count, int) or not 1 <= count <= SEND_FROM_DECK_MAX:
        raise SystemExit(f"{where}: count must be an integer 1..{SEND_FROM_DECK_MAX}, got {count!r}")
    filt = step["filter"]
    if not isinstance(filt, dict) or not filt:
        raise SystemExit(f"{where}: filter must be a non-empty object")
    filter_index = str(filters.index_for(filt, card_id))
    return WHO_ENUM["SELF"], "(EFFECT_ZONE_DECK | EFFECT_STEP_PICK)", str(count), "EFFECT_STEP_EXACT", filter_index


# INF5 (Set from the Deck): SK_SET_FROM_DECK, a filter (Spell or Trap, checked at run time) and the controller's Deck. a0 = SELF.
def _set_from_deck_args(step: dict, card_id: str, filters: FilterTable,
                        trigger: Optional[str] = None) -> tuple[str, str, str, str, str]:
    where = f"scripts ({card_id}) SK_SET_FROM_DECK"
    unknown = set(step) - {"op"} - SKELETON_SPECS["SK_SET_FROM_DECK"]["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    if "filter" not in step:
        raise SystemExit(f"{where}: missing keys ['filter']")
    filt = step["filter"]
    if not isinstance(filt, dict) or not filt:
        raise SystemExit(f"{where}: filter must be a non-empty object")
    s0 = "0"
    if "optional_step" in step:
        # DT2: the controller may decline the Set (EFFECT_STEP_OPTIONAL in s0, effect_optional.c EffectStep_IsOptional).
        if step["optional_step"] is not True:
            raise SystemExit(f"{where}: optional_step must be true, got {step['optional_step']!r}")
        # DT7 (Dark Magician the Magician of Black Magic): the Set after the revive of an ON_SENT_TO_GY row is optional too.
        if trigger not in ("ACTIVATE", "IGNITION", "ON_SENT_TO_GY"):
            raise SystemExit(f"{where}: optional_step is for an ACTIVATE, IGNITION or ON_SENT_TO_GY entry, got {trigger!r}")
        s0 = "EFFECT_STEP_OPTIONAL"
    return "EFFECT_WHO_SELF", "0", "0", s0, str(filters.index_for(filt, card_id))


# INF5 (Pot of Avarice, Rinyan): SK_RETURN_TO_DECK zone GRAVEYARD, a pick of count matches (1..RETURN_GY_PICK_MAX) from the controller's
# own Graveyard (who SELF), each one chosen; the chosen cards go to the top of the Deck and the Deck is shuffled (effect_skeleton_ops.c).
RETURN_GY_PICK_MAX = 5


def _return_graveyard_check(step: dict, where: str) -> None:
    if step.get("who") != "SELF":
        raise SystemExit(f"{where}: a Graveyard return needs who SELF (the controller's Graveyard)")
    if step.get("pick") is not True:
        raise SystemExit(f"{where}: a Graveyard return needs pick true")
    count = step.get("count")
    if isinstance(count, bool) or type(count) is not int or not 1 <= count <= RETURN_GY_PICK_MAX:
        raise SystemExit(f"{where}: a Graveyard return needs an exact count 1..{RETURN_GY_PICK_MAX}, got {count!r}")
    if "filter" not in step or not isinstance(step["filter"], dict) or not step["filter"]:
        raise SystemExit(f"{where}: a Graveyard return needs a non-empty filter")
    for key in ("picker", "all", "exact"):
        if key in step:
            raise SystemExit(f"{where}: a Graveyard return takes no {key}")


SEARCH_FROM_GY_FROM = ["DECK", "GRAVEYARD"]
SEARCH_FROM_GY_C = "EFFECT_SEARCH_FROM_GY"


def _search_from_gy_args(step: dict, a1: str, where: str) -> str:
    """INF17 (Illusion Magic): SK_SEARCH "from": ["DECK", "GRAVEYARD"] with pick and one count (1 or 2) over both zones. The a1 flag is
    EFFECT_SEARCH_FROM_GY; the generic pick path ORs EFFECT_STEP_PICK in. No lock_name, no prefer."""
    if step["from"] != SEARCH_FROM_GY_FROM:
        raise SystemExit(f"{where}: SK_SEARCH from must be {SEARCH_FROM_GY_FROM}, got {step['from']!r}")
    if step.get("pick") is not True:
        raise SystemExit(f"{where}: SK_SEARCH from DECK and GRAVEYARD needs pick true")
    count = step.get("count")
    if type(count) is not int or count not in (1, 2):
        raise SystemExit(f"{where}: SK_SEARCH from DECK and GRAVEYARD needs count 1 or 2 (the total over both zones), got {count!r}")
    if "lock_name" in step or "prefer" in step:
        raise SystemExit(f"{where}: SK_SEARCH from DECK and GRAVEYARD takes no lock_name or prefer")
    return SEARCH_FROM_GY_C


def _search_pick_args(step: dict, a1: str, where: str) -> tuple[str, str]:
    """INF10: (a1, s0) for an SK_SEARCH with pick and/or prefer. pick is one card from a Deck menu (count 1); prefer is a card id
    the AI takes first and the menu lists first. prefer needs pick, since the AI-only choice is the search's own first match."""
    if "pick" in step and step["pick"] is not True:
        raise SystemExit(f"{where}: pick must be true, got {step['pick']!r}")
    if step.get("count") != 1:
        raise SystemExit(f"{where}: SK_SEARCH pick needs count 1, got {step.get('count')!r}")
    s0 = "0"
    if "prefer" in step:
        if step.get("pick") is not True:
            raise SystemExit(f"{where}: prefer needs pick true")
        prefer = step["prefer"]
        if prefer not in load_card_ids():
            raise SystemExit(f"{where}: unknown prefer card id {prefer!r}")
        s0 = prefer
    # The EFFECT_STEP_PICK bit itself is OR-ed in by the generic pick path (_pick_a1, PICK_OPS).
    return a1, s0


def _skeleton_args(step: dict, card_id: str, filters: FilterTable,
                   trigger: Optional[str] = None) -> tuple[str, str, str, str, str]:
    """(a0, a1, a2, s0, filter index) for an SK_ step; enforces the per-op key table."""
    op = step["op"]
    if op == "SK_DETACH_MATERIAL":
        return _detach_material_args(step, card_id, trigger)
    if op == "SK_SEND_FROM_DECK":
        return _send_from_deck_args(step, card_id, filters)
    if op == "SK_SET_FROM_DECK":
        return _set_from_deck_args(step, card_id, filters, trigger)
    if "this_card" in step and op in THIS_CARD_OPS:
        return _this_card_banish_args(step, card_id, trigger)
    if op == "SK_WIN_COUNTDOWN":
        return _win_countdown_args(step, card_id)
    if op in PG20_ACTIVATE_OPS:
        return _pg20_args(step, card_id, filters)
    if op == "SK_COIN":
        return _coin_args(step, f"scripts ({card_id}) {op}")
    if op == "SK_CHOICE":
        return _choice_args(step, f"scripts ({card_id}) {op}")
    if op == "SK_SKIP_DRAW_PHASE":
        return _skip_draw_args(step, card_id, trigger)
    if op == "SK_SET_LP":
        return _set_lp_args(step, card_id, trigger)
    if op == "SK_TAKE_CONTROL":
        return _take_control_args(step, card_id, filters, trigger)
    if op == "SK_SWAP_CONTROL":
        return _swap_control_args(step, card_id, filters, trigger)
    if op == "SK_BIND":
        return _bind_args(step, card_id, filters, trigger)
    if op == "SK_TRIBUTE":
        return _tribute_args(step, card_id, filters, trigger)
    if op == "SK_EXCAVATE_UNTIL":
        return _excavate_args(step, card_id, filters)
    if op == "SK_ROLL_DIE" or op == "SK_DICE_DUEL":
        return _no_arg_op_args(step, card_id, op)
    if op == "SK_TIMED_LOCK":
        return _timed_lock_args(step, card_id, filters, trigger)
    if op == "SK_TIMED_GRANT":
        return _timed_grant_args(step, card_id, filters, trigger)
    if op == "SK_SWAP_DECK_GRAVEYARD":
        return _swap_deck_gy_args(step, card_id, trigger)
    if op == "SK_MARK_TARGET":
        return _mark_target_args(step, card_id, filters, trigger)
    if op == "SK_LOCK_ZONES":
        return _lock_zones_args(step, card_id, trigger)
    if op == "SK_SEND_LINKED_EQUIP_TO_GY":
        return _send_linked_equip_args(step, card_id, trigger)
    if op == "SK_TIMED_WATCH":
        return _timed_watch_args(step, card_id, trigger)
    if op == "SK_PAY_OR_DESTROY_SELF":
        return _pay_or_destroy_args(step, card_id, trigger)
    if op == "SK_SEND_FIELD_CARD_TO_GY":
        return _send_field_card_args(step, card_id, filters, trigger)
    if op == "SK_SEND_ALL_TO_GY":
        return _send_all_args(step, card_id, trigger)
    if op == "SK_LEVEL_DELTA_HAND_TURN":
        return _level_delta_args(step, card_id, trigger)
    if op == "SK_NO_EFFECT_DAMAGE_THIS_TURN":
        return _no_effect_damage_args(step, card_id, trigger)
    if op == "SK_TOKEN":
        return _token_args(step, card_id, filters, trigger)
    if op == "SK_CHANGE_LP_PER_COUNT":
        return _change_lp_per_count_args(step, card_id, filters)
    if op == "SK_STAT_DELTA":
        return _stat_delta_args(step, card_id, filters, trigger)
    if op == "SK_STAT_COPY":
        return _stat_copy_args(step, card_id, filters, trigger)
    if op == "SK_FUSION_SUMMON":
        return _fusion_summon_args(step, card_id, filters)
    if op == "SK_EQUIP":
        return _equip_args(step, card_id, filters)
    if op == "SK_RETURN_TO_EXTRA_DECK":
        return _return_extra_deck_args(step, card_id, filters)
    if op == "SK_SPECIAL_SUMMON_MATERIALS":
        return _summon_materials_args(step, card_id)
    if op == "SK_DESTROY" and step.get("target") == LAST_CARD_TARGET:
        return _last_target_destroy_args(step, card_id)
    if "target" in step:
        return _target_args(step, card_id, filters)
    where = f"scripts ({card_id}) {op}"
    spec = SKELETON_SPECS[op]
    if op == "SK_SWAP_ATK_DEF":
        return _swap_atk_def_args(step, card_id, filters, trigger)
    if "pick" in step and op not in PICK_OPS:
        raise SystemExit(f"{where}: pick is not used by this op")
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    required = set(spec["required"])
    if op == "SK_SPECIAL_SUMMON" and "event_card" in step:
        _event_card_check(step, trigger, where)
        required.discard("count")
    if op == "SK_SPECIAL_SUMMON" and "remembered" in step:
        _remembered_kill_check(step, trigger, where)
        required.discard("count")
    if op == "SK_DECK_TO_TOP":
        return _deck_to_top_args(step, card_id, filters, trigger)
    if op == "SK_NOTE_BATTLE_KILL" and trigger != "ON_BATTLE_DESTROYS":
        raise SystemExit(f"{where}: SK_NOTE_BATTLE_KILL needs trigger ON_BATTLE_DESTROYS, got {trigger!r}")
    if op == "SK_DISCARD" and "event_card" in step:
        _discard_event_card_check(step, trigger, where)
        required.discard("count")
    missing = required - set(step)
    if op == "SK_RETURN_TO_DECK" and "count" not in step and "all" not in step:
        missing.add("count")
    if op == "SK_DISCARD" and "count" not in step and "all" not in step and "event_card" not in step:
        missing.add("count")
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")

    a0 = a1 = a2 = s0 = "0"
    if op == "SK_SEARCH" and "lock_name" in step:
        if step["lock_name"] is not True:
            raise SystemExit(f"{where}: lock_name must be true, got {step['lock_name']!r}")
        # The lock holds one card id per duelist (effect_name_lock.c): a count above 1 would keep only the last card.
        if not (isinstance(step.get("count"), int) and not isinstance(step.get("count"), bool) and step["count"] == 1):
            raise SystemExit(f"{where}: lock_name needs count 1, got {step.get('count')!r}")
        a1 = "EFFECT_STEP_LOCK_NAME"
    if op == "SK_SEARCH" and "from" in step:
        a1 = _search_from_gy_args(step, a1, where)
    elif op == "SK_SEARCH" and ("pick" in step or "prefer" in step):
        a1, s0 = _search_pick_args(step, a1, where)
    if op == "SK_ATK_SCALE":
        a1 = _atk_factor(step, where)
    if op == "SK_CHANGE_POSITION":
        if step["position"] not in POSITION_ENUM:
            raise SystemExit(f"{where}: position {step['position']!r} is not one of {sorted(POSITION_ENUM)}")
        if step["position"] in POSITION_PERMANENT_REFUSED and trigger == "PERMANENT":
            if step["position"] == "TOGGLE":
                raise SystemExit(f"{where}: position TOGGLE is not allowed in a PERMANENT entry (it flips a monster on "
                                 f"every scan); use ATTACK or DEFENSE")
            raise SystemExit(f"{where}: position {step['position']} is not allowed in a PERMANENT entry (it changes a "
                             f"monster on every scan); use ATTACK or DEFENSE")
        a1 = POSITION_ENUM[step["position"]]
    if "who" in step:
        a0 = _who_value(step["who"], op, trigger, where)
    if "zone" in step:
        zone = step["zone"]
        if zone not in spec.get("zones", set()):
            raise SystemExit(f"{where}: zone {zone!r} not allowed (use {sorted(spec.get('zones', []))})")
        # PG42 (Deck Destruction Virus): a HAND destroy sends every matching hand card (count ALL, no pick, no this_card).
        if op == "SK_DESTROY" and zone == "HAND" and (step.get("count") != "ALL" or "pick" in step or "this_card" in step):
            raise SystemExit(f"{where}: zone HAND needs count ALL and takes no pick or this_card")
        a1 = ZONE_ENUM[zone]
        # INF5: a Graveyard return is a pick only (the controller chooses the cards; no automatic Graveyard return).
        if op == "SK_RETURN_TO_DECK" and zone == "GRAVEYARD" and step.get("pick") is not True:
            raise SystemExit(f"{where}: zone GRAVEYARD needs pick true")
    if op == "SK_RETURN_TO_DECK" and "zone" not in step:
        # PG26: a1 always names the zone (the hand, when no zone key is written): the MONSTERS return branches on it.
        a1 = ZONE_ENUM["HAND"]
    if "from" in step and op != "SK_SEARCH":
        if op == "SK_SPECIAL_SUMMON":
            a1 = _summon_from_a1(step["from"], where)
        else:
            if step["from"] not in spec["from"]:
                raise SystemExit(f"{where}: from {step['from']!r} not allowed")
            a1 = ZONE_ENUM[step["from"]]
    if op == "SK_DRAW":
        if ("count" in step) == ("to_hand_size" in step):
            raise SystemExit(f"{where}: needs exactly one of count and to_hand_size")
    if "count" in step:
        if op in ("SK_DRAW", "SK_MILL", "SK_DISCARD", "SK_ADD_COUNTER", "SK_REMOVE_COUNTER") and step["count"] == "ALL":
            raise SystemExit(f"{where}: count ALL is not valid for this op")
        if op == "SK_RETURN_TO_DECK" and step["count"] == "ALL":
            raise SystemExit(f"{where}: count ALL is not valid for SK_RETURN_TO_DECK; use \"all\": true")
        if step["count"] == FILTER_COUNT:
            if op != "SK_DESTROY":
                raise SystemExit(f"{where}: count {FILTER_COUNT} is only for SK_DESTROY")
            _filter_count_check(step, card_id, where)
            a2 = FILTER_COUNT_C
        elif step["count"] == DRAW_PRIOR_COUNT:
            if op not in PRIOR_COUNT_OPS:
                raise SystemExit(f"{where}: count {DRAW_PRIOR_COUNT} is only for SK_DRAW and SK_SPECIAL_SUMMON")
            if op == "SK_SPECIAL_SUMMON" and (step.get("pick") or step.get("who") == "BOTH"):
                # INF16: the PRIOR summon is automatic and for one side (the count is the latest card-acting step's moved count).
                raise SystemExit(f"{where}: count {DRAW_PRIOR_COUNT} on SK_SPECIAL_SUMMON takes no pick and no who BOTH")
            a2 = DRAW_PRIOR_C
        elif op == "SK_DISCARD" and step["count"] == DISCARD_EVENT_COUNT:
            _discard_event_check(step, trigger, where)
            a2 = DISCARD_EVENT_C
        elif op == "SK_SPECIAL_SUMMON" and step["count"] == DISTINCT_COUNT:
            _distinct_count_check(step, card_id, where)
            a2 = DISTINCT_COUNT_C
        else:
            if "count_filter" in step:
                raise SystemExit(f"{where}: count_filter is only for count {DISTINCT_COUNT} on SK_SPECIAL_SUMMON")
            a2 = _count_value(step["count"], where)
            # INF17: the SK_SPECIAL_SUMMON count marker EFFECT_COUNT_DISTINCT_GY is 0xFB; a numeric count from it up would read as it.
            if op == "SK_SPECIAL_SUMMON" and isinstance(step["count"], int) and step["count"] >= DISTINCT_COUNT_VALUE:
                raise SystemExit(f"{where}: an SK_SPECIAL_SUMMON count must be below {DISTINCT_COUNT_VALUE}, got {step['count']}")
            # DT4: the SK_DESTROY count marker EFFECT_COUNT_FILTER is 0xFA; a numeric count from it up would be read as the marker.
            if op == "SK_DESTROY" and isinstance(step["count"], int) and step["count"] >= FILTER_COUNT_VALUE:
                raise SystemExit(f"{where}: an SK_DESTROY count must be below {FILTER_COUNT_VALUE}, got {step['count']}")
            # PG42: the SK_DISCARD count marker EFFECT_COUNT_EVENT is 0xFC; a numeric count from it up would be read as the marker.
            if op == "SK_DISCARD" and int(a2) >= DISCARD_EVENT_C_VALUE:
                raise SystemExit(f"{where}: an SK_DISCARD count must be below {DISCARD_EVENT_C_VALUE}, got {step['count']}")
    if op == "SK_DISCARD" and "event_card" in step:
        a1 = DISCARD_EVENT_CARD_A1
        a2 = "1"
    if op == "SK_DISCARD" and "all" in step:
        a2 = _discard_all_args(step, card_id, where_op=f"scripts ({card_id}) {op}")
    if op == "SK_DISCARD" and "filter" in step and "all" not in step and not (
            "pick" in step and step.get("who") == "SELF" and step.get("count") == 1):
        # PG37 (Armed Dragon LV5): a picked SELF discard of one card may take a filter (the candidates are the matches).
        raise SystemExit(f"scripts ({card_id}) SK_DISCARD: filter needs \"all\": true, or pick with who SELF and count 1 "
                         f"(a count takes the random cards)")
    if op == "SK_RETURN_TO_DECK" and "all" in step:
        if step["all"] is not True:
            raise SystemExit(f"{where}: all must be true, got {step['all']!r}")
        if step.get("zone") == "MONSTERS":
            raise SystemExit(f"{where}: all is for the hand; a MONSTERS return takes a count and a pick")
        if "count" in step:
            raise SystemExit(f"{where}: all and count are exclusive")
        if "pick" in step:
            raise SystemExit(f"{where}: all and pick are exclusive")
        a2 = COUNT_ALL
    if op == "SK_DRAW" and "to_hand_size" in step:
        # s0 = the hand size the draw stops at; a2 stays 0 (no count).
        s0 = str(_int_in(step["to_hand_size"], 1, TO_HAND_SIZE_MAX, "to_hand_size", where))
    if op == "SK_ATK_SCALE" and "destroy_at_end_phase" in step:
        if not isinstance(step["destroy_at_end_phase"], bool):
            raise SystemExit(f"{where}: destroy_at_end_phase must be true or false")
        if step["destroy_at_end_phase"]:
            s0 = "EFFECT_ATK_DESTROY_AT_END_PHASE"
    if "amount" in step:
        if isinstance(step["amount"], dict):
            if op != "SK_CHANGE_LP":
                raise SystemExit(f"{where}: an amount object is only for SK_CHANGE_LP")
            if step["amount"].get("from") == PRIOR_OPP_AMOUNT_FROM:
                if op != "SK_CHANGE_LP" or step.get("who") != "OPP":
                    raise SystemExit(f"{where}: amount PRIOR_OPP needs SK_CHANGE_LP with who OPP")
                a1 = PRIOR_OPP_LP_C
                a2 = "0"
                s0 = _prior_opp_amount(step["amount"], where)
            elif step["amount"].get("from") == DIE_AMOUNT_FROM:
                a1 = LP_DIE_C
                a2 = "0"
                s0 = _die_amount(step["amount"], where)
            elif step["amount"].get("from") == ATTACKER_AMOUNT_FROM:
                a1, a2, s0 = _attacker_amount(step["amount"], where, trigger)
            elif step["amount"].get("from") == LP_EVENT_AMOUNT_FROM:
                a1 = LP_EVENT_C
                a2 = "0"
                s0 = _event_amount(step["amount"], where, trigger)
            elif step["amount"].get("from") == THIS_COUNTER_AMOUNT_FROM:
                a1 = THIS_COUNTER_C
                a2 = "0"
                s0 = _this_counter_amount(step["amount"], where, trigger)
            else:
                a1 = LP_LAST_CARD_C
                a2, s0 = _last_card_amount(step["amount"], where)
        elif step["amount"] == LP_HALF_AMOUNT:
            if op != "SK_CHANGE_LP" or step.get("who") != "SELF":
                raise SystemExit(f"{where}: amount HALF needs who SELF and SK_CHANGE_LP")
            a1 = LP_HALF_C
        elif step["amount"] == PRIOR_COUNT_AMOUNT:
            if op != "SK_STAGE":
                raise SystemExit(f"{where}: amount PER_PRIOR_COUNT is only for SK_STAGE")
            s0 = PRIOR_COUNT_C
        else:
            s0 = str(_int_in(step["amount"], -32768, 32767, "amount", where))
    if op == "SK_STAGE":
        mode = step["mode"]
        if mode not in STAGE_MODE:
            raise SystemExit(f"{where}: mode {mode!r} is not one of {sorted(STAGE_MODE)}")
        a1 = str(STAGE_MODE[mode])
        if mode in SELF_STAGE_MODES:
            if "who" in step or "count" in step:
                raise SystemExit(f"{where}: who/count are not used with mode {mode}")
        else:
            if "who" not in step or "count" not in step:
                raise SystemExit(f"{where}: mode {mode} needs who and count")
    if op in COUNTER_OPS:
        if "max" in step:
            a1 = str(_int_in(step["max"], 0, 127, "max", where))
        if "stages" in step:
            s0 = str(_int_in(step["stages"], 0, 127, "stages", where))
    if op == "SK_SPECIAL_SUMMON":
        _summon_zone_rules(step, where)
        # a0 = to_who (the duelist whose field gets the monster), s0 = from_who (whose Deck / GY / hand it comes from).
        if step.get("who") == "BOTH":
            # PG39 (Dimension Fusion): one step, each duelist Special Summons its own banished monsters (controller first).
            a0 = WHO_ENUM["BOTH"]
            s0 = _summon_s0(step, where, from_who=WHO_ENUM["BOTH"])
        else:
            a0 = _summon_duelist(step.get("to_who", "SELF"), "to_who", where)
            s0 = _summon_s0(step, where)
        if step.get("return_to_extra_at_end") is True:
            # PG40 (Magical Scientist): the monster returns to the Extra Deck at the End Phase (EFFECT_SUMMON_RETURN_EXTRA_AT_END).
            s0 = f"({s0} | EFFECT_SUMMON_RETURN_EXTRA_AT_END)"
        if "summon_tag" in step:
            # GB1 (Gladiator Beast tag-out): "summon_tag": "GB" marks the monster as summoned by the effect of a Gladiator Beast
            # (EFFECT_SUMMON_TAG_GB, SpecialSummonFrom -> opts.summonByGb). From the Deck only: the tag-out is the only user.
            if step["summon_tag"] != "GB":
                raise SystemExit(f"{where}: summon_tag must be \"GB\", got {step['summon_tag']!r}")
            # GB2: count 2 too (Secutor's tag-out summons 2); the op summons each one with the same tagged opts.
            if step.get("from") != "DECK" or step.get("count") not in (1, 2):
                raise SystemExit(f"{where}: summon_tag GB needs from DECK and count 1 or 2")
            s0 = f"({s0} | EFFECT_SUMMON_TAG_GB)"
        if "pick" in step:
            # PG25 (Tribute Doll): the controller picks the hand card (from HAND, count 1). The generic pick bit (PICK_OPS) is in a1;
            # the zone mask ignores it (SummonZoneMaskOf).
            if not isinstance(step["pick"], bool):
                raise SystemExit(f"{where}: pick must be true or false")
            # INF3: the pick also takes one card from the Graveyard (its menu) or the Deck (its menu); BANISHED has no picker.
            if step["pick"] and (step.get("from") not in ("HAND", "GRAVEYARD", "DECK") or step.get("count") != 1):
                raise SystemExit(f"{where}: pick needs from HAND, GRAVEYARD or DECK and count 1")
        if step.get("event_card") is True:
            # The count slot holds the event_card marker (EFFECT_COUNT_EVENT_CARD); a count is never 0.
            a2 = "EFFECT_COUNT_EVENT_CARD"
        if step.get("remembered") is True:
            # PG28 (Vampire Baby): the count slot holds the remembered-kill marker (EFFECT_COUNT_REMEMBERED_KILL).
            a2 = REMEMBERED_KILL_A2
    _pg25_filter_context(step, op, card_id, where)
    _pg37_filter_context(step, op, card_id, where)
    _inf17_filter_context(step, op, card_id, where)
    if isinstance(step.get("filter"), dict) and "level_lt_last" in step["filter"]:
        # PG44: LAST CARD is the sent card of an ON_ANY_SENT_TO_GY run (effect.c SetRunLastCard), so only that row's SK_SEARCH reads it.
        if op != "SK_SEARCH" or trigger != "ON_ANY_SENT_TO_GY":
            raise SystemExit(f"{where}: level_lt_last is only for SK_SEARCH in an ON_ANY_SENT_TO_GY entry (it reads the sent card)")
    if op == "SK_CHANGE_LP" and step["amount"] == 0:
        raise SystemExit(f"{where}: amount must be non-zero")
    if op == "SK_STAGE" and step["amount"] == 0:
        raise SystemExit(f"{where}: amount must be non-zero")

    if "exact" in step:
        if not isinstance(step["exact"], bool):
            raise SystemExit(f"{where}: exact must be true or false")
        if step["exact"]:
            if type(step.get("count")) is not int:
                raise SystemExit(f"{where}: exact needs a numeric count (not ALL)")
            if op != "SK_ADD_FROM_GY" and step.get("who") != "SELF":
                raise SystemExit(f"{where}: exact needs who SELF (a cost paid by the controller)")
            if op == "SK_RETURN_TO_DECK" and step.get("zone", "HAND") != "HAND":
                raise SystemExit(f"{where}: exact on SK_RETURN_TO_DECK is for zone HAND only")
            s0 = "EFFECT_STEP_EXACT"

    if "include_face_down" in step:
        flag = step["include_face_down"]
        if not isinstance(flag, bool):
            raise SystemExit(f"{where}: include_face_down must be true or false")
        if flag:
            if step.get("mode") not in FACE_DOWN_STAGE_MODES:
                raise SystemExit(f"{where}: include_face_down is only for mode PERM, TEMP or TURN")
            if step.get("pick") is True:
                raise SystemExit(f"{where}: include_face_down cannot be used with pick")
            a0 = f"({a0} | EFFECT_STEP_FACE_DOWN)"

    if "picker" in step:
        a1 = _picker_a1(step, a1, op, where)
    if "pick" in step:
        if not isinstance(step["pick"], bool):
            raise SystemExit(f"{where}: pick must be true or false")
        if step["pick"]:
            # PG26: a field monster pick (zone MONSTERS, Monster Recovery) is the controller's own monster, with a filter.
            monster_pick = op == "SK_RETURN_TO_DECK" and step.get("zone") == "MONSTERS"
            graveyard_pick = op == "SK_RETURN_TO_DECK" and step.get("zone") == "GRAVEYARD"
            if monster_pick and step.get("who") != "SELF":
                raise SystemExit(f"{where}: a MONSTERS pick needs who SELF (the controller's monster)")
            # INF9: a SELF hand pick (exact, _pick_a1) is the controller's own hand, with a filter.
            self_hand_pick = op == "SK_RETURN_TO_DECK" and step.get("who") == "SELF" and step.get("zone", "HAND") == "HAND" \
                and step.get("exact") is True
            if op == "SK_RETURN_TO_DECK" and not monster_pick and not graveyard_pick and not self_hand_pick \
                    and step.get("who") != "OPP":
                raise SystemExit(f"{where}: pick needs who OPP (the hand the card comes from)")
            if op == "SK_RETURN_TO_DECK" and not monster_pick and not graveyard_pick and not self_hand_pick and "filter" in step:
                raise SystemExit(f"{where}: pick takes no filter (the chooser sees the whole hand)")
            if op in ("SK_DISCARD", "SK_RETURN_TO_DECK") and step.get("who") == "OPP" and "picker" not in step and not graveyard_pick:
                raise SystemExit(f"{where}: pick with who OPP needs picker SELF or OPP")
            if op == "SK_DISCARD" and step.get("who") not in ("SELF", "OPP"):
                raise SystemExit(f"{where}: pick needs who SELF or OPP")
            a1 = _pick_a1(op, step, a1, where)
            if step.get("picker") == "OPP":
                a1 = f"({a1} | EFFECT_STEP_PICKER_OPP)"

    if op == "SK_DISCARD" and "ai" in step:
        a1 = _discard_ai_a1(step, a1, where)
    if op == "SK_ADD_FROM_GY" and ("ignore_necrovalley" in step or "distinct_names" in step):
        a1 = _add_from_gy_flags(step, a1, where)

    if "optional_step" in step:
        # PG29 (Magical Dimension): the controller may decline this destroy (EFFECT_STEP_OPTIONAL in s0, effect_optional.c). Only a
        # picked SK_DESTROY (count 1) takes it; the gate does not need a target for it, the run asks only when it has one.
        if op != "SK_DESTROY":
            raise SystemExit(f"{where}: optional_step is only for SK_DESTROY")
        if step["optional_step"] is not True:
            raise SystemExit(f"{where}: optional_step must be true, got {step['optional_step']!r}")
        if step.get("pick") is not True or step.get("count") != 1:
            raise SystemExit(f"{where}: optional_step needs pick true and count 1")
        if trigger not in ("ACTIVATE", "IGNITION"):
            raise SystemExit(f"{where}: optional_step is for an ACTIVATE or IGNITION entry, got {trigger!r}")
        s0 = "EFFECT_STEP_OPTIONAL"
    if "random" in step:
        # DT3 (Trishula): one card of the opponent's hand, chosen at random (EFFECT_STEP_RANDOM in s0). Banish only, zone HAND.
        if op != "SK_BANISH" or step.get("zone") != "HAND" or step.get("who") != "OPP" or step.get("count") != 1:
            raise SystemExit(f"{where}: random is for SK_BANISH zone HAND, who OPP, count 1")
        if step["random"] is not True or "pick" in step or "filter" in step or "exact" in step:
            raise SystemExit(f"{where}: random must be true, with no pick, filter or exact")
        s0 = "EFFECT_STEP_RANDOM"
    if "may_be_empty" in step:
        # PG37 (Levia-Dragon - Daedalus): the destroy of the whole field needs no target for the row to fire (the cost is the gate).
        # DT3 (Trishula): an SK_BANISH "up to" step needs no target either; its row may be a Synchro summon (ON_SUMMON).
        if op not in ("SK_DESTROY", "SK_BANISH") or "optional_step" in step:
            raise SystemExit(f"{where}: may_be_empty is only for SK_DESTROY or SK_BANISH (and not with optional_step)")
        if op == "SK_BANISH" and "exact" in step:
            raise SystemExit(f"{where}: may_be_empty and exact are not used together on SK_BANISH")
        if step["may_be_empty"] is not True:
            raise SystemExit(f"{where}: may_be_empty must be true, got {step['may_be_empty']!r}")
        if trigger not in ("ACTIVATE", "IGNITION") and not (op == "SK_BANISH" and trigger == "ON_SUMMON"):
            raise SystemExit(f"{where}: may_be_empty is for an ACTIVATE or IGNITION entry (or SK_BANISH on ON_SUMMON), got {trigger!r}")
        s0 = "EFFECT_STEP_MAY_BE_EMPTY" if s0 == "0" else f"({s0} | EFFECT_STEP_MAY_BE_EMPTY)"
    filter_index = "0"
    if "filter" in step:
        if not spec["filter"]:
            raise SystemExit(f"{where}: filter is not used by this op")
        filter_index = str(filters.index_for(step["filter"], card_id))
    return a0, a1, a2, s0, filter_index


def steps_symbol(card_id: str, ordinal: int) -> str:
    """C name of a step array: a card's first entry is s<CARD>Steps, its second s<CARD>_2Steps, and so on."""
    return f"s{card_id}Steps" if ordinal == 0 else f"s{card_id}_{ordinal + 1}Steps"


def steps_symbols(scripts: list[dict]) -> list[str]:
    """Step array name for each script entry, numbered per card in manifest order."""
    seen: dict[str, int] = {}
    names: list[str] = []
    owner: dict[str, str] = {}
    for s in scripts:
        card = s["cardId"]
        name = steps_symbol(card, seen.get(card, 0))
        seen[card] = seen.get(card, 0) + 1
        if name in owner:
            raise SystemExit(f"scripts ({card}): step array {name} is also used by card {owner[name]}; "
                             f"rename one of the card ids")
        owner[name] = card
        names.append(name)
    return names


def _check_cost_steps(card_id: str, steps: list[dict], trigger: Optional[str]) -> None:
    """PG9: every "cost": true step is a Spell Card's activation cost. An SK_CHANGE_LP cost is who SELF with a negative
    amount or HALF; an SK_REQUIRE cost is its lp_min, and the next step must be such a cost SK_CHANGE_LP."""
    where = f"scripts ({card_id}) cost"
    for i, step in enumerate(steps):
        if not isinstance(step, dict) or "cost" not in step:
            continue
        if step["cost"] is not True:
            raise SystemExit(f"{where}: cost must be true (omit the key otherwise)")
        if _card_color(card_id, where) != "SPELL_CARD" or trigger != "ACTIVATE":
            raise SystemExit(f"{where}: only a Spell Card's ACTIVATE entry can mark an LP cost")
        op = step.get("op")
        if op == COST_LP_CHANGE_OP:
            amount = step.get("amount")
            if step.get("who") != "SELF" or not (amount == LP_HALF_AMOUNT or (type(amount) is int and amount < 0)):
                raise SystemExit(f"{where}: an SK_CHANGE_LP cost needs who SELF and a negative amount or HALF, got "
                                 f"who {step.get('who')!r} amount {amount!r}")
        elif op == "SK_REQUIRE":
            nxt = steps[i + 1] if i + 1 < len(steps) else None
            if not (isinstance(nxt, dict) and nxt.get("op") == COST_LP_CHANGE_OP and nxt.get("cost") is True):
                raise SystemExit(f"{where}: an SK_REQUIRE cost must be followed by an SK_CHANGE_LP cost step")
        else:
            raise SystemExit(f"{where}: cost is only for SK_CHANGE_LP and SK_REQUIRE, not {op!r}")


def _check_declared_before_excavate(card_id: str, steps: list[dict]) -> None:
    """PG28 (Reasoning): SK_EXCAVATE_UNTIL dest SUMMON_UNLESS_DECLARED reads the Level an earlier SK_DECLARE_LEVEL of the same entry
    declared; an SK_DECLARE_LEVEL is needed before it, and the declaration takes who OPP only."""
    declared = False
    for step in steps:
        op = step.get("op")
        if op == "SK_DECLARE_LEVEL":
            if step.get("who") != "OPP":
                raise SystemExit(f"scripts ({card_id}) SK_DECLARE_LEVEL: who must be OPP, got {step.get('who')!r}")
            declared = True
        elif op == "SK_EXCAVATE_UNTIL" and step.get("dest") == "SUMMON_UNLESS_DECLARED" and not declared:
            raise SystemExit(f"scripts ({card_id}) SK_EXCAVATE_UNTIL: dest SUMMON_UNLESS_DECLARED needs an earlier SK_DECLARE_LEVEL")


def emit_steps(card_id: str, symbol: str, steps: list[dict], filters: FilterTable,
               trigger: Optional[str] = None) -> str:
    _check_cost_steps(card_id, steps, trigger)
    _check_declared_before_excavate(card_id, steps)
    lines = [
        f"static const struct EffectScriptStep {symbol}[] "
        f"__attribute__((section(\".text\"))) = {{"
    ]
    for step in steps:
        if not isinstance(step, dict):
            raise SystemExit(f"scripts ({card_id}): step must be an object")
        op = step.get("op")
        if op not in OP_ENUM:
            raise SystemExit(f"unknown op {op!r} for {card_id}")
        if op == "SK_NEGATE" and trigger not in SK_NEGATE_TRIGGERS:
            raise SystemExit(f"scripts ({card_id}): SK_NEGATE is only valid in an ON_OPP_ACTIVATE, "
                             f"TRAP_ON_OPP_SPELL or TRAP_ON_TRAP entry")
        if op == "SK_NEGATE_ATTACK" and trigger != "TRAP_ON_ATTACK":
            raise SystemExit(f"scripts ({card_id}): SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry")
        if op == "SK_FUSION_SUMMON" and trigger != "ACTIVATE":
            raise SystemExit(f"scripts ({card_id}): SK_FUSION_SUMMON is only valid in an ACTIVATE SPELL entry")
        if op == "SK_DESTROY_AT_END_PHASE" and step.get("target") == "LAST_CARD":
            # INF3: the summoned monster (LAST CARD) is recorded for the End Phase; it has no who and no filter.
            if set(step) - {"op", "target"}:
                raise SystemExit(f"scripts ({card_id}) SK_DESTROY_AT_END_PHASE: target LAST_CARD takes no keys but target, got {sorted(set(step) - {'op', 'target'})}")
            # INF6: ON_FLIP too (Summoner of Illusions: the Fusion summoned by its flip effect).
            if trigger not in ("ACTIVATE", "IGNITION", "ON_SUMMON", "ON_FLIP"):
                raise SystemExit(f"scripts ({card_id}) SK_DESTROY_AT_END_PHASE LAST_CARD: needs an ACTIVATE, IGNITION, ON_SUMMON or ON_FLIP entry")
            lines.append(f"  {{ {OP_ENUM[op]}, EFFECT_WHO_SELF, EFFECT_DESTROY_END_LAST, 0, 0, 0 }},")
            continue
        if op == "SK_DESTROY_AT_END_PHASE" and "who" not in step:
            raise SystemExit(f"scripts ({card_id}) SK_DESTROY_AT_END_PHASE: missing keys ['who'] (or target LAST_CARD)")
        _check_target_for_trigger(step, trigger, f"scripts ({card_id}) {op}")
        if isinstance(step.get("filter"), dict) and step["filter"].get("highest_atk") is True:
            _check_highest_atk_step(step, card_id)
        if op == "SK_REQUIRE":
            for a0, a1, s0, filt in _require_entries(step, card_id, filters, trigger):
                lines.append(f"  {{ {OP_ENUM[op]}, {a0}, {a1}, 0, {s0}, {filt} }},")
            continue
        if op in SKELETON_SPECS:
            a0, a1, a2, s0, filt = _skeleton_args(step, card_id, filters, trigger)
            if step.get("cost") is True and op == COST_LP_CHANGE_OP:
                # The plain and HALF amounts have a2 = 0; the flag is the whole a2 (no LAST_CARD stat bits here).
                if a2 != "0":
                    raise SystemExit(f"scripts ({card_id}) cost: a cost SK_CHANGE_LP has no a2 bits, got {a2}")
                a2 = COST_LP_CHANGE_FLAG_C
            if "if_prior" in step:
                # PG36 (Blast Held by a Tribute, "if you do"): the LP step runs only when the step before it returned OK.
                if step["if_prior"] is not True or op != COST_LP_CHANGE_OP or step.get("cost") is True:
                    raise SystemExit(f"scripts ({card_id}) {op}: if_prior must be true, on a plain SK_CHANGE_LP (not a cost)")
                a2 = "EFFECT_LP_IF_PRIOR_FLAG" if a2 == "0" else f"({a2} | EFFECT_LP_IF_PRIOR_FLAG)"
        else:
            unknown = set(step) - LEGACY_STEP_KEYS
            if unknown:
                raise SystemExit(f"scripts ({card_id}) {op}: unknown keys {sorted(unknown)}")
            a0, a1, a2, s0 = _legacy_step_args(step)
            filt = "0"
        per_filt = _stat_delta_per_filter_index(step, card_id, filters) if op == "SK_STAT_DELTA" else None
        if op == "SK_SPECIAL_SUMMON" and "count_filter" in step:
            per_filt = str(filters.index_for(step["count_filter"], card_id))
        # DT4 (R - Righteous Justice): the SK_DESTROY count filter (the controller's monsters) is the step's perFilter.
        if op == "SK_DESTROY" and "count_filter" in step:
            per_filt = str(filters.index_for(step["count_filter"], card_id))
        if per_filt is not None:
            lines.append(f"  {{ {OP_ENUM[op]}, {a0}, {a1}, {a2}, {s0}, {filt}, {per_filt} }},")
            continue
        lines.append(f"  {{ {OP_ENUM[op]}, {a0}, {a1}, {a2}, {s0}, {filt} }},")
    lines.append("};")
    lines.append("")
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# Build-time parsing of C headers (card ids, event order, dispatch kinds).
# ---------------------------------------------------------------------------


def _strip_c_comments(text: str) -> str:
    return _C_COMMENT_RE.sub(" ", text)


def _enum_items(path: Path, enum_name: str) -> list[tuple[str, Optional[str]]]:
    """(name, explicit value text or None) for each enumerator, in source order."""
    text = _strip_c_comments(path.read_text(encoding="utf-8"))
    m = re.search(r"\benum\s+" + re.escape(enum_name) + r"\s*\{(.*?)\}\s*;", text, re.S)
    if m is None:
        raise SystemExit(f"{path.relative_to(ROOT)}: enum {enum_name} not found")
    items: list[tuple[str, Optional[str]]] = []
    for raw in m.group(1).split(","):
        item = raw.strip()
        if not item:
            continue
        name, eq, value = item.partition("=")
        items.append((name.strip(), value.strip() if eq else None))
    return items


def load_card_ids(
    card_ids_h: Path = CARD_IDS_H, stubs_h: Path = CARD_STUBS_H
) -> dict[str, int]:
    """Map every card id macro name to its numeric value.

    card_ids.h:                  #define NAME 0xHEX
    custom_card_removed_stubs.h: #define NAME (0xE000 + N)
    """
    ids: dict[str, int] = {}

    def add(name: str, value: int, origin: Path) -> None:
        if name in ids and ids[name] != value:
            raise SystemExit(
                f"{origin.relative_to(ROOT)}: card id {name} redefined "
                f"({ids[name]:#x} vs {value:#x})"
            )
        ids[name] = value

    for line in card_ids_h.read_text(encoding="utf-8").splitlines():
        m = _HEX_DEFINE_RE.match(line)
        if m:
            add(m.group(1), int(m.group(2), 16), card_ids_h)
    for line in stubs_h.read_text(encoding="utf-8").splitlines():
        m = _STUB_DEFINE_RE.match(line)
        if m:
            add(m.group(1), 0xE000 + int(m.group(2)), stubs_h)

    if ids.get("CARD_NONE") != 0:
        raise SystemExit(f"{card_ids_h.relative_to(ROOT)}: CARD_NONE must be 0")
    return ids


def load_event_order(path: Path = EFFECT_EVENTS_H) -> list[str]:
    """Event enumerators in enum order, without EFFECT_EVENT_COUNT."""
    names: list[str] = []
    for name, value in _enum_items(path, "EffectEventId"):
        if not re.fullmatch(r"EFFECT_EVENT_[A-Z0-9_]+", name):
            raise SystemExit(f"{path.relative_to(ROOT)}: unexpected enumerator {name!r}")
        if name == "EFFECT_EVENT_COUNT":
            continue
        if value is not None and int(value, 0) != len(names):
            raise SystemExit(
                f"{path.relative_to(ROOT)}: {name} = {value} breaks positional event order"
            )
        names.append(name)
    if not names:
        raise SystemExit(f"{path.relative_to(ROOT)}: no event enumerators found")
    return names


def load_kind_values(path: Path = EFFECT_SYSTEM_H) -> dict[str, int]:
    """EFFECT_KIND_* name (without prefix) → value."""
    kinds: dict[str, int] = {}
    for pos, (name, value) in enumerate(_enum_items(path, "EffectDispatchKind")):
        if not name.startswith("EFFECT_KIND_"):
            raise SystemExit(f"{path.relative_to(ROOT)}: unexpected enumerator {name!r}")
        kinds[name[len("EFFECT_KIND_"):]] = int(value, 0) if value is not None else pos
    if not kinds:
        raise SystemExit(f"{path.relative_to(ROOT)}: no EFFECT_KIND_* enumerators found")
    return kinds


# ---------------------------------------------------------------------------
# Registry rows.
# ---------------------------------------------------------------------------


class Row(NamedTuple):
    card: str  # C macro name, e.g. ONE_DAY_OF_PEACE
    card_value: int
    kind: str  # C enum name
    kind_value: int
    type_name: str  # C enum name
    is_event: bool  # TRIGGER / CONTINUOUS
    event_index: Optional[int]  # index into event order when is_event
    code: str  # C expression: EFFECT_CODE_ACTIVATE or EFFECT_EVENT_*
    category: str
    flags: str
    condition: str
    cost: str
    target: str
    operation: str
    script_index: Optional[int]  # index into sEffectScripts, None → NONE


def _card_value(card: str, card_ids: dict[str, int], where: str) -> int:
    if card not in card_ids:
        raise SystemExit(
            f"{where}: unknown cardId {card!r} (not in include/constants/card_ids.h "
            f"or include/constants/custom_card_removed_stubs.h)"
        )
    return card_ids[card]


def _kind_c(kind: str, kind_values: dict[str, int], where: str) -> tuple[str, int]:
    if kind not in KIND_ENUM:
        raise SystemExit(f"{where}: unknown kind {kind!r}")
    c_name = KIND_ENUM[kind]
    key = c_name[len("EFFECT_KIND_"):]
    if key not in kind_values:
        raise SystemExit(f"{where}: {c_name} is not defined in include/effect_system.h")
    return c_name, kind_values[key]


def _symbol(value: Optional[str], where: str, field: str) -> str:
    if value is None:
        return "NULL"
    if not _IDENT_RE.match(value):
        raise SystemExit(f"{where}: {field} {value!r} is not a C identifier")
    return value


CARD_ACTING_STEP_OPS = frozenset({"SK_DESTROY", "SK_RETURN_TO_HAND", "SK_BANISH", "SK_DISCARD", "SK_TRIBUTE",
                                  "SK_SEND_SELF_TO_GY", "SK_RETURN_TO_DECK", "SK_BANISH_SELF_FROM_GY", "SK_DISCARD_SELF",
                                  "SK_SEND_FIELD_CARD_TO_GY", "SK_SEND_ALL_TO_GY", "SK_SEND_LINKED_EQUIP_TO_GY"})


def _is_this_card_step(steps: list, op: str) -> bool:
    """True when the entry's step for op has "this_card": true (B3)."""
    return any(st.get("op") == op and st.get("this_card") is True for st in steps)


def _check_defusion_entry(s: dict, op: str, trigger: str, steps: list, card_id: str) -> None:
    """PG40 (De-Fusion): both ops are for an ACTIVATE SPELL entry that is used up (no stays_on_field). SK_SPECIAL_SUMMON_MATERIALS
    needs an SK_RETURN_TO_EXTRA_DECK before it in the same entry (its LAST CARD is the returned Fusion Monster)."""
    where = f"scripts ({card_id}) {op}"
    if trigger != "ACTIVATE" or s.get("kind") != "SPELL":
        raise SystemExit(f"{where}: needs trigger ACTIVATE and kind SPELL")
    if s.get("stays_on_field", False):
        raise SystemExit(f"{where}: needs no stays_on_field (the Spell is used up)")
    names = [st.get("op") for st in steps]
    if op == "SK_SPECIAL_SUMMON_MATERIALS" and "SK_RETURN_TO_EXTRA_DECK" not in names[:names.index(op)]:
        raise SystemExit(f"{where}: needs an SK_RETURN_TO_EXTRA_DECK step before it")
    # DT8b: source SYNCHRO_RECORD reads the Synchro record of the returned card, so the return before it must take a SYNCHRO.
    mine = next(st for st in steps if st.get("op") == op)
    if mine.get("source") == "SYNCHRO_RECORD":
        returns = [st for st in steps[:names.index(op)] if st.get("op") == "SK_RETURN_TO_EXTRA_DECK"]
        if not any((st.get("filter") or {}).get("color") == "SYNCHRO" for st in returns):
            raise SystemExit(f"{where}: source SYNCHRO_RECORD needs an SK_RETURN_TO_EXTRA_DECK with color SYNCHRO before it")


def _check_prior_count_position(steps: list, where: str) -> None:
    """An SK_STAGE with "amount": "PER_PRIOR_COUNT" needs a step before it (the card-acting step it counts). So does an SK_DRAW
    with "count": "PRIOR", which draws the cards that step moved. So does an SK_CHANGE_LP "amount" PRIOR_OPP (PG38)."""
    # PG42 (Guardian Eatos): the linked-Equip cost is the first step of its entry, and there is at most one.
    names = [st.get("op") for st in steps if isinstance(st, dict)]
    if "SK_SEND_LINKED_EQUIP_TO_GY" in names and (names[0] != "SK_SEND_LINKED_EQUIP_TO_GY"
                                                  or names.count("SK_SEND_LINKED_EQUIP_TO_GY") > 1):
        raise SystemExit(f"{where}: SK_SEND_LINKED_EQUIP_TO_GY is the first step, at most one")
    for i, st in enumerate(steps):
        if (isinstance(st, dict) and st.get("op") == "SK_CHANGE_LP" and isinstance(st.get("amount"), dict)
                and st["amount"].get("from") == PRIOR_OPP_AMOUNT_FROM
                and not any(isinstance(p, dict) and p.get("op") in CARD_ACTING_STEP_OPS for p in steps[:i])):
            raise SystemExit(f"{where}: amount PRIOR_OPP needs a card-acting step before it (destroy, banish, discard, return, "
                             f"tribute or send)")
    for i, st in enumerate(steps):
        if (isinstance(st, dict) and st.get("op") == "SK_STAT_DELTA" and isinstance(st.get("amount"), dict)
                and st["amount"].get("from") == PRIOR_STAT_FROM
                and not any(isinstance(p, dict) and p.get("op") in CARD_ACTING_STEP_OPS for p in steps[:i])):
            raise SystemExit(f"{where}: amount PRIOR needs a card-acting step before it (destroy, banish, discard, return, "
                             f"tribute or send)")
    if steps and isinstance(steps[0], dict) and steps[0].get("amount") == PRIOR_COUNT_AMOUNT:
        raise SystemExit(f"{where}: amount PER_PRIOR_COUNT is not allowed on the first step; put a card-acting step "
                         f"(destroy, banish, discard, return or send) before it")
    for i, st in enumerate(steps):
        if isinstance(st, dict) and st.get("op") in PRIOR_COUNT_OPS and st.get("count") == DRAW_PRIOR_COUNT:
            if not any(isinstance(p, dict) and p.get("op") in CARD_ACTING_STEP_OPS for p in steps[:i]):
                raise SystemExit(f"{where}: {st['op']} count PRIOR needs a card-acting step before it (destroy, banish, "
                                 f"discard, return, tribute or send)")


def _check_highest_atk_step(step: dict, card_id: str) -> None:
    """A filter with highest_atk: SK_DESTROY on zone MONSTERS, no pick, no target (it reads all of who's monsters)."""
    where = f"scripts ({card_id}) {step.get('op')}"
    if step.get("op") != "SK_DESTROY" or step.get("zone") != "MONSTERS":
        raise SystemExit(f"{where}: highest_atk is only for SK_DESTROY with zone MONSTERS")
    if step.get("pick") is True or "target" in step:
        raise SystemExit(f"{where}: highest_atk takes no pick and no target")


def _sent_to_gy_bits(value, table: dict, key: str, where: str) -> int:
    """The bits of one "from" / "cause" value: a name or a list of names (any of them)."""
    names = value if isinstance(value, list) else [value]
    if not names or any(not isinstance(n, str) for n in names):
        raise SystemExit(f"{where}: {key} must be a name or a non-empty list of names, got {value!r}")
    if SENT_TO_GY_BOTH_CAUSE in names and len(names) > 1:
        raise SystemExit(f"{where}: {key} {SENT_TO_GY_BOTH_CAUSE!r} is one value (both bits), not a list item")
    bits = 0
    for n in names:
        if n not in table:
            raise SystemExit(f"{where}: {key} must be one of {sorted(table)}, got {n!r}")
        bits |= table[n]
    return bits


def _summon_tribute_count(s: dict) -> int:
    """The 0xC0 count of a summonMode byte: "tributes" (ON_SUMMON, exact) or "tributes_min" (ON_MY_SUMMON, at least); 0 = none."""
    return s.get("tributes", s.get("tributes_min", 0))


def _summon_tribute_info(s: dict, trigger: str, where: str) -> None:
    """"tributes" / "tributed_filter": ON_SUMMON only, with summon_mode TRIBUTE; the count is 1..3 and the filter takes
    static card-data keys only (the ANY_OF_KEYS of an any_of sub-filter: no zone, owner or id-set keys)."""
    if trigger != "ON_SUMMON":
        raise SystemExit(f"{where}: tributes and tributed_filter are only for ON_SUMMON, not {trigger}")
    if s.get("summon_mode") != "TRIBUTE":
        raise SystemExit(f"{where}: tributes and tributed_filter needs summon_mode TRIBUTE (a Tribute Summon), got "
                         f"{s.get('summon_mode', 'no summon_mode')!r}")
    if "tributes" in s:
        count = s["tributes"]
        if isinstance(count, bool) or not isinstance(count, int) or not 1 <= count <= SUMMON_TRIBUTE_MAX:
            raise SystemExit(f"{where}: tributes must be 1, 2 or 3, got {count!r}")
    if "tributed_filter" in s:
        filt = s["tributed_filter"]
        if not isinstance(filt, dict):
            raise SystemExit(f"{where}: tributed_filter must be a filter object, got {filt!r}")
        if not filt:
            raise SystemExit(f"{where}: tributed_filter must name at least one card-data key")
        bad = sorted(set(filt) - ANY_OF_KEYS)
        if bad:
            raise SystemExit(f"{where}: tributed_filter takes card-data keys only (no zone, owner or id-set keys); "
                             f"{bad} are not allowed. Allowed: {sorted(ANY_OF_KEYS)}")


def _summon_min_info(s: dict, trigger: str, where: str) -> None:
    """"tributes_min" (ON_MY_SUMMON only, summon_mode TRIBUTE): the Tribute Summon must have paid at least N units (1..3). It
    shares the summonMode 0xC0 bits with "tributes" (which is exact and ON_SUMMON only)."""
    if trigger not in MY_SUMMON_TRIGGERS:
        raise SystemExit(f"{where}: tributes_min is only for {sorted(MY_SUMMON_TRIGGERS)}, not {trigger}")
    if s.get("summon_mode") != "TRIBUTE":
        raise SystemExit(f"{where}: tributes_min needs summon_mode TRIBUTE (a Tribute Summon), got "
                         f"{s.get('summon_mode', 'no summon_mode')!r}")
    count = s["tributes_min"]
    if isinstance(count, bool) or not isinstance(count, int) or not 1 <= count <= SUMMON_TRIBUTE_MAX:
        raise SystemExit(f"{where}: tributes_min must be 1, 2 or 3, got {count!r}")
    if "tributes" in s:
        raise SystemExit(f"{where}: tributes_min and tributes are exclusive")


def _summon_from_info(s: dict, trigger: str, where: str) -> None:
    """"summon_from" (ON_SUMMON only, summon_mode SPECIAL): one of HAND, DECK or GRAVEYARD (the zone the Special Summon came from).
    A Special Summon that does not name its source (an unlisted path) matches no row with it."""
    if trigger != "ON_SUMMON":
        raise SystemExit(f"{where}: summon_from is only for ON_SUMMON, not {trigger}")
    if s.get("summon_mode") != "SPECIAL":
        raise SystemExit(f"{where}: summon_from needs summon_mode SPECIAL, got {s.get('summon_mode', 'no summon_mode')!r}")
    if s["summon_from"] not in SUMMON_FROM_BITS:
        raise SystemExit(f"{where}: summon_from must be one of {sorted(SUMMON_FROM_BITS)}, got {s['summon_from']!r}")


def _summon_from_bits(s: dict) -> int:
    """The summonMode 0xE0 bits of an ON_SUMMON row's "summon_from" (0 for a row without the key)."""
    return SUMMON_FROM_BITS[s["summon_from"]] if "summon_from" in s else 0


# INF10 (TRAP_ON_CARD_SENT_TO_GY): "own_gy": true reads the copies of the sent card's own controller (not the opponent's, not either
# side); "cause": "DESTROYED" takes only a destruction (EFFECT_EVENT_SENT_BY_DESTROY: Duel_DestroyZone or a battle destroy), not a
# tribute, a discard or a cost. Both are summonMode bits (EFFECT_EVENT_SENT_TRAP_OWN_GY_ROW 0x80, _TRAP_DESTROYED_ROW 0x08).
TRAP_CAUSE_DESTROYED = "DESTROYED"
TRAP_OWN_GY_ROW_BIT = 0x80
TRAP_DESTROYED_ROW_BIT = 0x08


def _trap_sent_to_gy_check(s: dict, trigger: str, where: str) -> None:
    if trigger != "TRAP_ON_CARD_SENT_TO_GY":
        raise SystemExit(f"{where}: own_gy and cause (DESTROYED) are for TRAP_ON_CARD_SENT_TO_GY only, not {trigger}")
    if "from" in s:
        raise SystemExit(f"{where}: from is refused on TRAP_ON_CARD_SENT_TO_GY (the card's zone is the field for every send)")
    if "own_gy" in s and (s["own_gy"] is not True or "to_opp_gy" in s):
        raise SystemExit(f"{where}: own_gy takes true, and is exclusive with to_opp_gy")
    if "cause" in s and s["cause"] != TRAP_CAUSE_DESTROYED:
        raise SystemExit(f"{where}: cause on TRAP_ON_CARD_SENT_TO_GY takes {TRAP_CAUSE_DESTROYED!r} only, got {s['cause']!r}")


# INF10 (ON_BATTLE_DESTROYED): "as_defender": true runs the row only when the destroyed monster was the defender (summonMode bit
# EFFECT_EVENT_ROW_AS_DEFENDER 0x01; the event flag is set by battle_damage_hooks.c). Gravekeeper's Nobleman.
AS_DEFENDER_ROW_BIT = 0x01


def _as_defender_check(s: dict, trigger: str, where: str) -> None:
    if trigger != "ON_BATTLE_DESTROYED" or s["as_defender"] is not True:
        raise SystemExit(f"{where}: as_defender takes true, on ON_BATTLE_DESTROYED only, got {s['as_defender']!r} on {trigger}")


# INF11 (TRAP_ON_CARD_SENT_TO_GY "copy"): "SET" is a Normal Trap's Set copy (no stays_on_field: the Set copy is the one run,
# Snake Whistle); "FACE_UP" is a continuous Trap's face-up copy only (stays_on_field, own_gy: Backfire). A FACE_UP copy is read by
# TrapEventCopy with EFFECT_FLAG_FACE_UP_COPY_ONLY, and only the own_gy path reads it.
SENT_TO_GY_COPY_VALUES = ("SET", "FACE_UP")


def _trap_sent_to_gy_copy_check(s: dict, where: str) -> None:
    if s.get("copy") not in SENT_TO_GY_COPY_VALUES:
        raise SystemExit(f"{where}: copy on {SENT_TO_GY_COPY_TRIGGER} takes SET or FACE_UP, got {s.get('copy')!r}")
    if s["copy"] == "SET" and s.get("stays_on_field"):
        raise SystemExit(f"{where}: copy SET on {SENT_TO_GY_COPY_TRIGGER} is a Normal Trap's Set copy (no stays_on_field)")
    if s["copy"] == "FACE_UP" and not (s.get("stays_on_field") and s.get("own_gy") is True):
        raise SystemExit(f"{where}: copy FACE_UP on {SENT_TO_GY_COPY_TRIGGER} needs stays_on_field and own_gy true")


def _trap_sent_to_gy_mode(s: dict) -> int:
    mode = 0
    if s.get("own_gy") is True:
        mode |= TRAP_OWN_GY_ROW_BIT
    if s.get("cause") == TRAP_CAUSE_DESTROYED:
        mode |= TRAP_DESTROYED_ROW_BIT
    return mode


def _sent_to_gy_mode(s: dict, where: str) -> int:
    """The summonMode byte of an ON_SENT_TO_GY row: from bits | cause bits (0 for a row with neither key)."""
    mode = 0
    if "from" in s:
        mode |= _sent_to_gy_bits(s["from"], SENT_TO_GY_FROM_BITS, "from", where)
    if "cause" in s:
        mode |= _sent_to_gy_bits(s["cause"], SENT_TO_GY_CAUSE_BITS, "cause", where)
    if "was_face_down" in s:
        if s["was_face_down"] is not True:
            raise SystemExit(f"{where}: was_face_down must be true, got {s['was_face_down']!r}")
        mode |= SENT_TO_GY_FACE_DOWN_BIT
    return mode


def _check_graveyard_trigger_steps(steps: list, trigger: str, where: str) -> None:
    """A GY_STANDBY / GY_END_PHASE entry runs once per Graveyard copy, and each copy's Graveyard position is found before its
    steps run. A step that takes a card out of a Graveyard (SK_BANISH, SK_ADD_FROM_GY, a GRAVEYARD zone or from) would shift
    the positions of the copies still to be checked, so it is refused for now. Adding a card to a Graveyard (SK_MILL,
    SK_DISCARD) is allowed: the new card goes on top, above every position already found."""
    for st in steps:
        op = st.get("op")
        if op in ("SK_BANISH", "SK_ADD_FROM_GY"):
            raise SystemExit(f"{where}: {op} takes cards out of a Graveyard; a {trigger} entry runs per Graveyard copy and "
                             f"cannot use it yet")
        sources = []
        for key in ("zone", "from"):
            value = st.get(key)
            sources += [value] if isinstance(value, str) else (value if isinstance(value, list) else [])
        if "GRAVEYARD" in sources:
            raise SystemExit(f"{where}: a GRAVEYARD zone or from in {op} takes cards out of a Graveyard; a {trigger} "
                             f"entry runs per Graveyard copy and cannot use it yet")


def _expand_trigger_entry(s: dict, where: str) -> dict:
    """Normalised copy of a trigger entry: effective kind, SHOW_TEXT / SK_DESTROY_SELF / END added."""
    unknown = set(s) - TRIGGER_ENTRY_KEYS
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")

    trigger = s["trigger"]
    if trigger not in TRIGGER_SPECS:
        raise SystemExit(f"{where}: trigger {trigger!r} is not one of "
                         f"{sorted(TRIGGER_SPECS) + [RULE_TRIGGER]}")
    spec = TRIGGER_SPECS[trigger]

    for key in ("opt", "show_text", "stays_on_field", "fires_without_target"):
        if key in s and not isinstance(s[key], bool):
            raise SystemExit(f"{where}: {key} must be true or false")
    if "fires_without_target" in s and trigger not in GATED_TRIGGERS:
        raise SystemExit(f"{where}: fires_without_target is only for the gated triggers {sorted(GATED_TRIGGERS)}; "
                         f"{trigger} has no target gate to skip")
    if "optional" in s:
        _check_optional_row(s, trigger, where)
    _check_attack_window_keys(s, trigger, where)
    # PG31 (Exchange of the Spirit), INF20 (Destiny HERO - Disk Commander): "once_per_duel" true on any entry: the
    # controller runs it once per Duel (EFFECT_FLAG_ONCE_PER_DUEL, effect_once_per_duel.c). The mark is per script entry
    # and per fixed duelist (EffectOptKey), so two entries never block each other.
    if "once_per_duel" in s:
        if s["once_per_duel"] is not True:
            raise SystemExit(f"{where}: once_per_duel must be true (got {s['once_per_duel']!r} on {trigger})")
    if TURN_KEY in s:
        # PG21: "turn": "BOTH" (Ectoplasmer) fires the End Phase row on either side: the owner is a face-up Spell or Trap on
        # either backrow (the row's own card stays on the field, from its ACTIVATE entry).
        if trigger != "ON_END_PHASE" or s[TURN_KEY] != TURN_BOTH:
            raise SystemExit(f"{where}: turn BOTH is only for trigger ON_END_PHASE, got {s[TURN_KEY]!r} on {trigger}")
        if s.get("kind") not in ("SPELL", "TRAP"):
            raise SystemExit(f"{where}: turn BOTH needs kind SPELL or TRAP (a face-up copy on either backrow)")
    if BATTLE_POSITION_KEY in s:
        if trigger != "ON_BATTLE_DESTROYS" or s[BATTLE_POSITION_KEY] != BATTLE_POSITION_DEFENSE:
            raise SystemExit(f"{where}: battle_position DEFENSE is only for trigger ON_BATTLE_DESTROYS, got "
                             f"{s[BATTLE_POSITION_KEY]!r} on {trigger}")
    if "stays_on_field" in s and trigger not in STAYS_ON_FIELD_TRIGGERS:
        raise SystemExit(f"{where}: stays_on_field is only for trigger ACTIVATE, TRAP_ON_ATTACK or a "
                         f"TRAP_ON_* trap event")
    if trigger == SPELL_IGNITION_TRIGGER and not s.get("stays_on_field", False):
        raise SystemExit(f"{where}: SPELL_IGNITION needs stays_on_field true (a face-up Continuous Spell)")
    if "copy" in s and trigger not in DRAW_TRAP_TRIGGERS and not (trigger == "TRAP_ON_OPP_TURN_START" and s.get("copy") == "SET"):
        if trigger == SENT_TO_GY_COPY_TRIGGER:
            _trap_sent_to_gy_copy_check(s, where)
        else:
            raise SystemExit(f"{where}: copy is only for {sorted(DRAW_TRAP_TRIGGERS)}, and TRAP_ON_OPP_TURN_START with SET, not {trigger}")
    if trigger in DRAW_TRAP_TRIGGERS:
        if s.get("copy") not in COPY_VALUES:
            raise SystemExit(f"{where}: trigger {trigger} needs copy SET or FACE_UP (which copy of the trap runs the row), "
                             f"got {s.get('copy')!r}")
        # PG28 (Drop Off): a SET copy may leave the field after its one run (no stays_on_field): the Set trap is the one-shot.
        if not s.get("stays_on_field", False) and s.get("copy") != "SET":
            raise SystemExit(f"{where}: trigger {trigger} needs stays_on_field true (the trap stays face-up after a draw), "
                             f"or copy SET (a Set trap that leaves the field after its run)")
    if trigger == "TRAP_ON_MY_DISCARD" and not s.get("stays_on_field", False):
        raise SystemExit(f"{where}: TRAP_ON_MY_DISCARD needs stays_on_field true (the trap stays face-up after its first discard, "
                         f"and every later discard of its controller runs it)")
    if trigger == "TRAP_ON_MY_STANDBY" and not s.get("stays_on_field", False):
        raise SystemExit(f"{where}: TRAP_ON_MY_STANDBY needs stays_on_field true (it fires only while the "
                         f"trap is face-up)")
    if SUMMON_TRIBUTE_KEYS & set(s):
        _summon_tribute_info(s, trigger, where)
    if "tributes_min" in s:
        _summon_min_info(s, trigger, where)
    if "summon_from" in s:
        _summon_from_info(s, trigger, where)
    if "summon_mode" in s:
        if trigger not in SUMMON_MODE_TRIGGERS:
            raise SystemExit(f"{where}: summon_mode is only for {sorted(SUMMON_MODE_TRIGGERS)}, not {trigger}")
        if s["summon_mode"] not in SUMMON_MODE_BITS:
            raise SystemExit(f"{where}: summon_mode must be one of {sorted(SUMMON_MODE_BITS)}, got "
                             f"{s['summon_mode']!r}")
    if "normal_draw" in s:
        # PG28 (Drop Off): the opponent's Draw Phase normal draw only (the Draw Phase draw, not an effect's draw in that phase).
        if trigger != "TRAP_ON_OPP_DRAW" or s["normal_draw"] is not True:
            raise SystemExit(f"{where}: normal_draw (true) is only for trigger TRAP_ON_OPP_DRAW, got {trigger!r}")
    if "flip_summon" in s:
        if trigger != "ON_FLIP" or s["flip_summon"] is not True:
            raise SystemExit(f"{where}: flip_summon (true) is only for trigger ON_FLIP, got {trigger!r}")
    if "decider" in s:
        if s["decider"] == DECIDER_OPP:
            if trigger != "ON_SUMMON" or s.get("optional") is not True:
                raise SystemExit(f"{where}: decider {DECIDER_OPP} needs trigger ON_SUMMON with optional true, "
                                 f"got trigger {trigger!r}")
        elif s["decider"] == DECIDER_EVENT_OWNER:
            # PG44 (Pandemonium): the owner of the sent card (the event's controller) is asked whether to add the Archfiend.
            if trigger != "ON_ANY_SENT_TO_GY" or s.get("optional") is not True:
                raise SystemExit(f"{where}: decider {DECIDER_EVENT_OWNER} needs trigger ON_ANY_SENT_TO_GY with optional true, "
                                 f"got trigger {trigger!r}")
        elif trigger != "ON_ANY_SPELL" or s.get("optional") is not True or s["decider"] != DECIDER_EVENT_CONTROLLER:
            raise SystemExit(f"{where}: decider {DECIDER_EVENT_CONTROLLER} needs trigger ON_ANY_SPELL with optional true, "
                             f"got trigger {trigger!r}, decider {s['decider']!r}")
    if "to_opp_gy" in s:
        # PG30 (Coffin Seller): the send went to the Graveyard of the duelist the copy's controller opposes (the monster's owner).
        if trigger != "TRAP_ON_CARD_SENT_TO_GY" or s["to_opp_gy"] is not True:
            raise SystemExit(f"{where}: to_opp_gy takes true, on TRAP_ON_CARD_SENT_TO_GY only, got {s['to_opp_gy']!r} on {trigger}")
    if "as_defender" in s:
        _as_defender_check(s, trigger, where)
    if "own_gy" in s or ("cause" in s and trigger == "TRAP_ON_CARD_SENT_TO_GY"):
        _trap_sent_to_gy_check(s, trigger, where)
    elif SENT_TO_GY_KEYS & set(s):
        if trigger not in SENT_TO_GY_TRIGGERS:
            raise SystemExit(f"{where}: from / cause are only for {SENT_TO_GY_TRIGGER} (and ON_ANY_SENT_TO_GY), not {trigger}")
        _sent_to_gy_mode(s, where)
    if "who" in s and trigger not in LP_WHO_TRIGGERS:
        raise SystemExit(f"{where}: who (a trigger key) is only for {sorted(LP_WHO_TRIGGERS)}, not {trigger}")
    if trigger in LP_WHO_TRIGGERS:
        if s.get("who") not in LP_WHO_VALUES:
            raise SystemExit(f"{where}: trigger {trigger} needs who SELF or OPP (the duelist whose LP changed), got "
                             f"{s.get('who')!r}")
    if "event_filter" in s:
        if trigger not in EVENT_FILTER_TRIGGERS:
            raise SystemExit(f"{where}: event_filter is only for {sorted(EVENT_FILTER_TRIGGERS)}, not {trigger}")
        ef = s["event_filter"]
        if not isinstance(ef, dict) or "card_kind" not in ef:
            raise SystemExit(f"{where}: event_filter must be a filter object with card_kind (MONSTER, SPELL, TRAP or "
                             f"SPELL_OR_TRAP)")

    if spec.kind_rule == "CARD":
        if s.get("kind") not in ("SPELL", "TRAP"):
            raise SystemExit(f"{where}: trigger ACTIVATE needs kind SPELL or TRAP")
        kind = s["kind"]
    elif spec.kind_rule == "TRAP":
        if s.get("kind", "TRAP") != "TRAP":
            raise SystemExit(f"{where}: trigger {trigger} is for Trap cards; kind must be TRAP")
        kind = "TRAP"
        color = _card_color(s["cardId"], where)
        if color != "TRAP_CARD":
            shown = color or "card without a color"
            raise SystemExit(f"{where}: trigger {trigger} is for Trap cards; {s['cardId']} is a {shown}")
    elif spec.kind_rule == "FORCED":
        kind = spec.forced_kind  # a manifest kind is ignored for IGNITION / PERMANENT
    else:
        kind = s.get("kind", "PERMANENT")
        if kind not in MANIFEST_TRIGGER_KINDS:
            raise SystemExit(f"{where}: trigger {trigger} takes kind "
                             f"{sorted(MANIFEST_TRIGGER_KINDS)}, got {kind!r}")
        if trigger in SPELL_EQUIP_TRIGGERS:
            if kind != "SPELL" or not s.get("stays_on_field", False):
                raise SystemExit(f"{where}: trigger {trigger} is for a face-up Continuous Spell (kind SPELL, "
                                 f"stays_on_field true), got kind {kind!r}")
        if trigger in MY_SUMMON_TRIGGERS:
            if kind not in ("SPELL", "TRAP") or not s.get("stays_on_field", False):
                raise SystemExit(f"{where}: trigger {trigger} is for a face-up Spell or Trap (kind SPELL or TRAP, "
                                 f"stays_on_field true), got kind {kind!r}")
        if trigger in MONSTER_EVENT_TRIGGERS:
            color = _card_color(s["cardId"], where)
            if color in NON_MONSTER_COLORS or color == "":
                shown = color or "card without a color"
                raise SystemExit(f"{where}: trigger {trigger} is for monsters; {s['cardId']} is a {shown}")

    steps = s.get("steps", [])
    if not isinstance(steps, list) or not all(isinstance(st, dict) for st in steps):
        raise SystemExit(f"{where}: steps must be a list of objects")
    # PG21: the turn-player values need the row's "turn": "BOTH" (an End Phase row on either side).
    for st in steps:
        if st.get("who") in TURN_PLAYER_WHO:
            if st.get("op") not in TURN_PLAYER_OPS or trigger != "ON_END_PHASE" or s.get(TURN_KEY) != TURN_BOTH:
                raise SystemExit(f"{where}: who {st['who']} needs an ON_END_PHASE entry with turn BOTH and SK_CHANGE_LP or "
                                 f"SK_TRIBUTE")
        if st.get("op") == "SK_TIMED_LOCK" and trigger not in TIMED_LOCK_TRIGGERS:
            raise SystemExit(f"{where}: SK_TIMED_LOCK is only for an ACTIVATE or IGNITION entry, not {trigger}")
    _pg25_entry_order(steps, where)
    _last_target_destroy_order(steps, where)
    _pg37_entry_order(steps, where)
    _pg44_entry_checks(s, trigger, steps, where)
    # PG21: a DIE amount reads the run's roll, so an SK_ROLL_DIE must come first in the entry.
    rolled = False
    for st in steps:
        if st.get("op") == "SK_ROLL_DIE":
            rolled = True
        amount = st.get("amount")
        if isinstance(amount, dict) and amount.get("from") == DIE_AMOUNT_FROM and not rolled:
            raise SystemExit(f"{where}: amount DIE needs an SK_ROLL_DIE step before it in the same entry")
    _check_prior_count_position(steps, where)
    _check_coin_branches(steps, where)
    ops = [st.get("op") for st in steps]
    if "END" in ops:
        raise SystemExit(f"{where}: END is appended by the generator; remove it")
    if "SK_NEGATE_ATTACK" in ops and trigger != "TRAP_ON_ATTACK":
        raise SystemExit(f"{where}: SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry")
    if "SK_CHOICE" in ops and not (trigger == "ACTIVATE" and kind == "SPELL"):
        raise SystemExit(f"{where}: SK_CHOICE is only valid in an ACTIVATE SPELL entry")
    if "SK_WIN_COUNTDOWN" in ops and not (trigger == "ACTIVATE" and kind == "SPELL"):
        raise SystemExit(f"{where}: SK_WIN_COUNTDOWN is only valid in an ACTIVATE SPELL entry")
    for pg20_op in sorted(PG20_ACTIVATE_OPS.intersection(ops)):
        if trigger != "ACTIVATE":
            raise SystemExit(f"{where}: {pg20_op} is only valid in an ACTIVATE entry (a Spell or a manual Trap)")
    if trigger in GY_TRIGGERS:
        _check_graveyard_trigger_steps(steps, trigger, where)
    for st in steps:
        _check_target_for_trigger(st, trigger, where)
        if st.get("op") == "SK_ATK_SCALE" and st.get("target") == ATTACKER_TARGET:
            if trigger not in ATK_SCALE_ATTACKER_TRIGGERS:
                raise SystemExit(f"{where}: SK_ATK_SCALE with target {ATTACKER_TARGET} is only valid in a "
                                 f"TRAP_ON_ATTACK entry")
            if not s.get("stays_on_field", False):
                raise SystemExit(f"{where}: SK_ATK_SCALE with target {ATTACKER_TARGET} needs stays_on_field true "
                                 f"(the change ends when this card leaves the field)")
    battled_keys = [k for k in BATTLED_KEY_BITS if k in s]
    for key in battled_keys:
        if trigger != "ON_BATTLED":
            raise SystemExit(f"{where}: {key} is only for trigger ON_BATTLED, not {trigger}")
        if s[key] is not True:
            raise SystemExit(f"{where}: {key} must be true (leave the key out to ignore it), got {s[key]!r}")
    for st in steps:
        if ("this_card" in st and st.get("op") in THIS_CARD_OPS and trigger != THIS_CARD_OPS[st["op"]]
                and not (st["op"] == "SK_RETURN_TO_HAND" and trigger == "IGNITION")):
            raise SystemExit(f"{where}: {st['op']} this_card is only for trigger {THIS_CARD_OPS[st['op']]}, not {trigger}")
    if "timing" in s:
        if trigger != "ON_ATTACKED":
            raise SystemExit(f"{where}: timing is only for trigger ON_ATTACKED, not {trigger}")
        if s["timing"] not in ATTACK_TIMINGS:
            raise SystemExit(f"{where}: timing {s['timing']!r} is not one of {list(ATTACK_TIMINGS)}")
    for idx, st in enumerate(steps):
        if st.get("op") == "SK_ATK_SCALE" and st.get("factor") == "ZERO" and st.get("target") != ATK_ZERO_TARGET:
            raise SystemExit(f"{where}: factor ZERO is only for target {ATK_ZERO_TARGET} (the battle's attacker)")
    if "SK_BIND" in ops:
        binds = [st for st in steps if st.get("op") == "SK_BIND"]
        event_binds = [st for st in binds if EVENT_TARGET in st.values()]
        picked_binds = [st for st in binds if st.get("target") == PICKED_TARGET]
        # INF20 (Instant Fusion): "binder": false is a monster lock on the LAST CARD; it needs an ACTIVATE SPELL that leaves the field.
        for st in binds:
            if st.get("binder") is False:
                if st.get("target") != LAST_CARD_TARGET or len(binds) != 1:
                    raise SystemExit(f"{where}: binder false is only for one SK_BIND with target {LAST_CARD_TARGET}")
                if trigger != "ACTIVATE" or kind != "SPELL" or s.get("stays_on_field", False):
                    raise SystemExit(f"{where}: binder false needs an ACTIVATE SPELL without stays_on_field (no binder card)")
        if event_binds and len(event_binds) != len(binds):
            raise SystemExit(f"{where}: an SK_BIND with target {EVENT_TARGET} cannot share an entry with a binder bind")
        if picked_binds:
            # B1: the target is the run's pick, so an SK_STAT_DELTA pick must come before the bind in this entry. Its one until
            # decides the trigger: END_OF_TURN is a Spell binder that resolves (as PG18), TARGET_LEAVES a monster lock (IGNITION).
            if len(picked_binds) != len(binds):
                raise SystemExit(f"{where}: an SK_BIND with target {PICKED_TARGET} cannot share an entry with another bind")
            bind_at = steps.index(picked_binds[0])
            if not any(st.get("op") == "SK_STAT_DELTA" and st.get("pick") is True for st in steps[:bind_at]):
                raise SystemExit(f"{where}: SK_BIND target {PICKED_TARGET} needs an SK_STAT_DELTA pick before it")
            if len(picked_binds) != 1:
                raise SystemExit(f"{where}: one SK_BIND with target {PICKED_TARGET} per entry")
            until = picked_binds[0].get("until")
            if until == "TARGET_LEAVES" and trigger != "IGNITION":
                raise SystemExit(f"{where}: until TARGET_LEAVES is a monster lock; it needs trigger IGNITION, got {trigger!r}")
            if until == "END_OF_TURN" and not (trigger == "ACTIVATE" and kind == "SPELL" and not s.get("stays_on_field", False)):
                raise SystemExit(f"{where}: target {PICKED_TARGET} until END_OF_TURN needs an ACTIVATE SPELL without stays_on_field")
        elif event_binds:
            # PG23 (Harpie Lady #3): the event card's monster lock; no binder card, so no stays_on_field and no kind.
            if trigger != "ON_BATTLED" or len(binds) != 1:
                raise SystemExit(f"{where}: SK_BIND target {EVENT_TARGET} needs trigger ON_BATTLED and one SK_BIND step")
        elif any("until" in st for st in binds):
            if any(st.get("until") != "END_OF_TURN" for st in binds if "until" in st):
                raise SystemExit(f"{where}: SK_BIND until must be END_OF_TURN")
        if picked_binds or event_binds:
            pass
        elif binds and all("until" in st for st in binds) and trigger == "TRAP_ON_ATTACK":
            pass  # a Trap binder that resolves: its END_OF_TURN binding outlives it (EffectBind_OnTurnBoundary)
        elif (binds and all("until" in st for st in binds) and trigger == "ACTIVATE" and kind == "SPELL"
              and not s.get("stays_on_field", False)):
            pass  # PG18 (Inferno Fire Blast): a Spell binder that resolves; its END_OF_TURN binding outlives it, as a Trap's does
        elif trigger != "ACTIVATE" or not s.get("stays_on_field", False):
            raise SystemExit(f"{where}: SK_BIND needs trigger ACTIVATE with stays_on_field true "
                             f"(the binder stays face-up), or trigger TRAP_ON_ATTACK with until END_OF_TURN")
        elif s.get("kind") != "SPELL":
            raise SystemExit(f"{where}: SK_BIND needs kind SPELL")
    if "SK_EQUIP" in ops:
        if len(steps) != 1:
            raise SystemExit(f"{where}: SK_EQUIP must be the entry's only step")
        if trigger != "ACTIVATE" or kind != "SPELL" or not s.get("stays_on_field", False):
            raise SystemExit(f"{where}: SK_EQUIP needs trigger ACTIVATE, kind SPELL and stays_on_field true "
                             f"(the Spell stays face-up on the monster it equips)")
    if "SK_BANISH_SELF_FROM_GY" in ops or trigger == GY_IGNITION_TRIGGER:
        _check_gy_ignition(s, trigger, steps, where)
    if "SK_DISCARD_SELF" in ops or trigger == HAND_IGNITION_TRIGGER:
        _check_hand_ignition(s, trigger, steps, where)
    for defusion_op in ("SK_RETURN_TO_EXTRA_DECK", "SK_SPECIAL_SUMMON_MATERIALS"):
        # B3: SK_RETURN_TO_EXTRA_DECK "this_card" is the monster's own End Phase return (THIS_CARD_OPS), not the De-Fusion.
        if defusion_op in ops and not (defusion_op == "SK_RETURN_TO_EXTRA_DECK" and _is_this_card_step(steps, defusion_op)):
            _check_defusion_entry(s, defusion_op, trigger, steps, s["cardId"])
    if "SK_FUSION_SUMMON" in ops:
        if trigger != "ACTIVATE" or kind != "SPELL":
            raise SystemExit(f"{where}: SK_FUSION_SUMMON needs trigger ACTIVATE and kind SPELL")
        if s.get("stays_on_field", False):
            raise SystemExit(f"{where}: SK_FUSION_SUMMON needs no stays_on_field (the Spell is used up)")

    if trigger == "ACTIVATE" and s.get("kind") == "TRAP":
        _check_manual_trap_card(s["cardId"], where)  # after the op checks, so their messages come first
    auto_show = s.get("show_text", True) and trigger != "PERMANENT"
    auto_destroy = trigger in STAYS_ON_FIELD_TRIGGERS and not s.get("stays_on_field", False)
    if auto_show and ops[:1] == ["SHOW_TEXT"]:
        raise SystemExit(f"{where}: SHOW_TEXT is prepended by the generator; remove it "
                         f"or set show_text false")
    if auto_destroy and "SK_DESTROY_SELF" in ops:
        raise SystemExit(f"{where}: SK_DESTROY_SELF is appended by the generator; "
                         f"use stays_on_field for a continuous card")

    prefix = [{"op": "SHOW_TEXT"}] if auto_show else []
    suffix = ([{"op": "SK_DESTROY_SELF"}] if auto_destroy else []) + [{"op": "END"}]
    return {
        "cardId": s["cardId"],
        "kind": kind,
        "meta": s.get("meta", "NONE"),
        "steps": prefix + steps + suffix,
        "canActivate": s.get("canActivate"),
        "afterSteps": s.get("afterSteps"),
        "_while": _while_value(s["while"], where) if "while" in s else None,
        "_trigger": trigger,
        "_event_filter": s.get("event_filter"),
        "_tributed_filter": s.get("tributed_filter"),
        "_summon_mode": (SUMMON_MODE_BITS[s["summon_mode"]] + (_summon_tribute_count(s) << SUMMON_TRIBUTE_SHIFT)
                         + _summon_from_bits(s)
                         if "summon_mode" in s
                         else _sent_to_gy_mode(s, where) if trigger in SENT_TO_GY_TRIGGERS
                         else _battled_row_bits(s, trigger) if trigger == "ON_BATTLED"
                         else _trap_sent_to_gy_mode(s) if trigger == "TRAP_ON_CARD_SENT_TO_GY" and ("own_gy" in s or "cause" in s)
                         else AS_DEFENDER_ROW_BIT if s.get("as_defender") is True
                         else TO_OPP_GY_ROW_BIT if s.get("to_opp_gy") else
                         FLIP_SUMMON_ROW_BIT if s.get("flip_summon") else
                         BATTLE_POSITION_ROW_BIT if BATTLE_POSITION_KEY in s else 0),
        "_decider": s.get("decider") in (DECIDER_EVENT_CONTROLLER, DECIDER_EVENT_OWNER),
        "_decider_opp": s.get("decider") == DECIDER_OPP,
        "_who": s.get("who"),
        "_turn": s.get(TURN_KEY),
        "_stays": bool(s.get("stays_on_field", False)),
        "_fires": bool(s.get("fires_without_target", False)),
        "_optional": bool(s.get("optional", False)),
        "_prompt": bool(s.get("prompt", False)),
        "_negates": bool(s.get("negates_attack", False)),
        "_attacker_tribute": bool(s.get("attacker_tribute_summoned", False)),
        "_once": bool(s.get("once_per_duel", False)),
        "_copy": s.get("copy"),
        "_normal_draw": bool(s.get("normal_draw", False)),
        "_after": s.get("timing") == "AFTER_DAMAGE",
        "_opt": (bool(s.get("opt", spec.opt)) if trigger in OPT_OVERRIDABLE_TRIGGERS
                 else bool(s.get("opt", False)) or spec.opt),
    }


def _check_gy_ignition(s: dict, trigger: Optional[str], steps: list, where: str) -> None:
    """GY_IGNITION (the card activates from its own Graveyard): SK_BANISH_SELF_FROM_GY is its cost, so it is the entry's
    first step and at most one; it is valid in no other entry. (stays_on_field and fires_without_target are refused for every
    trigger that does not take them, before this check.)"""
    banish = [i for i, st in enumerate(steps) if st.get("op") == "SK_BANISH_SELF_FROM_GY"]
    if trigger != GY_IGNITION_TRIGGER:
        if banish:
            raise SystemExit(f"{where}: SK_BANISH_SELF_FROM_GY is only valid in a {GY_IGNITION_TRIGGER} entry, not {trigger}")
        return
    if len(banish) > 1:
        raise SystemExit(f"{where}: SK_BANISH_SELF_FROM_GY may appear at most once in a {GY_IGNITION_TRIGGER} entry")
    if banish and banish[0] != 0:
        raise SystemExit(f"{where}: SK_BANISH_SELF_FROM_GY must be the first step of a {GY_IGNITION_TRIGGER} entry (the cost)")


def _check_hand_ignition(s: dict, trigger: Optional[str], steps: list, where: str) -> None:
    """HAND_IGNITION (the card activates from its owner's hand): SK_DISCARD_SELF is its cost, so it is the entry's first step
    and at most one; it is valid in no other entry."""
    discard = [i for i, st in enumerate(steps) if st.get("op") == "SK_DISCARD_SELF"]
    if trigger != HAND_IGNITION_TRIGGER:
        if discard:
            raise SystemExit(f"{where}: SK_DISCARD_SELF is only valid in a {HAND_IGNITION_TRIGGER} entry, not {trigger}")
        return
    if len(discard) > 1:
        raise SystemExit(f"{where}: SK_DISCARD_SELF may appear at most once in a {HAND_IGNITION_TRIGGER} entry")
    if discard and discard[0] != 0:
        raise SystemExit(f"{where}: SK_DISCARD_SELF must be the first step of a {HAND_IGNITION_TRIGGER} entry (the cost)")


def render_hand_ignition_table(scripts: list[dict], card_ids: dict[str, int]) -> list[str]:
    """Lines for sEffectHandIgnitionRows and EFFECT_HAND_IGNITION_ROW_COUNT: one { cardId } per card with a HAND_IGNITION
    entry, sorted by cardId (Effect_HasHandIgnition binary-searches it). The rows are the manifest's own entries."""
    rows: list[tuple[int, str]] = []
    for idx, s in enumerate(scripts):
        if s.get("trigger") != HAND_IGNITION_TRIGGER:
            continue
        card = s["cardId"]
        rows.append((_card_value(card, card_ids, f"scripts[{idx}] ({card}) {HAND_IGNITION_TRIGGER}"), card))
    cards = [c for _, c in rows]
    if len(set(cards)) != len(cards):
        raise SystemExit(f"{HAND_IGNITION_TRIGGER}: a card has more than one HAND_IGNITION entry: "
                         f"{sorted(set(c for c in cards if cards.count(c) > 1))}")
    rows.sort(key=lambda r: r[0])
    lines = [
        "/* HAND_IGNITION rows: one row per card with a HAND_IGNITION entry (it activates from its owner's hand), sorted by cardId. "
        "Read by Effect_HasHandIgnition (effect.c) and hand_ignition.c. */",
        "static const struct EffectHandIgnitionRow sEffectHandIgnitionRows[] "
        "__attribute__((section(\".text\"))) = {",
    ]
    if not rows:
        lines.append("  { CARD_NONE }, /* placeholder: the manifest has no HAND_IGNITION entries */")
    for value, card in rows:
        lines.append(f"  {{ {card} }},")
    lines.append("};")
    lines.append(f"#define EFFECT_HAND_IGNITION_ROW_COUNT {len(rows)}")
    lines.append("")
    return lines


def render_gy_ignition_table(scripts: list[dict], card_ids: dict[str, int]) -> list[str]:
    """Lines for sEffectGyIgnitionRows and EFFECT_GY_IGNITION_ROW_COUNT: one { cardId } per card with a GY_IGNITION entry,
    sorted by cardId (Effect_HasGyIgnition binary-searches it). The rows are the manifest's own entries (not expanded)."""
    rows: list[tuple[int, str]] = []
    for idx, s in enumerate(scripts):
        if s.get("trigger") != GY_IGNITION_TRIGGER:
            continue
        card = s["cardId"]
        rows.append((_card_value(card, card_ids, f"scripts[{idx}] ({card}) {GY_IGNITION_TRIGGER}"), card))
    cards = [c for _, c in rows]
    if len(set(cards)) != len(cards):
        raise SystemExit(f"{GY_IGNITION_TRIGGER}: a card has more than one GY_IGNITION entry: "
                         f"{sorted(set(c for c in cards if cards.count(c) > 1))}")
    rows.sort(key=lambda r: r[0])
    lines = [
        "/* GY_IGNITION rows: one row per card with a GY_IGNITION entry (it activates from its own Graveyard), sorted by cardId. "
        "Read by Effect_HasGyIgnition (effect.c) and GyIgnition_TryAt (gy_ignition.c). */",
        "static const struct EffectGyIgnitionRow sEffectGyIgnitionRows[] "
        "__attribute__((section(\".text\"))) = {",
    ]
    if not rows:
        lines.append("  { CARD_NONE }, /* placeholder: the manifest has no GY_IGNITION entries */")
    for value, card in rows:
        lines.append(f"  {{ {card} }},")
    lines.append("};")
    lines.append(f"#define EFFECT_GY_IGNITION_ROW_COUNT {len(rows)}")
    lines.append("")
    return lines


_CARD_COLORS: Optional[dict[str, str]] = None


def _card_color(card: str, where: str) -> str:
    """The "color" of card in tools/card_data_manifest.json (read once)."""
    global _CARD_COLORS
    if _CARD_COLORS is None:
        data = json.loads(CARD_DATA_MANIFEST.read_text(encoding="utf-8"))
        _CARD_COLORS = {c["card_const"]: c.get("color", "") for c in data.get("cards", [])
                        if "card_const" in c}
    if card not in _CARD_COLORS:
        raise SystemExit(f"{where}: {card} is not in tools/card_data_manifest.json, "
                         f"so it cannot be checked as a monster")
    return _CARD_COLORS[card]


_CARD_SPELL_EFFECTS: Optional[dict[str, object]] = None


def _check_manual_trap_card(card: str, where: str) -> None:
    """A manual Trap (trigger ACTIVATE, kind TRAP) must be a Trap Card whose spellEffect is 2 (the Set Spell path).

    Reads tools/card_data_manifest.json (color and spellEffect), read once."""
    global _CARD_SPELL_EFFECTS
    if _CARD_SPELL_EFFECTS is None:
        data = json.loads(CARD_DATA_MANIFEST.read_text(encoding="utf-8"))
        _CARD_SPELL_EFFECTS = {c["card_const"]: (c.get("color", ""), c.get("spellEffect"))
                               for c in data.get("cards", []) if "card_const" in c}
    if card not in _CARD_SPELL_EFFECTS:
        raise SystemExit(f"{where}: {card} is not in tools/card_data_manifest.json, "
                         f"so it cannot be checked as a Trap")
    color, spell_effect = _CARD_SPELL_EFFECTS[card]
    if color != "TRAP_CARD":
        shown = color or "card without a color"
        raise SystemExit(f"{where}: trigger ACTIVATE with kind TRAP is for Trap Cards; {card} is a {shown}")
    if spell_effect != 2:
        raise SystemExit(f"{where}: trigger ACTIVATE with kind TRAP needs spellEffect 2 in "
                         f"tools/card_data_manifest.json; {card} has spellEffect {spell_effect!r}")


# Flags at bit 31 and up are not enum members (ISO C wants an enumerator to fit int, and one at bit 31 is negative and
# sign-extends to 64 bits). They are
# "#define EFFECT_RULE_<name> ((u64)1 << n)" lines in include/effect.h, with 31 <= n <= 63. Enum members stay below bit 31.
RULE_ENUM_MAX_BIT = 30
RULE_DEFINE_RE = re.compile(r"#\s*define\s+(EFFECT_RULE_\w+)\s+\(\(u64\)1\s*<<\s*(\d+)\)")
RULE_ENUM_VALUE_RE = re.compile(r"^1\s*<<\s*(\d+)$")


def rule_define_bits(text: str) -> dict[str, int]:
    """{EFFECT_RULE_* name: bit} for the "#define EFFECT_RULE_<name> ((u64)1 << n)" lines of a header text (comments removed)."""
    bits: dict[str, int] = {}
    for name, bit in RULE_DEFINE_RE.findall(_strip_c_comments(text)):
        if name in bits:
            raise SystemExit(f"EFFECT_RULE define {name} is repeated")
        bits[name] = int(bit)
    return bits


def rule_flag_bits(path: Path = EFFECT_H) -> dict[str, int]:
    """{EFFECT_RULE_* name: bit} for enum EffectRule (bits 0..30) and the bit-31-and-up defines of path."""
    bits: dict[str, int] = {}
    for name, value in _enum_items(path, "EffectRule"):
        m = RULE_ENUM_VALUE_RE.match(value or "")
        if m is None or int(m.group(1)) > RULE_ENUM_MAX_BIT:
            raise SystemExit(f"{path.relative_to(ROOT)}: enum EffectRule {name} must be 1 << n with n <= "
                             f"{RULE_ENUM_MAX_BIT}; bit 31 and up are #define EFFECT_RULE_X ((u64)1 << n)")
        bits[name] = int(m.group(1))
    for name, bit in rule_define_bits(path.read_text(encoding="utf-8")).items():
        if not RULE_ENUM_MAX_BIT < bit <= 63:
            raise SystemExit(f"{path.relative_to(ROOT)}: {name} is a #define at bit {bit}; defines take 31..63")
        if name in bits:
            raise SystemExit(f"{path.relative_to(ROOT)}: {name} is both an enum member and a #define")
        bits[name] = bit
    return bits


def check_rule_enum(path: Path = EFFECT_H) -> None:
    """include/effect.h must declare EFFECT_RULE_<name> for every RULE name, and no other (rule_flag_bits)."""
    names = set(rule_flag_bits(path))
    want = set(RULE_ENUM.values()) | {"EFFECT_RULE_NO_ACTIVATIONS"}  # PG38: the timed-lock-only flag (TIMED_LOCK_ENUM)
    if names != want:
        raise SystemExit(f"{path.relative_to(ROOT)}: EffectRule flags are {sorted(names)}, "
                         f"want {sorted(want)}")


def _field_names() -> frozenset[str]:
    """Names (without FIELD_) of the vanilla field enum in include/constants/duel_fields.h."""
    text = _strip_c_comments(DUEL_FIELDS_H.read_text(encoding="utf-8"))
    block = re.search(r"enum\s*\{(.*?)\}\s*;", text, re.S)
    if block is None:
        raise SystemExit(f"{DUEL_FIELDS_H.relative_to(ROOT)}: no field enum found")
    names = set()
    for item in block.group(1).split(","):
        name = item.strip()
        if name.startswith("FIELD_") and name != "FIELD_NONE":
            names.add(name[len("FIELD_"):])
    names.discard("NUM_VANILLA_FIELDS")
    return frozenset(names)


CUSTOM_FIELDS_H = ROOT / "include" / "constants" / "custom_fields_generated.h"


def _custom_field_names() -> frozenset[str]:
    """INF9: names (without FIELD_) of the FIELD_CUSTOM_* defines in include/constants/custom_fields_generated.h."""
    text = _strip_c_comments(CUSTOM_FIELDS_H.read_text(encoding="utf-8"))
    return frozenset(re.findall(r"#define\s+FIELD_(CUSTOM_[A-Z_]+)\s", text))


def _field_names_with_custom() -> frozenset[str]:
    """INF9 (field_not): the vanilla names of _field_names plus the FIELD_CUSTOM_* names (the same mapping, both enums)."""
    return _field_names() | _custom_field_names()


def _while_value(w, where: str) -> tuple[str, str]:
    """(EFFECT_WHILE_ kind name, C param) of a "while" object: exactly one known key, with a valid value."""
    where = f"{where} while"
    if not isinstance(w, dict):
        raise SystemExit(f"{where}: must be an object with exactly one key of {sorted(WHILE_KIND_OF)}")
    if len(w) != 1:
        raise SystemExit(f"{where}: takes exactly one key of {sorted(WHILE_KIND_OF)}, got {sorted(w)}")
    key, val = next(iter(w.items()))
    if key not in WHILE_KIND_OF:
        raise SystemExit(f"{where}: unknown while key {key!r}; use one of {sorted(WHILE_KIND_OF)}")
    kind = WHILE_KIND_OF[key]
    if key == "field":
        names = _field_names()
        if not isinstance(val, str) or val not in names:
            raise SystemExit(f"{where}: field {val!r} is not a field name; use one of {sorted(names)} "
                             f"(the FIELD_ prefix is not written)")
        return kind, f"FIELD_{val}"
    if key == "field_not":
        names = _field_names_with_custom()
        if not isinstance(val, str) or val not in names:
            raise SystemExit(f"{where}: field_not {val!r} is not a field name; use one of {sorted(names)} "
                             f"(the FIELD_ prefix is not written)")
        return kind, f"FIELD_{val}"
    if key == "self_position":
        if not isinstance(val, str) or val not in WHILE_POSITION_ENUM:
            raise SystemExit(f"{where}: self_position must be ATTACK or DEFENSE, got {val!r}")
        return kind, WHILE_POSITION_ENUM[val]
    if key == "opp_only_faceup_atk_min":
        if isinstance(val, bool) or not isinstance(val, int) or not WHILE_ATK_MIN <= val <= WHILE_ATK_MAX:
            raise SystemExit(f"{where}: opp_only_faceup_atk_min ATK out of range: want an integer "
                             f"{WHILE_ATK_MIN}..{WHILE_ATK_MAX}, got {val!r}")
        return kind, str(val)
    if key == "no_other_own_type":
        types = _type_names()
        if not isinstance(val, str) or val not in types:
            raise SystemExit(f"{where}: no_other_own_type must be a TYPE_ name from include/constants/card_enums.h, "
                             f"got {val!r}")
        return kind, f"TYPE_{val}"
    if key == "self_controls_monster":
        if not isinstance(val, dict):
            raise SystemExit(f"{where}: self_controls_monster takes a filter object, got {val!r}")
        # Placeholder until render time (resolve_while_param): the filter is registered after the step filters, so the
        # indices of the other filters do not move.
        return kind, "@" + json.dumps(val, sort_keys=True)
    if key == "self_controls_no_monster":
        if not isinstance(val, dict):
            raise SystemExit(f"{where}: self_controls_no_monster takes a filter object, got {val!r}")
        return kind, "@" + json.dumps(val, sort_keys=True)
    if key == "umi_on_field":
        if val is not True and val is not False:
            raise SystemExit(f"{where}: umi_on_field takes true or false, got {val!r}")
        return kind, "0" if val is True else "1"
    if key == "marked_gone":
        if val is not True and val is not False:
            raise SystemExit(f"{where}: marked_gone takes true or false, got {val!r}")
        return kind, "0" if val is True else "1"
    if val is not True:
        raise SystemExit(f"{where}: {key} takes true only, got {val!r}")
    return kind, "0"


def _type_names() -> frozenset[str]:
    """Names (without TYPE_) of the card type defines in include/constants/card_enums.h."""
    text = _strip_c_comments((ROOT / "include" / "constants" / "card_enums.h").read_text(encoding="utf-8"))
    return frozenset(re.findall(r"#define\s+TYPE_([A-Z_]+)\s", text))


def while_table(scripts: list[dict]) -> tuple[list[tuple[str, str]], dict[tuple[str, str], int]]:
    """The distinct while conditions of the manifest, in first-seen order, index 0 always. Shared by the script
    table (EffectScript.whileCond) and the registry (sEffectWhileConds, RULE rows), so both use one numbering."""
    table = [WHILE_ALWAYS]
    index = {WHILE_ALWAYS: 0}
    for s in _expand_all(scripts):
        w = s.get("_while")
        if w is None or w in index:
            continue
        index[w] = len(table)
        table.append(w)
    return table, index


def _while_index(s: dict, index: dict[tuple[str, str], int]) -> int:
    """whileCond index of one expanded entry (0 when it has no "while")."""
    return index[s.get("_while") or WHILE_ALWAYS]


def resolve_while_param(param: str) -> str:
    """The C param of a while entry: a "@<json filter>" placeholder becomes its index in the shared filter table (registered on
    first use; render_scripts_table registers them before the filters render)."""
    if not param.startswith("@"):
        return param
    return str(_shared_filters().index_for(json.loads(param[1:]), "while"))


def render_while_table(scripts: list[dict]) -> list[str]:
    """Lines for sEffectWhileConds and EFFECT_WHILE_COND_COUNT: index 0 is EFFECT_WHILE_ALWAYS."""
    table, _ = while_table(scripts)
    table = [(kind, resolve_while_param(param)) for kind, param in table]
    lines = [
        "/* while conditions (manifest \"while\"): index 0 is always true. Read by Effect_WhileHolds (effect.c). */",
        "static const struct EffectWhileCond sEffectWhileConds[] "
        "__attribute__((section(\".text\"))) = {",
    ]
    for kind, param in table:
        lines.append(f"  {{ EFFECT_WHILE_{kind}, 0, {param} }},")
    lines.append("};")
    lines.append(f"#define EFFECT_WHILE_COND_COUNT {len(table)}")
    lines.append("")
    return lines


def _expand_rule_entry(s: dict, where: str) -> dict:
    """Normalised RULE entry: rules in RULE_FLAG_NAMES order. Monsters only."""
    for key in RULE_FORBIDDEN_KEYS:
        if key in s:
            raise SystemExit(f"{where}: a RULE entry may not have {key!r}; it carries passive flags only")
    unknown = set(s) - RULE_ENTRY_KEYS
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    card = s.get("cardId")
    if not isinstance(card, str):
        raise SystemExit(f"{where}: cardId must be a string")
    rules = s.get("rules")
    if not isinstance(rules, list) or not rules:
        raise SystemExit(f"{where}: rules must be a non-empty list of {list(RULE_FLAG_NAMES)}")
    for name in rules:
        if not isinstance(name, str) or name not in RULE_ENUM:
            raise SystemExit(f"{where}: unknown rule {name!r}; use one of {list(RULE_FLAG_NAMES)}")
    if len(set(rules)) != len(rules):
        raise SystemExit(f"{where}: rules repeats a flag: {rules}")
    color = _card_color(card, where)
    grant = _grant_shape(s.get("grant"), card, where) if "grant" in s else None
    # B2: a grant may carry a while (its row counts only while it holds, EffectGrant_ZoneHasRule). The while is on the
    # granting card's side (the grant's source), so an LP while reads the granter's controller.
    while_key = _while_value(s["while"], where) if "while" in s else None
    param_expr = _param_value(s, rules, where)
    if param_expr != "0" and grant is not None:
        raise SystemExit(f"{where}: a grant takes no param; the param flags are self-only")
    if color in NON_MONSTER_COLORS:
        # A Spell or Trap: either a global lock on itself (GLOBAL_RULE_NAMES), or a grant of
        # monster flags to the matching monsters while it is face-up. Never both.
        if grant is None:
            bad = [n for n in rules if n not in GLOBAL_RULE_NAMES]
            if bad:
                raise SystemExit(f"{where}: {card} is a {color} card; without a grant its RULE flags are "
                                 f"global locks {list(GLOBAL_RULE_NAMES)}, not {bad}. Use a grant for monster flags")
        else:
            bad = [n for n in rules if n not in GRANT_RULE_NAMES]
            if bad:
                raise SystemExit(f"{where}: a grant gives {list(GRANT_RULE_NAMES)}, not {bad}")
    elif grant is not None:
        # A monster grant: its flags go to the other face-up monsters the filter matches (exclude_self keeps the granter
        # out). Only zone flags, which every monster can take (EffectGrant_ZoneHasRule reads a face-up monster as the source).
        bad = [n for n in rules if n not in GRANT_RULE_NAMES]
        if bad:
            raise SystemExit(f"{where}: a monster grant gives {list(GRANT_RULE_NAMES)}, not {bad}")
        return {
            "cardId": card, "kind": None, "meta": "NONE", "steps": [], "canActivate": None, "afterSteps": None,
            "_trigger": RULE_TRIGGER, "_opt": False, "_rules": (), "_while": while_key,
            "_grant": {**grant, "rules": tuple(n for n in RULE_FLAG_NAMES if n in rules)},
        }
    if "NEGATE_SPELL_EFFECTS" in rules and color not in NON_MONSTER_COLORS:
        # PG43 (Imperial Order): the field-wide Spell negation is a Trap's (or Spell's) flag; a monster never carries it.
        raise SystemExit(f"{where}: NEGATE_SPELL_EFFECTS is a global flag of a Spell or Trap card, not of {card} (a monster)")
    if "NO_ARCHFIEND_UPKEEP" in rules and color not in NON_MONSTER_COLORS:
        # PG44 (Pandemonium): the Field Spell's Archfiend Standby waiver is a global flag of a Spell card; a monster never carries it.
        raise SystemExit(f"{where}: NO_ARCHFIEND_UPKEEP is a global flag of a Spell card, not of {card} (a monster)")
    return {
        "cardId": card,
        "kind": None,
        "meta": "NONE",
        "steps": [],
        "canActivate": None,
        "afterSteps": None,
        "_trigger": RULE_TRIGGER,
        "_opt": False,
        # The while of the self flags (all of them share it). A grant card has none (refused above).
        "_while": while_key,
        "_param": param_expr,
        # Self flags (the card's own sEffectRuleRows bits). A grant card's flags are only in its grant.
        "_rules": tuple(n for n in RULE_FLAG_NAMES if n in rules) if grant is None else (),
        "_grant": None if grant is None else {**grant, "rules": tuple(n for n in RULE_FLAG_NAMES if n in rules)},
    }


def _param_value(s: dict, rules: list, where: str) -> str:
    """The C expression of the RULE row's param: "0" when the entry has none. A param-taking flag needs one; a param
    with no such flag is refused; a card has at most one param-taking flag (the row has one param column)."""
    takers = [n for n in rules if n in PARAM_RULE_KINDS]
    if "param" not in s:
        if takers:
            raise SystemExit(f"{where}: {takers[0]} needs a \"param\" (the value it reads)")
        return "0"
    if not takers:
        raise SystemExit(f"{where}: \"param\" is only for {sorted(PARAM_RULE_KINDS)}, not {list(rules)}")
    if len(takers) > 1:
        raise SystemExit(f"{where}: one param per card; {takers} all read it, so use one such flag")
    kind = PARAM_RULE_KINDS[takers[0]]
    value = s["param"]
    if kind == "int":
        if isinstance(value, bool) or not isinstance(value, int) or not 1 <= value <= 0xFFFF:
            raise SystemExit(f"{where}: param for {takers[0]} must be an integer 1..65535, not {value!r}")
        return str(value)
    names = PARAM_NAMES[kind]
    if not isinstance(value, str) or value not in names:
        raise SystemExit(f"{where}: param for {takers[0]} must be one of {sorted(names)}, not {value!r}")
    return names[value]


def _grant_shape(grant, card: str, where: str) -> dict:
    """A validated "grant" object: {"who": SELF|OPP|BOTH, "filter": {...}, "rules": (flags)}. Rules come from the entry."""
    where = f"{where} grant"
    if not isinstance(grant, dict):
        raise SystemExit(f"{where}: must be an object with who and filter")
    unknown = set(grant) - GRANT_KEYS
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = GRANT_KEYS - set(grant)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")
    if grant["who"] not in GRANT_WHO:
        raise SystemExit(f"{where}: who must be one of {list(GRANT_WHO)}, got {grant['who']!r}")
    if not isinstance(grant["filter"], dict):
        raise SystemExit(f"{where}: filter must be an object")
    if grant["filter"].get("card_kind") != "MONSTER":
        raise SystemExit(f"{where}: filter card_kind must be MONSTER (a grant gives monsters rules)")
    return {"who": grant["who"], "filter": grant["filter"]}


def _expand_all(scripts: list[dict]) -> list[dict]:
    """Every script entry normalised, RULE entries included. Runs the per-card checks."""
    out: list[dict] = []
    for idx, s in enumerate(scripts):
        where = f"scripts[{idx}] ({s.get('cardId')})"
        if "trigger" not in s:
            stray = sorted((TRIGGER_ONLY_KEYS | RULE_ONLY_KEYS) & set(s))
            if stray:
                raise SystemExit(f"{where}: {stray} needs a trigger")
            _check_prior_count_position(s.get("steps", []), where)
            out.append({**s, "_trigger": None, "_opt": False})
        elif s["trigger"] == RULE_TRIGGER:
            out.append(_expand_rule_entry(s, where))
        else:
            out.append(_expand_trigger_entry(s, where))
    check_card_entries(out)
    return out


def expand_scripts(scripts: list[dict]) -> list[dict]:
    """Script entries as rendered: trigger entries expanded, plain entries passed through.

    RULE entries are not scripts. They count toward the card's entries (check_card_entries) but get
    no step array and no registry row. Never mutates its input, so the same manifest can be expanded
    for the table and the registry.
    """
    return [s for s in _expand_all(scripts) if s["_trigger"] != RULE_TRIGGER]


# Triggers the player starts from the Effect menu or by playing the card. Two of these on one card
# would both run from the menu, so a card keeps at most one.
PLAYER_ACTIVATED_TRIGGERS = frozenset({"ACTIVATE", "IGNITION", GY_IGNITION_TRIGGER, HAND_IGNITION_TRIGGER})
# DT8a: the only two player-activated entries one card may have (HAND_IGNITION from the hand, IGNITION on the field).
ALLOWED_PLAYER_ACTIVATED_PAIR = frozenset({HAND_IGNITION_TRIGGER, "IGNITION"})
# PG30: 3 (Tornado Wall: activation, RULE, destroy; Morale Boost: activation, equip, leave). Nothing at runtime keys on the
# count: OPT marks, optional prompts, registry rows and the popups all key by script entry (scriptIndex), not by card.
MAX_TRIGGER_ENTRIES_PER_CARD = 3


def check_draw_copies(card: str, triggered: list[dict]) -> None:
    """The draw traps of one card: a draw trigger appears at most twice, once per copy (SET, FACE_UP), and the FACE_UP entry
    comes before the SET entry. Entries run in manifest order (the registry is sorted by card, then manifest order), so a
    copy the SET entry turns face-up in an event is not counted by the FACE_UP entry in that same event."""
    for trigger in sorted(DRAW_TRAP_TRIGGERS):
        copies = [s["_copy"] for s in triggered if s["_trigger"] == trigger]
        if not copies:
            continue
        if len(copies) > 2 or len(set(copies)) != len(copies):
            raise SystemExit(f"scripts ({card}): trigger {trigger} may appear once per copy (SET and FACE_UP), got {copies}")
        if copies == ["SET", "FACE_UP"]:
            raise SystemExit(f"scripts ({card}): the FACE_UP {trigger} entry must come before the SET one (a copy the SET "
                             f"entry turns face-up in this event would otherwise be counted by the FACE_UP entry)")


def _has_step(entries: list[dict], op: str, pred=lambda st: True) -> bool:
    return any(st.get("op") == op and pred(st) for s in entries for st in s.get("steps", []))


def check_equip_stat_rows(card: str, entries: list[dict]) -> None:
    """An Equip Spell's stats can come from its own PERMANENT row (SK_STAT_DELTA equipped, SCAN). Both halves must be on the
    same card: an equipped row needs the card's SK_EQUIP (the link it reads), and SK_EQUIP stat_row needs that row."""
    permanent = [s for s in entries if s.get("_trigger") == "PERMANENT"]
    equipped_row = _has_step(permanent, "SK_STAT_DELTA", lambda st: st.get("equipped") is True)
    equip_row = _has_step(entries, "SK_EQUIP")
    stat_row = _has_step(entries, "SK_EQUIP", lambda st: st.get("stat_row") is True)
    if equipped_row and not equip_row:
        raise SystemExit(f"scripts ({card}): SK_STAT_DELTA equipped needs an SK_EQUIP entry on the same card (the link it reads)")
    if stat_row and not equipped_row:
        raise SystemExit(f"scripts ({card}): SK_EQUIP stat_row needs a PERMANENT entry with SK_STAT_DELTA equipped on the same card")


def check_card_entries(expanded: list[dict]) -> None:
    """Rules for several script entries of one card (one per effect). Raises SystemExit."""
    by_card: dict[str, list[dict]] = {}
    for s in expanded:
        by_card.setdefault(s["cardId"], []).append(s)

    for card, entries in by_card.items():
        triggered = [s for s in entries if s["_trigger"] is not None]
        plain = [s for s in entries if s["_trigger"] is None]
        check_equip_stat_rows(card, entries)

        if len(triggered) > MAX_TRIGGER_ENTRIES_PER_CARD:
            raise SystemExit(f"scripts ({card}): {len(triggered)} trigger entries; "
                             f"a card may have at most {MAX_TRIGGER_ENTRIES_PER_CARD}")

        player = [s["_trigger"] for s in triggered if s["_trigger"] in PLAYER_ACTIVATED_TRIGGERS]
        # DT8a (Turbo Booster): the one allowed pair is a HAND_IGNITION row (the hand path, Effect_QueryHandIgnition, reads only
        # EFFECT_CODE_HAND_IGNITION rows) and an IGNITION row (the field menu, Effect_TryActivate, reads only EFFECT_CODE_ACTIVATE
        # rows). Every other pair stays refused.
        if len(player) >= 2 and not (len(player) == 2 and set(player) == ALLOWED_PLAYER_ACTIVATED_PAIR):
            raise SystemExit(f"scripts ({card}): two player-activated entries ({player[0]} and "
                             f"{player[1]}); the Effect menu would run both. Keep at most one "
                             f"IGNITION or ACTIVATE per card (only HAND_IGNITION with IGNITION is allowed)")

        names = [s["_trigger"] for s in triggered]
        if names.count(RULE_TRIGGER) > 1:
            raise SystemExit(f"scripts ({card}): two RULE entries; list all of the card's flags in one")
        for name in names:
            if name in DRAW_TRAP_TRIGGERS:
                continue  # its copies are checked by check_draw_copies
            if names.count(name) > 1:
                raise SystemExit(f"scripts ({card}): two entries with trigger {name}; "
                                 f"each trigger may appear once per card")
        check_draw_copies(card, triggered)
        if SENT_TO_GY_TRIGGER in names and SENT_TO_GY_DOUBLE_FIRE & set(names):
            raise SystemExit(f"scripts ({card}): ON_SENT_TO_GY and a destroy trigger on one card would both fire for the "
                             f"same destruction; use one of them")
        if "ON_DESTROYED" in names and "ON_BATTLE_DESTROYED" in names:
            raise SystemExit(f"scripts ({card}): ON_DESTROYED already covers battle destruction; "
                             f"use one of them")

        for p in plain:
            for t in triggered:
                if t["_trigger"] == RULE_TRIGGER:
                    continue  # a RULE entry has no kind
                if p.get("kind") == t["kind"]:
                    raise SystemExit(f"scripts ({card}): a plain entry and a {t['_trigger']} entry "
                                     f"both have kind {t['kind']}; their kinds must differ")


def _script_rows(
    scripts: list[dict], card_ids: dict[str, int], kind_values: dict[str, int],
    event_codes: dict[str, int],
) -> list[Row]:
    """Registry rows for expanded script entries (one plain ACTIVATE row, or one row per trigger row)."""
    rows: list[Row] = []
    for idx, s in enumerate(scripts):
        card = s["cardId"]
        where = f"scripts[{idx}] ({card})"
        kind_c, kind_val = _kind_c(s["kind"], kind_values, where)
        meta = s.get("meta", "NONE")
        if meta not in META_ENUM:
            raise SystemExit(f"{where}: unknown meta {meta!r}")
        trigger = s.get("_trigger")

        if trigger is None:
            tuples = [("ACTIVATE", ACTIVATE_CODE_KEY, "EffectCond_ScriptGate", "EFFECT_FLAG_NONE")]
        else:
            spec = TRIGGER_SPECS[trigger]
            flag_list = ["EFFECT_FLAG_OPT"] if s["_opt"] else []
            if s.get("_stays"):
                flag_list.append("EFFECT_FLAG_STAYS_ON_FIELD")
            if s.get("_fires"):
                flag_list.append("EFFECT_FLAG_FIRES_WITHOUT_TARGET")
            if s.get("_optional"):
                flag_list.append("EFFECT_FLAG_OPTIONAL")
            if s.get("_once"):
                flag_list.append("EFFECT_FLAG_ONCE_PER_DUEL")
            if s.get("_decider"):
                flag_list.append("EFFECT_FLAG_OPTIONAL_EVENT_DECIDER")
            if s.get("_decider_opp"):
                flag_list.append("EFFECT_FLAG_OPTIONAL_OPP_DECIDER")
            if trigger == "ACTIVATE" and s["kind"] == "TRAP":
                flag_list.append("EFFECT_FLAG_MANUAL_TRAP")
            if trigger in WINDOW_FLAG_TRIGGERS:
                flag_list.append(WINDOW_FLAG_TRIGGERS[trigger])
            if trigger in DRAW_TRAP_TRIGGERS:
                flag_list.append(COPY_VALUES[s["_copy"]])
            if trigger == SENT_TO_GY_COPY_TRIGGER and s.get("_copy"):
                flag_list.append(SENT_TO_GY_COPY_FLAGS[s["_copy"]])
            if trigger == "ON_ATTACKED" and s.get("_after"):
                flag_list.append("EFFECT_FLAG_ATTACK_AFTER_DAMAGE")
            if trigger == "TRAP_ON_ATTACK" and (s.get("_negates")
                                                or any(st.get("op") == "SK_NEGATE_ATTACK" for st in s["steps"])):
                flag_list.append("EFFECT_FLAG_NEGATES_ATTACK")
            if trigger == "TRAP_ON_ATTACK" and s.get("_prompt"):
                flag_list.append("EFFECT_FLAG_WINDOW_PROMPT")
            if trigger == "TRAP_ON_ATTACK" and s.get("_attacker_tribute"):
                flag_list.append("EFFECT_FLAG_ATTACKER_TRIBUTE")
            if trigger in PER_COPY_TRIGGERS:
                flag_list.append("EFFECT_FLAG_PER_COPY")
            flags = " | ".join(flag_list) or "EFFECT_FLAG_NONE"
            condition = spec.condition
            if s.get("_normal_draw"):
                condition = DROP_OFF_NORMAL_DRAW_CONDITION
            if trigger in LP_WHO_TRIGGERS:
                condition += "Self" if s["_who"] == "SELF" else "Opp"
            if trigger == "ON_END_PHASE" and s.get("_turn") == TURN_BOTH:
                condition = TURN_CONDITION_C
            tuples = [(type_key, code_key, condition, flags) for type_key, code_key in spec.rows]

        for type_key, code_key, condition, flags in tuples:
            if type_key == "ACTIVATE":
                type_c = TYPE_ENUM["ACTIVATE"]
                code_c = (GY_IGNITION_CODE_C if code_key == GY_IGNITION_CODE_KEY
                          else HAND_IGNITION_CODE_C if code_key == HAND_IGNITION_CODE_KEY
                          else SPELL_IGNITION_CODE_C if code_key == SPELL_IGNITION_CODE_KEY else ACTIVATE_CODE_C)
                is_event = False
                event_index = None
            else:
                if code_key not in event_codes:
                    raise SystemExit(f"{where}: unknown event code {code_key!r}")
                type_c = TYPE_ENUM[type_key]
                code_c = "EFFECT_EVENT_" + code_key
                is_event = True
                event_index = event_codes[code_key]
            rows.append(
                Row(
                    card=card,
                    card_value=_card_value(card, card_ids, where),
                    kind=kind_c,
                    kind_value=kind_val,
                    type_name=type_c,
                    is_event=is_event,
                    event_index=event_index,
                    code=code_c,
                    category=META_ENUM[meta],
                    flags=flags,
                    condition=condition,
                    cost="NULL",
                    target="NULL",
                    operation="EffectOp_RunScript",
                    script_index=idx,
                )
            )
    return rows


def event_code_indices(event_order: list[str]) -> dict[str, int]:
    """Manifest event code (no EFFECT_EVENT_ prefix) → index in enum order."""
    prefix = "EFFECT_EVENT_"
    return {name[len(prefix):]: i for i, name in enumerate(event_order)}


def _effect_rows(
    effects: list[dict],
    card_ids: dict[str, int],
    kind_values: dict[str, int],
    event_order: list[str],
) -> list[Row]:
    event_codes = event_code_indices(event_order)
    rows: list[Row] = []
    for idx, e in enumerate(effects):
        card = e.get("cardId", "<missing>")
        where = f"effects[{idx}] ({card})"
        for key in ("kind", "type", "code", "operation"):
            if not e.get(key):
                raise SystemExit(f"{where}: missing required field {key!r}")

        kind_c, kind_val = _kind_c(e["kind"], kind_values, where)

        type_key = e["type"]
        if type_key not in TYPE_ENUM:
            raise SystemExit(f"{where}: unknown type {type_key!r}")

        code_key = e["code"]
        if type_key == "ACTIVATE":
            if code_key != ACTIVATE_CODE_KEY:
                raise SystemExit(f"{where}: type ACTIVATE requires code ACTIVATE, got {code_key!r}")
            code_c = ACTIVATE_CODE_C
            event_index = None
            is_event = False
        else:
            if code_key not in event_codes:
                raise SystemExit(
                    f"{where}: type {type_key} requires an event code "
                    f"(EFFECT_EVENT_ name without prefix), got {code_key!r}"
                )
            code_c = "EFFECT_EVENT_" + code_key
            event_index = event_codes[code_key]
            is_event = True

        meta = e.get("meta", "NONE")
        if meta not in META_ENUM:
            raise SystemExit(f"{where}: unknown meta {meta!r}")

        flag_keys = e.get("flags", [])
        if not isinstance(flag_keys, list):
            raise SystemExit(f"{where}: flags must be a list")
        for fk in flag_keys:
            if fk not in FLAG_ENUM:
                raise SystemExit(f"{where}: unknown flag {fk!r}")
        flags = " | ".join(FLAG_ENUM[fk] for fk in flag_keys) or "EFFECT_FLAG_NONE"

        rows.append(
            Row(
                card=card,
                card_value=_card_value(card, card_ids, where),
                kind=kind_c,
                kind_value=kind_val,
                type_name=TYPE_ENUM[type_key],
                is_event=is_event,
                event_index=event_index,
                code=code_c,
                category=META_ENUM[meta],
                flags=flags,
                condition=_symbol(e.get("condition"), where, "condition"),
                cost=_symbol(e.get("cost"), where, "cost"),
                target=_symbol(e.get("target"), where, "target"),
                operation=_symbol(e["operation"], where, "operation"),
                script_index=None,
            )
        )
    return rows


def build_registry_rows(manifest: dict) -> tuple[list[Row], list[str]]:
    """Sorted (by cardId, stable) registry rows plus the event order used."""
    card_ids = load_card_ids()
    event_order = load_event_order()
    kind_values = load_kind_values()

    scripts = manifest.get("scripts", [])
    effects = manifest.get("effects", [])
    if not scripts:
        raise SystemExit("manifest has no scripts")

    rows = _script_rows(expand_scripts(scripts), card_ids, kind_values,
                        event_code_indices(event_order))
    rows += _effect_rows(effects, card_ids, kind_values, event_order)
    check_roles(rows)
    return sorted(rows, key=lambda r: r.card_value), event_order


def check_roles(rows: list[Row]) -> None:
    """A symbol may be a condition/cost/target or an operation, never both."""
    check_sym: set[str] = set()
    op_sym: set[str] = set()
    for r in rows:
        for sym in (r.condition, r.cost, r.target):
            if sym != "NULL" and sym not in SHARED_REGISTRY_SYMBOLS:
                check_sym.add(sym)
        if r.operation not in SHARED_REGISTRY_SYMBOLS:
            op_sym.add(r.operation)
    clash = check_sym & op_sym
    if clash:
        raise SystemExit(f"symbol used as both condition and operation: {sorted(clash)}")


def _rule_entries(scripts: list[dict], card_ids: dict[str, int]) -> list[tuple[int, str, tuple[str, ...], tuple[str, str], str]]:
    """(card value, card macro, rule names, while key, param C expression) for each RULE entry, sorted by card value."""
    entries = []
    for s in _expand_all(scripts):
        if s["_trigger"] == RULE_TRIGGER and s["_rules"]:
            card = s["cardId"]
            entries.append((_card_value(card, card_ids, f"scripts ({card}) RULE"), card, s["_rules"],
                            s.get("_while") or WHILE_ALWAYS, s.get("_param", "0")))
    return sorted(entries, key=lambda e: e[0])


def render_grant_table(scripts: list[dict], card_ids: dict[str, int], filters: "FilterTable",
                       while_index: dict[tuple[str, str], int]) -> list[str]:
    """Lines for sEffectGrantRows and EFFECT_GRANT_ROW_COUNT: one row per grant (in manifest order).

    A grant row is { cardId, who, filter, rules }: while cardId is face-up (a backrow zone, not negated), every
    face-up monster that who (relative to the card's controller) owns and that filter matches has the rules
    (EffectGrant_ZoneHasRule, effect_scripts.c). filter is an index into sEffectFilters, so this must run before
    FilterTable.render(). Walked only by the zone-aware readers, so it is kept small.
    """
    rows = []
    for s in _expand_all(scripts):
        if s["_trigger"] != RULE_TRIGGER or s["_grant"] is None:
            continue
        card = s["cardId"]
        grant = s["_grant"]
        where = f"scripts ({card}) grant"
        value = filters.index_for(grant["filter"], card)
        mask = " | ".join(RULE_ENUM[n] for n in grant["rules"])
        widx = _while_index(s, while_index)
        rows.append(f"  {{ {card}, {WHO_ENUM[grant['who']]}, {value}, {mask}, {widx} }},")
        _card_value(card, card_ids, where)  # the card must be a known constant
    lines = [
        "/* RULE grants: one row per grant, in manifest order. Read by EffectGrant_ZoneHasRule (effect_scripts.c). */",
        "static const struct EffectGrantRow sEffectGrantRows[] "
        "__attribute__((section(\".text\"))) = {",
    ]
    if not rows:
        lines.append("  { CARD_NONE, 0, 0, 0, 0 }, /* placeholder: the manifest has no grants */")
    lines.extend(rows)
    lines.append("};")
    lines.append(f"#define EFFECT_GRANT_ROW_COUNT {len(rows)}")
    lines.append("")
    return lines


def render_rule_table(scripts: list[dict], card_ids: dict[str, int]) -> list[str]:
    """Lines for sEffectRuleRows and EFFECT_RULE_ROW_COUNT: one row per card, sorted by cardId."""
    check_rule_enum()
    entries = _rule_entries(scripts, card_ids)
    _, while_index = while_table(scripts)
    lines = [
        "/* RULE entries: one row per card, sorted by cardId; rules are EFFECT_RULE_* bits, while is a sEffectWhileConds index. */",
        "static const struct EffectRuleRow sEffectRuleRows[] "
        "__attribute__((section(\".text\"))) = {",
    ]
    if not entries:
        lines.append("  { CARD_NONE, 0, 0, 0 }, /* placeholder: the manifest has no RULE entries */")
    for _, card, rules, wkey, param in entries:
        mask = " | ".join(RULE_ENUM[name] for name in rules)
        lines.append(f"  {{ {card}, {mask}, {while_index[wkey]}, {param} }},")
    lines.append("};")
    lines.append(f"#define EFFECT_RULE_ROW_COUNT {len(entries)}")
    lines.append("")
    return lines


def render_registry(manifest_path: Path = MANIFEST) -> str:
    """Text of src_custom/generated/effect_registry.inc for the given manifest."""
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    # The while filter placeholders index the shared filter table, which render_scripts_table builds. A registry render alone
    # (the tests, or a tool) builds it first, so the indices are the same as the committed scripts table.
    if not _SHARED_STEPS_RENDERED:
        render_scripts_table(manifest.get("scripts", []), str(manifest_path.relative_to(ROOT)))
    rows, event_order = build_registry_rows(manifest)
    try:
        src = manifest_path.relative_to(ROOT)
    except ValueError:
        src = manifest_path

    parts: list[str] = [
        "/* AUTO-GENERATED by tools/generate_effect_scripts.py — do not edit. */",
        f"/* Source: {src} (+ card ids, EffectEventId, EffectDispatchKind headers) */",
        "/* Build-time Effect registry: rows sorted by cardId; scriptIndex → sEffectScripts. */",
        "",
    ]

    # Prototypes: conditions / costs / targets, then operations.
    cond_syms: list[str] = []
    op_syms: list[str] = []
    for r in rows:
        for sym in (r.condition, r.cost, r.target):
            if sym != "NULL" and sym not in SHARED_REGISTRY_SYMBOLS and sym not in cond_syms:
                cond_syms.append(sym)
        if r.operation not in SHARED_REGISTRY_SYMBOLS and r.operation not in op_syms:
            op_syms.append(r.operation)
    for sym in cond_syms:
        parts.append(f"u8 {sym}(struct EffectCtx *ctx);")
    for sym in op_syms:
        parts.append(f"enum DuelActionResult {sym}(struct EffectCtx *ctx);")
    if cond_syms or op_syms:
        parts.append("")

    parts.append(f"#define EFFECT_REGISTRY_COUNT {len(rows)}")
    parts.append("")
    parts.append(
        "static const struct Effect sEffectRegistry[EFFECT_REGISTRY_COUNT] "
        "__attribute__((section(\".text\"))) = {"
    )
    for i, r in enumerate(rows):
        script = (
            "EFFECT_SCRIPT_INDEX_NONE" if r.script_index is None else str(r.script_index)
        )
        parts.append("  {")
        parts.append(f"    {r.card},")
        parts.append(f"    {r.kind},")
        parts.append(f"    {r.type_name},")
        parts.append(f"    {r.code},")
        parts.append(f"    {r.category},")
        parts.append(f"    {r.flags},")
        parts.append(f"    {r.condition},")
        parts.append(f"    {r.cost},")
        parts.append(f"    {r.target},")
        parts.append(f"    {r.operation},")
        parts.append(f"    {script},")
        parts.append(f"  }}, /* row {i} */")
    parts.append("};")
    parts.append("")

    # Event index: TRIGGER/CONTINUOUS rows grouped by event enum order.
    event_rows: list[int] = []
    counts = [0] * len(event_order)
    for k in range(len(event_order)):
        for i, r in enumerate(rows):
            if r.is_event and r.event_index == k:
                event_rows.append(i)
                counts[k] += 1
    if not event_rows:
        event_rows_body = ["  0,"]
    else:
        event_rows_body = _wrap_numbers(event_rows)
    parts.append(
        "static const u16 sEffectEventRows[] __attribute__((section(\".text\"))) = {"
    )
    parts.extend(event_rows_body)
    parts.append("};")
    parts.append("")

    starts: list[int] = []
    running = 0
    for k in range(len(event_order)):
        starts.append(running)
        running += counts[k]
    starts.append(running)
    parts.append(
        "static const u16 sEffectEventStart[EFFECT_EVENT_COUNT + 1] "
        "__attribute__((section(\".text\"))) = {"
    )
    parts.extend(_wrap_numbers(starts))
    parts.append("};")
    parts.append("")

    mask = 0
    for r in rows:
        mask |= 1 << r.kind_value
    parts.append(f"#define EFFECT_REGISTRY_KIND_MASK 0x{mask:02X}u")
    parts.append("")

    # while conditions (sEffectWhileConds), then the passive RULE flags, one row per card (not Effect rows: they have
    # no script and no event). Both number their conditions with while_table, which the script table uses too.
    parts.extend(render_while_table(manifest.get("scripts", [])))
    parts.extend(render_rule_table(manifest.get("scripts", []), load_card_ids()))
    parts.extend(render_equip_table(manifest.get("scripts", []), load_card_ids()))
    parts.extend(render_gy_ignition_table(manifest.get("scripts", []), load_card_ids()))
    parts.extend(render_hand_ignition_table(manifest.get("scripts", []), load_card_ids()))
    return "\n".join(parts)


def _wrap_numbers(values: list[int], per_line: int = 12) -> list[str]:
    lines = []
    for i in range(0, len(values), per_line):
        chunk = values[i:i + per_line]
        lines.append("  " + ", ".join(str(v) for v in chunk) + ",")
    return lines


def render_scripts_table(scripts: list[dict], source_label: str,
                         card_ids: Optional[dict[str, int]] = None) -> str:
    """Text of src_custom/generated/effect_scripts_table.inc for the given script rows."""
    raw_scripts = scripts  # RULE entries (grant rows) are not in the expanded list
    # A fresh shared filter table for this render: the while conditions index it while the rows expand, and render_registry
    # (run right after render_scripts_table in main) reuses it. Each in-memory check render starts from an empty table.
    global _SHARED_FILTERS
    _SHARED_FILTERS = FilterTable(card_ids if card_ids is not None else load_card_ids())
    scripts = expand_scripts(scripts)
    decls: list[str] = []
    seen_cb: set[str] = set()
    for s in scripts:
        ca = s.get("canActivate")
        if ca and ca not in seen_cb:
            decls.append(f"u8 {ca}(void);")
            seen_cb.add(ca)
        af = s.get("afterSteps")
        if af and af not in seen_cb:
            decls.append(f"void {af}(void);")
            seen_cb.add(af)

    card_table = card_ids if card_ids is not None else load_card_ids()
    filters = _shared_filters(card_table)
    symbols = steps_symbols(scripts)
    # EffectScript.eventFilter: the filter index of "event_filter" (0 = none). Indexed before the filter table renders.
    event_filters = [filters.index_for(s["_event_filter"] or s["_tributed_filter"], s["cardId"])
                     if (s.get("_event_filter") or s.get("_tributed_filter")) else 0
                     for s in scripts]
    step_blocks = [emit_steps(s["cardId"], sym, s["steps"], filters, s["_trigger"])
                   for s, sym in zip(scripts, symbols)]
    _, while_index = while_table(raw_scripts)
    global _SHARED_STEPS_RENDERED
    # Register the while filters (after the step filters, so no existing index moves) before the grants and the filter table render.
    for kind_param in while_index:
        if kind_param[1].startswith("@"):
            resolve_while_param(kind_param[1])
    while_conds = [_while_index(s, while_index) for s in scripts]
    _SHARED_STEPS_RENDERED = True
    # EffectScript.summonMode: the EFFECT_SUMMON_* bits of "summon_mode" (0 = any summon, every other row).
    summon_modes = [s.get("_summon_mode", 0) for s in scripts]
    # RULE grants index their filters too, so they are rendered before the filter table (a fixed order).
    grant_lines = render_grant_table(raw_scripts, card_table, filters, while_index)

    parts: list[str] = [
        "/* AUTO-GENERATED by tools/generate_effect_scripts.py — do not edit. */",
        f"/* Source: {source_label} */",
        "",
    ]
    if decls:
        parts.extend(decls)
        parts.append("")

    # Filters (and their name strings) come before the step arrays that reference them.
    parts.extend(filters.render())
    parts.extend(grant_lines)

    parts.extend(step_blocks)

    parts.append(
        "static const struct EffectScript sEffectScripts[] "
        "__attribute__((section(\".text\"))) = {"
    )
    for s, sym, event_filter, while_cond, summon_mode in zip(scripts, symbols, event_filters, while_conds,
                                                             summon_modes):
        card = s["cardId"]
        kind = KIND_ENUM[s["kind"]]
        meta = META_ENUM[s.get("meta", "NONE")]
        can = s.get("canActivate") or "NULL"
        after = s.get("afterSteps") or "NULL"
        parts.append("  {")
        parts.append(f"    {card},")
        parts.append(f"    {kind},")
        parts.append(f"    ARRAY_COUNT({sym}),")
        parts.append(f"    {sym},")
        parts.append(f"    {{ {meta}, 0, 0 }},")
        parts.append(f"    {can},")
        parts.append(f"    {after},")
        parts.append(f"    {event_filter},")
        parts.append(f"    {while_cond},")
        parts.append(f"    {summon_mode},")
        parts.append("  },")
    parts.append("};")
    parts.append("")
    return "\n".join(parts)


NOTES_PATH = ROOT / "tools" / "effect_scripts_notes.json"


def check_no_entry_comments(scripts: list) -> None:
    """Design notes live in tools/effect_scripts_notes.json, not on manifest entries."""
    bad = [s.get("cardId", "?") for s in scripts if "comment" in s]
    if bad:
        raise SystemExit(f"manifest entries carry \"comment\" ({', '.join(bad[:5])}"
                         f"{', ...' if len(bad) > 5 else ''}); put the note in "
                         f"{NOTES_PATH.relative_to(ROOT)} under its cardId instead")


# DT5 (filter-index width guard): every C field, parameter and RAM array that carries a sEffectFilters index, with the header that
# declares it. The index of the largest filter must fit each declared unsigned width, or the build fails (a u8 index past 255
# wraps to 0, which matches every card).
FILTER_INDEX_CARRIERS = (
    ("include/effect_scripts.h", r"\bu(\d+) filter;", "EffectScriptStep.filter"),
    ("include/effect_scripts.h", r"\bu(\d+) perFilter;", "EffectScriptStep.perFilter"),
    ("include/effect_scripts.h", r"\bu(\d+) eventFilter;", "EffectScript.eventFilter"),
    ("include/effect_skeleton.h", r"\bu(\d+) subFilter;", "EffectScriptMeta.subFilter"),
    ("include/effect.h", r"\bu(\d+) filter; /\* index into sEffectFilters", "EffectGrantRow.filter"),
    ("include/effect_skeleton.h", r"extern u(\d+) gEffectTimedGrantFilter\[", "gEffectTimedGrantFilter"),
    ("include/effect_skeleton.h", r"void EffectTimedGrant_Set\(u8 fixedDuelist, u64 rules, u(\d+) filter\)", "EffectTimedGrant_Set.filter"),
    ("include/effect_skeleton.h", r"EffectFilter_MatchCard\(u(\d+) filterIndex", "EffectFilter_MatchCard.filterIndex"),
    ("include/effect_skeleton.h", r"EffectFilter_MatchCardOwnedBy\(u(\d+) filterIndex", "EffectFilter_MatchCardOwnedBy.filterIndex"),
    ("include/effect_skeleton.h", r"EffectSkeleton_RecordDelayedDestroy\(u8 fixedDuelist, u(\d+) filter", "EffectSkeleton_RecordDelayedDestroy.filter"),
    ("include/effect_skeleton.h", r"u8 ExtraHoldsWithLast\(u(\d+) filterIndex", "ExtraHoldsWithLast.filterIndex"),
)


def check_filter_index_widths() -> None:
    """Every declared filter-index carrier must hold the largest sEffectFilters index (len - 1) at its declared width."""
    largest = len(_shared_filters().keys) - 1
    for rel, pattern, label in FILTER_INDEX_CARRIERS:
        text = (ROOT / rel).read_text(encoding="utf-8")
        found = [int(width) for width in re.findall(pattern, text)]
        if not found:
            raise SystemExit(f"filter width check: {label} is not declared in {rel} (pattern {pattern!r})")
        for bits in found:
            if bits not in (8, 16, 32) or largest > (1 << bits) - 1:
                raise SystemExit(f"filter index {largest} does not fit {label} (declared u{bits} in {rel}); "
                                 f"widen the field to u16")
    print(f"filter widths ok ({len(FILTER_INDEX_CARRIERS)} carriers, largest index {largest})")


def generate(manifest_path: Path, out_path: Path, registry_path: Path) -> None:
    data = json.loads(manifest_path.read_text(encoding="utf-8"))
    scripts = data.get("scripts", [])
    if not scripts:
        raise SystemExit("manifest has no scripts")
    check_no_entry_comments(scripts)

    table_text = render_scripts_table(scripts, str(manifest_path.relative_to(ROOT)))
    check_filter_index_widths()
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(table_text, encoding="utf-8")
    print(f"wrote {out_path.relative_to(ROOT)} ({len(scripts)} scripts)")

    reg_text = render_registry(manifest_path)
    registry_path.parent.mkdir(parents=True, exist_ok=True)
    registry_path.write_text(reg_text, encoding="utf-8")
    n_rows = reg_text.count("  }, /* row ")
    print(f"wrote {registry_path.relative_to(ROOT)} ({n_rows} effects)")


# Every SK_ op, with a filter on each op that takes one. Rendered in memory only.
SKELETON_SAMPLE_SCRIPT = {
    "cardId": "SKELETON_SAMPLE",
    "kind": "SPELL",
    "steps": [
        {"op": "SK_DRAW", "who": "SELF", "count": 1},
        {"op": "SK_DRAW", "who": "OPP", "to_hand_size": 4},
        {"op": "SK_RETURN_TO_DECK", "who": "OPP", "zone": "HAND", "count": 1, "filter": {"card_kind": "MONSTER"}},
        {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500},
        {"op": "SK_CHANGE_LP_PER_COUNT", "who": "OPP", "count_who": "BOTH", "zone": "GRAVEYARD", "each": -100,
         "filter": {"card_kind": "MONSTER"}},
        {"op": "SK_MILL", "who": "BOTH", "count": 2},
        {"op": "SK_DISCARD", "who": "OPP", "count": 1},
        {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
         "filter": {"card_kind": "MONSTER", "face_up_only": True, "atk_min": 1500}},
        {"op": "SK_BANISH", "who": "OPP", "zone": "FIELD", "count": 1, "pick": True},
        {"op": "SK_RETURN_TO_HAND", "who": "OPP", "count": "ALL",
         "filter": {"card_kind": "MONSTER", "type": "DRAGON", "level_max": 4}},
        {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 1,
         "filter": {"name_contains": "Dragon", "exclude_self": True}},
        {"op": "SK_SEARCH", "count": 1,
         "filter": {"card_kind": "SPELL_OR_TRAP", "card_id": "DARK_MAGICIAN"}},
        {"op": "SK_ADD_FROM_GY", "count": 1,
         "filter": {"card_kind": "MONSTER", "attribute": "LIGHT", "def_max": 2000}},
        {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1,
         "filter": {"card_kind": "MONSTER", "level_min": 5}},
        {"op": "SK_STAGE", "who": "SELF", "mode": "TEMP", "count": "ALL", "amount": 1,
         "filter": {"card_kind": "MONSTER", "face_up_only": True}},
        {"op": "SK_STAGE", "mode": "SELF_PERM", "amount": -1},
        {"op": "SK_STAGE", "who": "SELF", "mode": "TURN", "count": 1, "amount": 2,
         "filter": {"card_kind": "MONSTER", "level_max": 2}},
        {"op": "SK_STAGE", "mode": "SELF_TURN", "amount": 3},
        {"op": "SK_STAGE_PER_COUNT", "who": "SELF", "zone": "GRAVEYARD", "amount": 1,
         "filter": {"card_kind": "MONSTER"}},
        {"op": "SK_STAGE", "who": "SELF", "mode": "PERM", "count": 1, "amount": 1,
         "filter": {"card_kind": "MONSTER"}, "include_face_down": True},
        {"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH",
         "filter": {"card_kind": "MONSTER", "level_min": 1, "level_max": 1}},
        {"op": "SK_ADD_COUNTER", "count": 1, "max": 1, "stages": 1},
        {"op": "SK_REMOVE_COUNTER", "count": 2, "stages": 1},
        {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True},
        {"op": "SK_CHANGE_LP", "who": "SELF", "amount": "HALF"},
        {"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER", "face_up_only": True}, "pick": True},
        {"op": "SK_TRIBUTE"},
        {"op": "SK_SEND_SELF_TO_GY"},
        {"op": "SK_SKIP_DRAW_PHASE", "who": "OPP", "count": 2},
        {"op": "SK_ATK_SCALE", "who": "SELF", "count": "ALL", "factor": "DOUBLE",
         "filter": {"card_kind": "MONSTER", "type": "MACHINE", "face_up_only": True}},
        {"op": "SK_ATK_SCALE", "who": "OPP", "count": 1, "factor": "HALF"},
        {"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "TOGGLE", "pick": True,
         "filter": {"card_kind": "MONSTER", "face_up_only": True}},
        {"op": "SK_CHANGE_POSITION", "who": "OPP", "count": "ALL", "position": "ATTACK"},
        {"op": "SK_TOKEN", "who": "SELF", "count": 2, "token": "MOON_TOKEN", "position": "DEFENSE"},
        {"op": "SK_COIN"}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
        {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 2, "exact": True,
         "filter": {"card_kind": "MONSTER", "attribute": "AQUA"}},
        {"op": "SK_DISCARD", "who": "SELF", "count": 1, "exact": True},
        {"op": "SK_DESTROY_SELF"},
    ],
}


# One in-memory trigger entry per trigger (card ids are real; nothing is written to disk).
SKELETON_TRIGGER_SAMPLES = [
    # PG44 (Pandemonium): a Field Spell row on any card's send from the field by an effect (the owner decides; the search level is LAST CARD).
    {"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY", "from": "FIELD", "cause": "EFFECT", "optional": True,
     "decider": "EVENT_OWNER", "event_filter": {"card_kind": "MONSTER", "name_contains": "Archfiend"},
     "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "name_contains": "Archfiend", "level_lt_last": True}}]},
    # PG42 (Forced Requisition): the controller's discard runs the face-up Trap (stays_on_field); the opponent discards the event's count.
    {"cardId": "FORCED_REQUISITION", "kind": "TRAP", "trigger": "TRAP_ON_MY_DISCARD", "stays_on_field": True,
     "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": "EVENT", "pick": True, "picker": "OPP"}]},
    # PG30 (Morale Boost): an Equip Spell registered on (ON_ANY_EQUIP) or left (ON_ANY_EQUIP_LEAVE) its monster; a face-up Spell row.
    {"cardId": "MORALE_BOOST", "kind": "SPELL", "trigger": "ON_ANY_EQUIP", "stays_on_field": True, "show_text": False,
     "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": 1000}]},
    {"cardId": "MORALE_BOOST", "kind": "SPELL", "trigger": "ON_ANY_EQUIP_LEAVE", "stays_on_field": True, "show_text": False,
     "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -1000}]},
    # PG28 (Vampire Baby): the Battle Phase end row that summons the remembered battle kill (the note row is ON_BATTLE_DESTROYS).
    {"cardId": "VAMPIRE_BABY", "trigger": "ON_END_OF_BATTLE_PHASE", "optional": True,
     "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "remembered": True}]},
    {"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "from": ["FIELD", "HAND"], "cause": "EFFECT",
     "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "BLUE_EYES_WHITE_DRAGON"}}]},
    # PG18 (Watapon): a hand row for the card added from its owner's Deck by a card effect (EFFECT_EVENT_ON_ADDED_FROM_DECK).
    {"cardId": "WATAPON", "trigger": "ON_ADDED_TO_HAND_FROM_DECK", "optional": True,
     "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_id": "WATAPON"}}]},
    {"cardId": "FIRE_PRINCESS", "trigger": "ON_LP_GAIN", "who": "SELF",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "EVENT", "sign": -1, "mul": 1}}]},
    {"cardId": "DARK_ROOM_OF_NIGHTMARE", "kind": "SPELL", "trigger": "ON_EFFECT_DAMAGE", "who": "OPP",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -300}]},
    {"cardId": "PALADIN_OF_WHITE_DRAGON", "trigger": "ON_ATTACK_DECLARED",
     "event_filter": {"card_kind": "MONSTER", "face_down_only": True, "defense_only": True},
     "steps": [{"op": "SK_DESTROY", "target": "EVENT"}]},
    {"cardId": "MARSHMALLON", "trigger": "ON_ATTACKED", "timing": "AFTER_DAMAGE",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}]},
    {"cardId": "TORNADO_BIRD", "trigger": "ON_FLIP",
     "steps": [{"op": "SK_RETURN_TO_HAND", "who": "BOTH", "zone": "SPELL_TRAP", "count": 1, "pick": True,
                "filter": {"card_kind": "SPELL_OR_TRAP"}}]},
    {"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE", "meta": "DRAW",
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
    {"cardId": "SEVEN_TOOLS_OF_THE_BANDIT", "kind": "TRAP", "trigger": "TRAP_ON_TRAP",
     "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000},
               {"op": "SK_NEGATE"}]},
    {"cardId": "WAVE_MOTION_CANNON", "kind": "SPELL", "trigger": "SPELL_IGNITION", "stays_on_field": True,
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "THIS_COUNTER", "sign": -1, "mul": 1000}},
               {"op": "SK_SEND_SELF_TO_GY"}]},
    {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "IGNITION",
     "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
                "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
    {"cardId": "DARK_MAGICIAN", "trigger": "PERMANENT",
     "steps": [{"op": "SK_STAGE", "who": "SELF", "mode": "TEMP", "count": "ALL", "amount": 1,
                "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
    {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]},
    {"cardId": "MAGIC_CYLINDER", "trigger": "ON_DESTROYED",
     "steps": [{"op": "SK_MILL", "who": "BOTH", "count": 2}]},
    {"cardId": "DARK_HOLE", "trigger": "ON_BATTLE_DESTROYED",
     "steps": [{"op": "SK_ADD_FROM_GY", "count": 1, "filter": {"card_kind": "MONSTER"}}]},
    {"cardId": "POT_OF_GREED", "kind": "SPELL", "trigger": "ON_STANDBY",
     "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "SPELL_OR_TRAP"}}]},
    {"cardId": "MIRROR_FORCE", "kind": "TRAP", "trigger": "ON_END_PHASE",
     "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1}]},
    {"cardId": "DARKLORD_MARIE", "trigger": "GY_STANDBY",
     "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 200}]},
    {"cardId": "DARKLORD_MARIE", "trigger": "GY_END_PHASE",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -200}]},
    {"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "GY_IGNITION",
     "steps": [{"op": "SK_BANISH_SELF_FROM_GY"},
               {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "filter": {"card_id": "DESTINY_HERO_MALICIOUS"}}]},
    {"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "TRAP_ON_OPP_TURN_START",
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
    {"cardId": "DRAGON_CAPTURE_JAR", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY", "stays_on_field": True,
     "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 500}]},
    {"cardId": "MAGIC_JAMMER", "kind": "TRAP", "trigger": "TRAP_ON_OPP_SPELL",
     "steps": [{"op": "SK_NEGATE"}]},
    {"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT", "stays_on_field": True,
     "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1}]},
    {"cardId": "DRAINING_SHIELD", "kind": "TRAP", "trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN",
     "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]},
    {"cardId": "WIDESPREAD_RUIN", "kind": "TRAP", "trigger": "TRAP_ON_DAMAGE_TAKEN", "stays_on_field": True,
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]},
    {"cardId": "SOLEMN_JUDGMENT", "kind": "TRAP", "trigger": "ON_OPP_ACTIVATE",
     "steps": [{"op": "SK_NEGATE"}]},
    {"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
     "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}, {"op": "SK_NEGATE_ATTACK"}]},
    {"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
     "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500}]},
    {"cardId": "GRAVEKEEPERS_GUARD", "trigger": "ON_BATTLE_DESTROYS",
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
    {"cardId": "EXODIA_THE_FORBIDDEN_ONE", "trigger": "ON_BATTLE_DAMAGE",
     "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1}]},
    {"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON", "summon_mode": "TRIBUTE",
     "tributes_min": 2, "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
    # PG23 (ON_BATTLED): the surviving monster's row; the other monster is the event card (target EVENT).
    {"cardId": "DES_KANGAROO", "trigger": "ON_BATTLED", "self_attacked": True, "self_defense": True,
     "opp_atk_lt_self_def": True, "steps": [{"op": "SK_DESTROY", "target": "EVENT"}]},
    {"cardId": "KING_TIGER_WANGHU", "trigger": "ON_OPP_SUMMON",
     "steps": [{"op": "SK_DESTROY", "target": "EVENT",
                "filter": {"card_kind": "MONSTER", "atk_max": 1400, "face_up_only": True}}]},
    {"cardId": "CURSE_OF_DARKNESS", "kind": "TRAP", "trigger": "TRAP_ON_ANY_SPELL", "stays_on_field": True,
     "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -1000}]},
    {"cardId": "APPROPRIATE", "kind": "TRAP", "trigger": "TRAP_ON_OPP_DRAW", "copy": "FACE_UP", "stays_on_field": True,
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
    {"cardId": "SOUL_LEVY", "kind": "TRAP", "trigger": "TRAP_ON_OPP_SUMMON", "summon_mode": "SPECIAL", "stays_on_field": True,
     "steps": [{"op": "SK_MILL", "who": "OPP", "count": 3}]},
    {"cardId": "SOLEMN_WISHES", "kind": "TRAP", "trigger": "TRAP_ON_MY_DRAW", "copy": "FACE_UP", "stays_on_field": True,
     "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 500}]},
    {"cardId": "FATAL_ABACUS", "kind": "TRAP", "trigger": "TRAP_ON_CARD_SENT_TO_GY", "stays_on_field": True,
     "event_filter": {"card_kind": "MONSTER"},
     "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_OWNER", "amount": -500}]},
    {"cardId": "MYSTICAL_SPACE_TYPHOON", "kind": "SPELL", "trigger": "ACTIVATE",
     "steps": [{"op": "SK_REQUIRE", "who": "SELF", "hand_min": 1, "gy_min": 1, "card_on_field": "DARK_MAGICIAN",
                "lp_min": 1000, "opp_lp_min": 500, "hand_max": 6},
               {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True},
               {"op": "SK_CHANGE_LP", "who": "SELF", "amount": "HALF"}]},
    {"cardId": "ARMED_DRAGON_LV5", "trigger": "IGNITION",
     "steps": [{"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER"}, "pick": True},
               {"op": "SK_SEND_SELF_TO_GY"}]},
    {"cardId": "LEVEL_LIMIT_AREA_B", "kind": "SPELL", "trigger": "PERMANENT",
     "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": "ALL", "position": "DEFENSE",
                "filter": {"card_kind": "MONSTER", "level_min": 4}}]},
    # HAND_IGNITION (PG15, Warrior of Atlantis): the hand cost, then the search; its rejections are check_hand_ignition's.
    {"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION", "opt": False,
     "steps": [{"op": "SK_DISCARD_SELF"}, {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "A_LEGENDARY_OCEAN"}}]},
]

# Trap window (TRAP_ON_ATTACK): a continuous attack-window trap that stages the attacker, rendered on its own.
TRAP_WINDOW_SAMPLE = {
    "cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
    "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "TEMP", "amount": -1},
              {"op": "SK_NEGATE_ATTACK"}],
}

# TRAP_ON_ATTACK / target ATTACKER / SK_NEGATE_ATTACK rejections: (entry, fragment of the SystemExit message).
TRAP_WINDOW_REJECTS = [
    ({"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_NEGATE_ATTACK"}]}, "is for Trap cards; BLUE_EYES_WHITE_DRAGON is a NORMAL_CARD"),
    ({"cardId": "MONSTER_REBORN", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_NEGATE_ATTACK"}]}, "is for Trap cards; MONSTER_REBORN is a SPELL_CARD"),
    ({"cardId": "NEGATE_ATTACK", "kind": "SPELL", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_NEGATE_ATTACK"}]}, "kind must be TRAP"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_NEGATE_ATTACK"}]}, "SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "steps": [{"op": "SK_NEGATE_ATTACK"}]},
     "SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]},
     "a step with target ATTACKER is only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_DRAW", "target": "ATTACKER", "who": "SELF", "count": 1}]},
     "target is not used by this op"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_DESTROY", "target": "DEFENDER"}]}, "is not one of ['ATTACKER', 'EVENT']"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_DESTROY", "target": "ATTACKER", "who": "OPP"}]}, "unknown keys ['who']"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_BANISH", "target": "ATTACKER", "zone": "MONSTERS", "count": 1}]},
     "unknown keys ['count', 'zone']"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_RETURN_TO_HAND", "target": "ATTACKER", "pick": True}]},
     "unknown keys ['pick']"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "SELF_PERM", "amount": 1}]},
     "with target ATTACKER mode must be PERM, TEMP or TURN"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "TEMP"}]}, "missing keys ['amount']"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "TEMP", "amount": 0}]},
     "amount must be non-zero"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
      "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"]}]},
     "SK_BIND needs trigger ACTIVATE"),
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "ON_SUMMON", "stays_on_field": True,
      "steps": [{"op": "SK_NEGATE_ATTACK"}]},
     "stays_on_field is only for trigger ACTIVATE, TRAP_ON_ATTACK"),
]


# Trap event triggers (TRAP_ON_*, TRAP_EVENT_TRIGGERS): rejected shapes, with a fragment of the SystemExit message.
TRAP_EVENT_REJECTS = [
    ({"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT",
      "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1}]}, "is for Trap cards; BLUE_EYES_WHITE_DRAGON is a NORMAL_CARD"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "TRAP_ON_OPP_SPELL",
      "steps": [{"op": "SK_NEGATE"}]}, "kind must be TRAP"),
    ({"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "TRAP_ON_MY_STANDBY needs stays_on_field true"),
    ({"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{"op": "SK_NEGATE"}]}, "SK_NEGATE is only valid in an ON_OPP_ACTIVATE, TRAP_ON_OPP_SPELL or TRAP_ON_TRAP entry"),
    ({"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]},
     "a step with target ATTACKER is only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry"),
    ({"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_DAMAGE_TAKEN", "stays_on_field": True,
      "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]},
     "a step with target ATTACKER is only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry"),
    ({"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN",
      "steps": [{"op": "SK_NEGATE_ATTACK"}]}, "SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry"),
    ({"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT",
      "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"]}]}, "SK_BIND needs trigger ACTIVATE"),
    ({"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT",
      "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "TEMP", "amount": 1}]},
     "a step with target ATTACKER is only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry"),
    ({"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT",
      "steps": [{"op": "SK_DESTROY_SELF"}]}, "SK_DESTROY_SELF is appended by the generator"),
]

# One accepted entry per trigger shape the checks below inspect: TRAP_ON_DIRECT_DAMAGE_TAKEN may name the attacker.
TRAP_EVENT_ATTACKER_SAMPLE = {
    "cardId": "DRAINING_SHIELD", "kind": "TRAP", "trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN", "stays_on_field": True,
    "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "TEMP", "amount": -1}],
}


def check_trap_event_rejections() -> None:
    """Trap event triggers: every rejected shape raises with its fragment; the accepted shapes keep the right flags."""
    for entry, fragment in TRAP_EVENT_REJECTS:
        try:
            render_scripts_table([entry], "in-memory trap event rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"trap event {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"trap event {entry} was accepted; it must be rejected")

    # A Set trap that is not continuous leaves the field: SK_DESTROY_SELF is added. A continuous one keeps it.
    once = expand_scripts([{"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "TRAP_ON_OPP_TURN_START",
                        "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}])[0]
    if [st["op"] for st in once["steps"]] != ["SHOW_TEXT", "SK_DRAW", "SK_DESTROY_SELF", "END"]:
        raise SystemExit(f"trap event (not continuous) steps: {[st['op'] for st in once['steps']]}")
    cont = expand_scripts([{"cardId": "ROBBIN_GOBLIN", "kind": "TRAP", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT",
                        "stays_on_field": True, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1}]}])[0]
    if "SK_DESTROY_SELF" in [st["op"] for st in cont["steps"]]:
        raise SystemExit("a continuous trap event entry gets SK_DESTROY_SELF")

    # Every trap event row is per copy (each face-up or Set copy fires), and TRAP_ON_DAMAGE_TAKEN has both rows.
    rows, _ = build_registry_rows({"scripts": [TRAP_EVENT_ATTACKER_SAMPLE], "effects": []})
    if len(rows) != 1 or "EFFECT_FLAG_PER_COPY" not in rows[0].flags \
            or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags or rows[0].event_index is None:
        raise SystemExit(f"trap event sample registry row lacks its flags: {rows}")
    damage = [{"cardId": "DRAINING_SHIELD", "kind": "TRAP", "trigger": "TRAP_ON_DAMAGE_TAKEN", "steps":
               [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}]
    rows, _ = build_registry_rows({"scripts": damage, "effects": []})
    codes = sorted(r.code for r in rows)
    if codes != ["EFFECT_EVENT_ON_BATTLE_DAMAGE", "EFFECT_EVENT_ON_LP_LOSS"]:
        raise SystemExit(f"TRAP_ON_DAMAGE_TAKEN rows: {codes}")
    print(f"trap event rejections ok ({len(TRAP_EVENT_REJECTS)} cases)")


def check_trap_window_rejections() -> None:
    """TRAP_ON_ATTACK, target ATTACKER and SK_NEGATE_ATTACK: every rejected shape raises with its fragment.

    The sample entries must register the window flag (and the stays flag when they have it)."""
    for entry, fragment in TRAP_WINDOW_REJECTS:
        try:
            render_scripts_table([entry], "in-memory trap window rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"trap window {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"trap window {entry} was accepted; it must be rejected")
    rows, _ = build_registry_rows({"scripts": [TRAP_WINDOW_SAMPLE], "effects": []})
    if len(rows) != 1 or "EFFECT_FLAG_WINDOW_ATTACK" not in rows[0].flags \
            or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags or rows[0].kind != "EFFECT_KIND_TRAP":
        raise SystemExit(f"trap window sample registry row lacks its flags or kind: {rows}")
    print(f"trap window rejections ok ({len(TRAP_WINDOW_REJECTS)} cases)")


# SK_DESTROY_AT_END_PHASE rejection cases: (step, fragment of the SystemExit message).
DELAYED_DESTROY_REJECTS = [
    ({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "count": 1}, "unknown keys ['count']"),
    ({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "zone": "MONSTERS"}, "unknown keys ['zone']"),
    ({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "pick": True}, "pick is not used by this op"),
    ({"op": "SK_DESTROY_AT_END_PHASE", "filter": {"card_kind": "MONSTER"}}, "missing keys ['who']"),
    ({"op": "SK_DESTROY_AT_END_PHASE", "who": "NOBODY"}, "who 'NOBODY' is not one of"),
]


def check_delayed_destroy_rejections() -> None:
    """Every rejected SK_DESTROY_AT_END_PHASE shape must raise; the valid sample is rendered above."""
    for step, fragment in DELAYED_DESTROY_REJECTS:
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}
        try:
            render_scripts_table([entry], "in-memory delayed destroy rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_DESTROY_AT_END_PHASE {step}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_DESTROY_AT_END_PHASE {step} was accepted; it must be rejected")
    print(f"delayed destroy rejections ok ({len(DELAYED_DESTROY_REJECTS)} cases)")


# SK_SKIP_DRAW_PHASE rejection cases: (step, fragment of the SystemExit message).
SKIP_DRAW_REJECTS = [
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "BOTH", "count": 1}, "who 'BOTH' is not SELF or OPP"),
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "NOBODY"}, "who 'NOBODY' is not SELF or OPP"),
    ({"op": "SK_SKIP_DRAW_PHASE", "count": 1}, "missing keys ['who']"),
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "OPP", "count": 0}, "count must be an integer in 1..3"),
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "OPP", "count": 4}, "count must be an integer in 1..3"),
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "OPP", "count": "ALL"}, "count must be an integer in 1..3"),
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "OPP", "zone": "MONSTERS"}, "unknown keys ['zone']"),
    ({"op": "SK_SKIP_DRAW_PHASE", "who": "OPP", "pick": True}, "unknown keys ['pick']"),
]


def check_skip_draw_rejections() -> None:
    """Every rejected SK_SKIP_DRAW_PHASE shape must raise with its fragment; the sample above renders the valid shape."""
    for step, fragment in SKIP_DRAW_REJECTS:
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}
        try:
            render_scripts_table([entry], "in-memory skip draw rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_SKIP_DRAW_PHASE {step}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_SKIP_DRAW_PHASE {step} was accepted; it must be rejected")
    permanent = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                 "steps": [{"op": "SK_SKIP_DRAW_PHASE", "who": "OPP"}]}
    try:
        render_scripts_table([permanent], "in-memory skip draw permanent rejection")
    except SystemExit as exc:
        if "not allowed in a PERMANENT entry" not in str(exc):
            raise SystemExit(f"SK_SKIP_DRAW_PHASE in PERMANENT: message {exc} lacks the PERMANENT fragment")
    else:
        raise SystemExit("SK_SKIP_DRAW_PHASE in a PERMANENT entry was accepted; it must be rejected")
    valid = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [{"op": "SK_SKIP_DRAW_PHASE", "who": "SELF"}]}
    text = render_scripts_table([valid], "in-memory skip draw default count")
    if "{ EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE, EFFECT_WHO_SELF, 0, 1, 0, 0 }" not in text:
        raise SystemExit("SK_SKIP_DRAW_PHASE who SELF with no count must render count 1")
    print(f"skip draw phase rejections ok ({len(SKIP_DRAW_REJECTS)} cases)")


# SK_TAKE_CONTROL / SK_SWAP_CONTROL: rejection cases (step, fragment of the SystemExit message) and the valid shapes.
TAKE_CONTROL_REJECTS = [
    ({"op": "SK_TAKE_CONTROL", "who": "SELF"}, "who 'SELF' is not OPP"),
    ({"op": "SK_TAKE_CONTROL", "count": 2}, "count must be 1 or ALL, got 2"),
    ({"op": "SK_TAKE_CONTROL", "count": "ALL", "pick": True}, "pick needs count 1"),
    ({"op": "SK_TAKE_CONTROL", "pick": "yes"}, "pick must be true or false"),
    ({"op": "SK_TAKE_CONTROL", "until": "TURN"}, "until 'TURN' is not one of"),
    ({"op": "SK_TAKE_CONTROL", "zone": "MONSTERS"}, "unknown keys ['zone']"),
    ({"op": "SK_TAKE_CONTROL", "mine": "SELF"}, "unknown keys ['mine']"),
]
SWAP_CONTROL_REJECTS = [
    ({"op": "SK_SWAP_CONTROL"}, "missing keys ['mine']"),
    ({"op": "SK_SWAP_CONTROL", "mine": "OPP"}, "mine 'OPP' is not SELF or PICK"),
    ({"op": "SK_SWAP_CONTROL", "mine": "PICK"}, "mine PICK needs pick true"),
    ({"op": "SK_SWAP_CONTROL", "mine": "SELF", "pick": "yes"}, "pick must be true or false"),
    ({"op": "SK_SWAP_CONTROL", "mine": "SELF", "who": "OPP"}, "unknown keys ['who']"),
    ({"op": "SK_SWAP_CONTROL", "mine": "SELF", "count": 1}, "unknown keys ['count']"),
]
# The rendered rows the self-test expects (filter index 0 = no filter).
TAKE_CONTROL_SAMPLE_ROW = "{ EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, 0, 1, EFFECT_TAKE_PERMANENT, 0 }"
SWAP_CONTROL_SAMPLE_ROW = "{ EFFECT_SCRIPT_SK_SWAP_CONTROL, EFFECT_WHO_OPP, EFFECT_STEP_PICK, 0, EFFECT_SWAP_SELF, 0 }"
TAKE_CONTROL_SAMPLE = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [{"op": "SK_TAKE_CONTROL"}]}
SWAP_CONTROL_SAMPLE = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                       "steps": [{"op": "SK_SWAP_CONTROL", "mine": "SELF", "pick": True}]}


# GY_IGNITION (SK_BANISH_SELF_FROM_GY): the rejected shapes raise with their fragment (check_gy_ignition).
_GY_IGNITION_SUMMON = {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "filter": {"card_id": "DESTINY_HERO_MALICIOUS"}}
GY_IGNITION_REJECTS = [
    ({"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "IGNITION", "steps": [{"op": "SK_BANISH_SELF_FROM_GY"}, _GY_IGNITION_SUMMON]},
     "SK_BANISH_SELF_FROM_GY is only valid in a GY_IGNITION entry, not IGNITION"),
    ({"cardId": "DESTINY_HERO_MALICIOUS", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_BANISH_SELF_FROM_GY"}, _GY_IGNITION_SUMMON]},
     "SK_BANISH_SELF_FROM_GY is only valid in a GY_IGNITION entry, not ACTIVATE"),
    ({"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "GY_IGNITION", "steps": [_GY_IGNITION_SUMMON, {"op": "SK_BANISH_SELF_FROM_GY"}]},
     "SK_BANISH_SELF_FROM_GY must be the first step"),
    ({"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "GY_IGNITION",
      "steps": [{"op": "SK_BANISH_SELF_FROM_GY"}, {"op": "SK_BANISH_SELF_FROM_GY"}, _GY_IGNITION_SUMMON]},
     "SK_BANISH_SELF_FROM_GY may appear at most once"),
    ({"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "GY_IGNITION", "stays_on_field": True,
      "steps": [{"op": "SK_BANISH_SELF_FROM_GY"}, _GY_IGNITION_SUMMON]},
     "stays_on_field is only for trigger"),
    ({"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "GY_IGNITION", "fires_without_target": True,
      "steps": [{"op": "SK_BANISH_SELF_FROM_GY"}, _GY_IGNITION_SUMMON]},
     "fires_without_target is only for the gated triggers"),
    ({"cardId": "DESTINY_HERO_MALICIOUS", "trigger": "GY_IGNITION", "steps": [{"op": "SK_BANISH_SELF_FROM_GY", "zone": "GRAVEYARD"}]},
     "unknown keys ['zone']"),
]

# SK_SEARCH "lock_name": (step, fragment of the SystemExit message) for the rejected shapes.
SEARCH_LOCK_REJECTS = [
    ({"op": "SK_SEARCH", "count": 1, "lock_name": False}, "lock_name must be true, got False"),
    ({"op": "SK_SEARCH", "count": 1, "lock_name": "yes"}, "lock_name must be true, got 'yes'"),
    ({"op": "SK_SEARCH", "count": 1, "lock_name": 1}, "lock_name must be true, got 1"),
    ({"op": "SK_SEARCH", "count": 2, "lock_name": True}, "lock_name needs count 1, got 2"),
    ({"op": "SK_SEARCH", "count": "ALL", "lock_name": True}, "lock_name needs count 1, got 'ALL'"),
    ({"op": "SK_ADD_FROM_GY", "count": 1, "lock_name": True}, "unknown keys ['lock_name']"),
    ({"op": "SK_DRAW", "who": "SELF", "lock_name": True}, "unknown keys ['lock_name']"),
    ({"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "lock_name": True}, "unknown keys ['lock_name']"),
]


# SK_STAT_DELTA rejections: (entry, fragment of the SystemExit message).
STAT_DELTA_REJECTS = [
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "TURN"}]},
     "mode must be one of"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "UNTIL_EOT"}]},
     "mode UNTIL_EOT is not valid in a PERMANENT entry"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "UNTIL_EOT",
                 "per": {"who": "SELF", "zone": "HAND"}}]},
     "per is only for mode SCAN"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_COPY", "mode": "HALVE_AND_GIVE", "pick": True}]},
     "unknown keys"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "COPY_ALL"}]},
     "mode must be one of"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_COPY"}]},
     "missing keys ['mode']"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "SWAP_ORIGINAL_ATK_PICKED", "who": "OPP"}]},
     "takes no who"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "HALVE_AND_GIVE", "who": "BOTH"}]},
     "takes no who"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_COPY", "mode": "SWAP_ORIGINAL_ATK_DEF"}]},
     "is only valid in an ACTIVATE SPELL entry"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "TO_SELF"}]},
     "mode TO_SELF is only valid in an ON_SUMMON entry"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_COPY", "mode": "TO_SELF"}]},
     "mode TO_SELF is only valid in an ON_SUMMON entry"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "SCAN"}]},
     "mode SCAN is only valid in a PERMANENT entry"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "DEF", "amount": -300, "mode": "LASTING"}]},
     "mode LASTING is not valid in a PERMANENT entry"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "LASTING",
                 "per": {"who": "SELF", "zone": "HAND"}}]},
     "per is only for mode SCAN"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "SCAN", "this_card": True,
                 "who": "OPP"}]},
     "this_card takes no who or filter"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "LASTING", "this_card": True,
                 "filter": {"card_kind": "MONSTER"}}]},
     "this_card takes no who or filter"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 0, "mode": "LASTING"}]},
     "amount must be non-zero"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 5001, "mode": "LASTING"}]},
     "amount must be an integer in -5000..5000"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "HP", "amount": 500, "mode": "LASTING"}]},
     "stat must be one of"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "LASTING", "who": "MINE"}]},
     "who must be one of"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "SCAN",
                 "per": {"who": "SELF", "zone": "DECK"}}]},
     "per zone must be one of"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500}]},
     "missing keys ['mode']"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -100, "mode": "SCAN", "who": "OPP", "per_level": True,
                 "per": {"who": "SELF", "zone": "HAND"}}]},
     "per_level is exclusive with per and this_card"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 500, "mode": "LASTING", "equipped": True}]},
     "equipped is only for mode SCAN"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 500, "mode": "SCAN", "equipped": True}]},
     "equipped needs an SK_EQUIP entry on the same card"),
    ({"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "LASTING", "target": "ATTACKER"}]},
     "unknown keys ['target']"),
]

# SK_STAT_DELTA accepted shapes and the C row each renders to (a substring of the rendered table).
STAT_DELTA_SAMPLES = [
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -500, "mode": "UNTIL_EOT", "who": "OPP"}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_OPP, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_UNTIL_EOT, 0, -500, 0 }"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "SWAP_ORIGINAL_ATK_DEF"}]},
     "{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_BOTH, EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_DEF, 0, 0, 0 }"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "SWAP_ORIGINAL_ATK_PICKED", "filter": {"card_kind": "MONSTER", "name_contains": "Amazoness"}}]},
     "{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_SELF, EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_PICKED, 0, 0, "),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_COPY", "mode": "HALVE_AND_GIVE"}]},
     "{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_BOTH, EFFECT_STAT_COPY_HALVE_AND_GIVE, 0, 0, 0 }"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_SUMMON",
      "steps": [{"op": "SK_STAT_COPY", "mode": "TO_SELF", "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
     "{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_OPP, EFFECT_STAT_COPY_TO_SELF, 0, 0, "),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 500, "mode": "SCAN", "who": "BOTH",
                 "filter": {"card_kind": "MONSTER"}}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_BOTH, EFFECT_STAT_DELTA_BOTH, 0, 500, "),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -100, "mode": "SCAN",
                 "per": {"who": "SELF", "zone": "HAND"}}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_SELF, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_PER, "
     "(EFFECT_WHO_SELF | (EFFECT_ZONE_HAND << EFFECT_STAT_DELTA_PER_ZONE_SHIFT)), -100, 0 }"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "DEF", "amount": 300, "mode": "LASTING", "this_card": True}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_SELF, EFFECT_STAT_DELTA_DEF | EFFECT_STAT_DELTA_LASTING | "
     "EFFECT_STAT_DELTA_THIS_CARD, 0, 300, 0 }"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -500, "mode": "LASTING", "who": "OPP"}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_OPP, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_LASTING, 0, -500, 0 }"),
]


def check_stat_delta() -> None:
    """SK_STAT_DELTA: every rejected shape raises with its fragment; each accepted sample renders its C row."""
    for entry, fragment in STAT_DELTA_REJECTS:
        try:
            render_scripts_table([entry], "in-memory SK_STAT_DELTA rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_STAT_DELTA {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_STAT_DELTA {entry['steps']} was accepted; it must be rejected")
    for entry, row in STAT_DELTA_SAMPLES:
        text = render_scripts_table([entry], "in-memory SK_STAT_DELTA sample")
        if row not in text:
            raise SystemExit(f"SK_STAT_DELTA sample did not render {row!r}")
    print(f"SK_STAT_DELTA ok ({len(STAT_DELTA_REJECTS)} rejections, {len(STAT_DELTA_SAMPLES)} samples)")


# B1 (Forbidden Lance, Reptilianne Medusa, Viper, Hydra, Ancient Gear Soldier): the pick, the ATK-zero, the PICKED and TARGET_LEAVES
# binds and atk_final_max shapes. Each rejected shape raises with its fragment; each sample renders its C row.
B1_SPELL_PICK = {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -800, "mode": "UNTIL_EOT", "who": "BOTH", "pick": True,
                 "filter": {"card_kind": "MONSTER", "face_up_only": True}}
B1_PICKED_BIND = {"op": "SK_BIND", "target": "PICKED", "rules": ["IMMUNE_TO_SPELLS"], "until": "END_OF_TURN"}
B1_REJECTS = [
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "SCAN", "pick": True}]},
     "pick is only for mode LASTING or UNTIL_EOT"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 0, "mode": "LASTING", "who": "OPP"}]},
     "set_to 0 needs stat ATK, mode LASTING or UNTIL_EOT, and pick true"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "DEF", "set_to": 0, "mode": "LASTING", "pick": True}]},
     "set_to 0 with pick is for stat ATK"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -100, "mode": "UNTIL_EOT", "pick": True, "this_card": True}]},
     "pick and this_card are exclusive"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -100, "mode": "UNTIL_EOT", "pick": True,
                 "per": {"who": "SELF", "zone": "HAND"}}]},
     "pick takes no per, per_level or equipped"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "filter": {"card_kind": "MONSTER"}},
                {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "PRIOR", "mul": 200}, "mode": "UNTIL_EOT",
                 "pick": True}]},
     "pick takes a number amount"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TAKE_CONTROL", "who": "OPP", "pick": True, "filter": {"card_kind": "MONSTER", "atk_final_max": 1}}]},
     "atk_final_max must be 0"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TAKE_CONTROL", "who": "OPP", "pick": True, "filter": {"atk_final_max": 0}}]},
     "atk_final_max needs card_kind MONSTER"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [B1_PICKED_BIND]},
     "needs an SK_STAT_DELTA pick before it"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [B1_SPELL_PICK, {"op": "SK_BIND", "target": "PICKED", "rules": ["IMMUNE_TO_SPELLS"], "until": "PERMANENT"}]},
     "until must be one of"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [B1_SPELL_PICK, {"op": "SK_BIND", "target": "PICKED", "rules": ["IMMUNE_TO_SPELLS"], "until": "END_OF_TURN",
                                "who": "OPP"}]},
     "unknown keys ['who']"),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [B1_SPELL_PICK, {"op": "SK_BIND", "target": "PICKED", "rules": ["CANNOT_CHANGE_POSITION"],
                                "until": "TARGET_LEAVES"}]},
     "is a monster lock; it needs trigger IGNITION"),
    # The B1 RULE flag is self-only (the Soldier's own cell): no grant, and no param.
    ({"cardId": "ANCIENT_GEAR_SOLDIER", "trigger": "RULE", "rules": ["ATTACK_LOCKS_OPP_SPELL_TRAP"],
      "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}},
     "a monster grant gives"),
    ({"cardId": "ANCIENT_GEAR_SOLDIER", "trigger": "RULE", "rules": ["ATTACK_LOCKS_OPP_SPELL_TRAP"], "param": 5},
     '"param" is only for'),
]
B1_SAMPLES = [
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [B1_SPELL_PICK, B1_PICKED_BIND]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_BOTH, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_UNTIL_EOT, EFFECT_STAT_DELTA_PICK, -800, "),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "IGNITION",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 0, "mode": "LASTING", "who": "OPP", "pick": True},
                {"op": "SK_BIND", "target": "PICKED", "rules": ["CANNOT_CHANGE_POSITION"], "until": "TARGET_LEAVES"}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_OPP, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_LASTING, "
     "EFFECT_STAT_DELTA_TO_ZERO | EFFECT_STAT_DELTA_PICK, 1, "),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [B1_SPELL_PICK, B1_PICKED_BIND]},
     "{ EFFECT_SCRIPT_SK_BIND, EFFECT_WHO_SELF, 0, EFFECT_BIND_PICKED | EFFECT_BIND_UNTIL_END_OF_TURN, "),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "IGNITION",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 0, "mode": "LASTING", "who": "OPP", "pick": True},
                {"op": "SK_BIND", "target": "PICKED", "rules": ["CANNOT_CHANGE_POSITION"], "until": "TARGET_LEAVES"}]},
     "{ EFFECT_SCRIPT_SK_BIND, EFFECT_WHO_SELF, 0, EFFECT_BIND_PICKED | EFFECT_BIND_UNTIL_TARGET_LEAVES, "),
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TAKE_CONTROL", "who": "OPP", "pick": True, "filter": {"card_kind": "MONSTER", "atk_final_max": 0}}]},
     "EFFECT_FILTER2_FINAL_ATK_ZERO"),
]


def check_b1_blocks() -> None:
    """B1: every rejected pick / zero / PICKED / atk_final_max shape raises with its fragment; each sample renders its row."""
    for entry, fragment in B1_REJECTS:
        try:
            render_scripts_table([entry], "in-memory B1 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"B1 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"B1 {entry['steps']} was accepted; it must be rejected")
    for entry, row in B1_SAMPLES:
        text = render_scripts_table([entry], "in-memory B1 sample")
        if row not in text:
            raise SystemExit(f"B1 sample did not render {row!r}")
    print(f"B1 ok ({len(B1_REJECTS)} rejections, {len(B1_SAMPLES)} samples)")


def check_search_lock_name() -> None:
    """SK_SEARCH "lock_name": true renders the EFFECT_STEP_LOCK_NAME flag in a1; every other value or op is refused."""
    valid = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
             "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER"}, "lock_name": True}]}
    text = render_scripts_table([valid], "in-memory search lock_name sample")
    if "{ EFFECT_SCRIPT_SK_SEARCH, 0, EFFECT_STEP_LOCK_NAME, 1, 0," not in text:
        raise SystemExit("SK_SEARCH lock_name true must render a1 EFFECT_STEP_LOCK_NAME with count 1")
    plain = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
             "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER"}}]}
    if "EFFECT_STEP_LOCK_NAME" in render_scripts_table([plain], "in-memory search without lock_name"):
        raise SystemExit("SK_SEARCH without lock_name must not render EFFECT_STEP_LOCK_NAME")
    for step, fragment in SEARCH_LOCK_REJECTS:
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}
        try:
            render_scripts_table([entry], "in-memory search lock_name rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_SEARCH lock_name {step}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"lock_name {step} was accepted; it must be rejected")
    print(f"search lock_name ok ({len(SEARCH_LOCK_REJECTS)} rejections)")


def check_gy_ignition() -> None:
    """GY_IGNITION: the rejected shapes raise with their fragment; the valid shape renders the banish as the first step, the
    row carries EFFECT_CODE_GY_IGNITION with the OPT flag, the gate is EffectCond_SkeletonGate, and the table lists the card."""
    for entry, fragment in GY_IGNITION_REJECTS:
        try:
            render_scripts_table([entry], "in-memory GY_IGNITION rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"GY_IGNITION {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"GY_IGNITION shape {entry} was accepted; it must be rejected")
    sample = [s for s in SKELETON_TRIGGER_SAMPLES if s["trigger"] == GY_IGNITION_TRIGGER]
    if len(sample) != 1:
        raise SystemExit(f"want one {GY_IGNITION_TRIGGER} trigger sample, got {len(sample)}")
    text = render_scripts_table(sample, "in-memory GY_IGNITION sample")
    if "{ EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY, 0, 0, 0, 0, 0 }" not in text:
        raise SystemExit("SK_BANISH_SELF_FROM_GY must render with no arguments")
    rows, _ = build_registry_rows({"scripts": sample, "effects": []})
    if len(rows) != 1 or rows[0].code != GY_IGNITION_CODE_C or rows[0].kind != "EFFECT_KIND_ACTIVATED":
        raise SystemExit(f"GY_IGNITION row must be EFFECT_CODE_GY_IGNITION of kind ACTIVATED: {rows[0].code} {rows[0].kind}")
    if rows[0].type_name != "EFFECT_TYPE_ACTIVATE" or rows[0].condition != "EffectCond_SkeletonGate":
        raise SystemExit(f"GY_IGNITION row type/condition {rows[0].type_name} {rows[0].condition}")
    if "EFFECT_FLAG_OPT" not in rows[0].flags or "EFFECT_FLAG_PER_COPY" in rows[0].flags:
        raise SystemExit(f"GY_IGNITION row flags must carry OPT and no PER_COPY: {rows[0].flags}")
    if rows[0].code == ACTIVATE_CODE_C:
        raise SystemExit("GY_IGNITION row must not be an EFFECT_CODE_ACTIVATE row (the field menu would run it)")
    table = "\n".join(render_gy_ignition_table(sample, load_card_ids()))
    if "{ DESTINY_HERO_MALICIOUS }" not in table or "EFFECT_GY_IGNITION_ROW_COUNT 1" not in table:
        raise SystemExit(f"GY_IGNITION table must list the sample card once: {table}")
    print(f"gy ignition rules ok ({len(GY_IGNITION_REJECTS)} rejections)")


# HAND_IGNITION (SK_DISCARD_SELF): the sample is Warrior of Atlantis (PG15): discard it from the hand, then add 1 A Legendary Ocean
# from the Deck. OPT is off (the text has no once-per-turn sentence), so the row carries no EFFECT_FLAG_OPT.
_HAND_SEARCH = {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "A_LEGENDARY_OCEAN"}}
HAND_IGNITION_SAMPLE = {"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION", "opt": False,
                        "steps": [{"op": "SK_DISCARD_SELF"}, _HAND_SEARCH]}
HAND_IGNITION_REJECTS = [
    ({"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "IGNITION", "steps": [{"op": "SK_DISCARD_SELF"}, _HAND_SEARCH]},
     "SK_DISCARD_SELF is only valid in a HAND_IGNITION entry, not IGNITION"),
    ({"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "GY_IGNITION", "steps": [{"op": "SK_DISCARD_SELF"}, _HAND_SEARCH]},
     "SK_DISCARD_SELF is only valid in a HAND_IGNITION entry, not GY_IGNITION"),
    ({"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION", "steps": [_HAND_SEARCH, {"op": "SK_DISCARD_SELF"}]},
     "SK_DISCARD_SELF must be the first step of a HAND_IGNITION entry"),
    ({"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION",
      "steps": [{"op": "SK_DISCARD_SELF"}, {"op": "SK_DISCARD_SELF"}, _HAND_SEARCH]},
     "SK_DISCARD_SELF may appear at most once in a HAND_IGNITION entry"),
    ({"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION", "stays_on_field": True,
      "steps": [{"op": "SK_DISCARD_SELF"}, _HAND_SEARCH]},
     "stays_on_field is only for trigger"),
    ({"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION", "fires_without_target": True,
      "steps": [{"op": "SK_DISCARD_SELF"}, _HAND_SEARCH]},
     "fires_without_target is only for the gated triggers"),
]


# DT8a (Turbo Booster): a card may have one HAND_IGNITION and one IGNITION entry (ALLOWED_PLAYER_ACTIVATED_PAIR). Any other pair of
# player-activated entries is refused with the same message as before.
DT8A_PAIR_SAMPLE_IGNITION = {"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "IGNITION", "steps": [{"op": "SK_TRIBUTE"}]}


def check_player_activated_pair() -> None:
    """DT8a: the HAND_IGNITION + IGNITION pair renders (both rows, the hand table lists the card); a pair of ACTIVATE and IGNITION
    on one card is refused with 'two player-activated entries'."""
    pair = [HAND_IGNITION_SAMPLE, DT8A_PAIR_SAMPLE_IGNITION]
    rows, _ = build_registry_rows({"scripts": pair, "effects": []})
    codes = sorted(r.code for r in rows)
    if len(rows) != 2 or HAND_IGNITION_CODE_C not in codes or ACTIVATE_CODE_C not in codes:
        raise SystemExit(f"DT8a pair sample: want one HAND_IGNITION and one ACTIVATE row, got {codes}")
    table = "\n".join(render_hand_ignition_table(pair, load_card_ids()))
    if "{ WARRIOR_OF_ATLANTIS }" not in table or "EFFECT_HAND_IGNITION_ROW_COUNT 1" not in table:
        raise SystemExit(f"DT8a pair sample: the hand table must list the card once: {table}")
    try:
        render_scripts_table([{"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE"},
                              {"cardId": "MONSTER_REBORN", "trigger": "IGNITION", "steps": [{"op": "SK_TRIBUTE"}]}],
                             "in-memory DT8a refused pair")
    except SystemExit as exc:
        if "two player-activated entries" not in str(exc):
            raise SystemExit(f"DT8a refused pair: message {exc} lacks 'two player-activated entries'")
    else:
        raise SystemExit("DT8a refused pair (ACTIVATE and IGNITION on one card) was accepted; it must be rejected")
    print("player-activated pair ok (HAND_IGNITION + IGNITION allowed; ACTIVATE + IGNITION refused)")


def check_hand_ignition() -> None:
    """HAND_IGNITION: the rejected shapes raise with their fragment; the sample renders the discard as the first step, the row
    carries EFFECT_CODE_HAND_IGNITION (kind ACTIVATED, no OPT, no PER_COPY) with the activation gate, and the table lists the card."""
    for entry, fragment in HAND_IGNITION_REJECTS:
        try:
            render_scripts_table([entry], "in-memory HAND_IGNITION rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"HAND_IGNITION {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"HAND_IGNITION shape {entry} was accepted; it must be rejected")
    sample = [HAND_IGNITION_SAMPLE]
    text = render_scripts_table(sample, "in-memory HAND_IGNITION sample")
    if "{ EFFECT_SCRIPT_SK_DISCARD_SELF, 0, 0, 0, 0, 0 }" not in text:
        raise SystemExit("SK_DISCARD_SELF must render with no arguments")
    rows, _ = build_registry_rows({"scripts": sample, "effects": []})
    if len(rows) != 1 or rows[0].code != HAND_IGNITION_CODE_C or rows[0].kind != "EFFECT_KIND_ACTIVATED":
        raise SystemExit(f"HAND_IGNITION row must be EFFECT_CODE_HAND_IGNITION of kind ACTIVATED: {rows[0].code} {rows[0].kind}")
    if rows[0].type_name != "EFFECT_TYPE_ACTIVATE" or rows[0].condition != "EffectCond_SkeletonGate":
        raise SystemExit(f"HAND_IGNITION row type/condition {rows[0].type_name} {rows[0].condition}")
    if "EFFECT_FLAG_OPT" in rows[0].flags or "EFFECT_FLAG_PER_COPY" in rows[0].flags:
        raise SystemExit(f"HAND_IGNITION row with opt false must carry no OPT and no PER_COPY: {rows[0].flags}")
    if rows[0].code == ACTIVATE_CODE_C:
        raise SystemExit("HAND_IGNITION row must not be an EFFECT_CODE_ACTIVATE row (the field menu would run it)")
    table = "\n".join(render_hand_ignition_table(sample, load_card_ids()))
    if "{ WARRIOR_OF_ATLANTIS }" not in table or "EFFECT_HAND_IGNITION_ROW_COUNT 1" not in table:
        raise SystemExit(f"HAND_IGNITION table must list the sample card once: {table}")
    print(f"hand ignition rules ok ({len(HAND_IGNITION_REJECTS)} rejections)")


def check_control_rejections() -> None:
    """Every rejected SK_TAKE_CONTROL / SK_SWAP_CONTROL shape must raise with its fragment, a PERMANENT entry must be refused,
    and the valid shapes must render their rows (default who / count / until, and mine SELF with pick)."""
    for op_name, rejects in (("SK_TAKE_CONTROL", TAKE_CONTROL_REJECTS), ("SK_SWAP_CONTROL", SWAP_CONTROL_REJECTS)):
        for step, fragment in rejects:
            entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}
            try:
                render_scripts_table([entry], f"in-memory {op_name} rejection")
            except SystemExit as exc:
                if fragment not in str(exc):
                    raise SystemExit(f"{op_name} {step}: message {exc} lacks {fragment!r}")
                continue
            raise SystemExit(f"{op_name} {step} was accepted; it must be rejected")
    for step in ({"op": "SK_TAKE_CONTROL"}, {"op": "SK_SWAP_CONTROL", "mine": "SELF"}):
        permanent = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT", "steps": [step]}
        try:
            render_scripts_table([permanent], "in-memory control permanent rejection")
        except SystemExit as exc:
            if "not allowed in a PERMANENT entry" not in str(exc):
                raise SystemExit(f"{step['op']} in PERMANENT: message {exc} lacks the PERMANENT fragment")
        else:
            raise SystemExit(f"{step['op']} in a PERMANENT entry was accepted; it must be rejected")
    take = render_scripts_table([TAKE_CONTROL_SAMPLE], "in-memory take control default")
    if TAKE_CONTROL_SAMPLE_ROW not in take:
        raise SystemExit("SK_TAKE_CONTROL with no keys must render the OPP / count 1 / PERMANENT row")
    all_end = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
               "steps": [{"op": "SK_TAKE_CONTROL", "count": "ALL", "until": "END_OF_TURN"}]}
    if "{ EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, 0, EFFECT_COUNT_ALL, EFFECT_TAKE_END_OF_TURN, 0 }" \
            not in render_scripts_table([all_end], "in-memory take control ALL end of turn"):
        raise SystemExit("SK_TAKE_CONTROL ALL until END_OF_TURN must render EFFECT_COUNT_ALL and EFFECT_TAKE_END_OF_TURN")
    picked = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [{"op": "SK_TAKE_CONTROL", "pick": True}]}
    if "{ EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, EFFECT_STEP_PICK, 1, EFFECT_TAKE_PERMANENT, 0 }" \
            not in render_scripts_table([picked], "in-memory take control pick"):
        raise SystemExit("SK_TAKE_CONTROL pick must set EFFECT_STEP_PICK in a1")
    swap = render_scripts_table([SWAP_CONTROL_SAMPLE], "in-memory swap control sample")
    if SWAP_CONTROL_SAMPLE_ROW not in swap:
        raise SystemExit("SK_SWAP_CONTROL mine SELF with pick must render EFFECT_STEP_PICK and EFFECT_SWAP_SELF")
    print(f"control rejections ok ({len(TAKE_CONTROL_REJECTS) + len(SWAP_CONTROL_REJECTS)} cases)")


# SK_ADD_COUNTER / SK_REMOVE_COUNTER rejection cases: (step, fragment of the SystemExit message).
COUNTER_REJECTS = [
    ({"op": "SK_ADD_COUNTER", "count": "ALL"}, "count ALL is not valid for this op"),
    ({"op": "SK_REMOVE_COUNTER", "count": "ALL"}, "count ALL is not valid for this op"),
    ({"op": "SK_ADD_COUNTER", "count": 0}, "count must be an integer in 1..254"),
    ({"op": "SK_REMOVE_COUNTER", "count": 0}, "count must be an integer in 1..254"),
    ({"op": "SK_ADD_COUNTER"}, "missing keys ['count']"),
    ({"op": "SK_REMOVE_COUNTER", "stages": 1}, "missing keys ['count']"),
    ({"op": "SK_ADD_COUNTER", "count": 1, "max": 128}, "max must be an integer in 0..127"),
    ({"op": "SK_ADD_COUNTER", "count": 1, "max": -1}, "max must be an integer in 0..127"),
    ({"op": "SK_ADD_COUNTER", "count": 1, "stages": 128}, "stages must be an integer in 0..127"),
    ({"op": "SK_REMOVE_COUNTER", "count": 1, "stages": -1}, "stages must be an integer in 0..127"),
    ({"op": "SK_ADD_COUNTER", "count": 1, "who": "SELF"}, "unknown keys ['who']"),
    ({"op": "SK_REMOVE_COUNTER", "count": 1, "max": 1}, "unknown keys ['max']"),
    ({"op": "SK_REMOVE_COUNTER", "count": 1, "filter": {"card_kind": "MONSTER"}},
     "unknown keys ['filter']"),
    ({"op": "SK_ADD_COUNTER", "count": 1, "pick": True}, "pick is not used by this op"),
]


def check_counter_rejections() -> None:
    """Every rejected SK_ADD_COUNTER / SK_REMOVE_COUNTER shape must raise; the sample above renders."""
    for step, fragment in COUNTER_REJECTS:
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}
        try:
            render_scripts_table([entry], "in-memory counter rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"counter op {step}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"counter op {step} was accepted; it must be rejected")
    print(f"counter rejections ok ({len(COUNTER_REJECTS)} cases)")


# SK_STAGE include_face_down rejection cases: (step, fragment of the SystemExit message).
INCLUDE_FACE_DOWN_REJECTS = [
    ({"op": "SK_STAGE", "mode": "SELF_PERM", "amount": 1, "include_face_down": True},
     "include_face_down is only for mode PERM, TEMP or TURN"),
    ({"op": "SK_STAGE", "who": "BOTH", "mode": "PERM", "count": 1, "amount": 1, "pick": True,
      "include_face_down": True}, "include_face_down cannot be used with pick"),
    ({"op": "SK_STAGE", "who": "BOTH", "mode": "PERM", "count": 1, "amount": 1,
      "include_face_down": "yes"}, "include_face_down must be true or false"),
    ({"op": "SK_DRAW", "who": "SELF", "count": 1, "include_face_down": True},
     "unknown keys ['include_face_down']"),
]


# Cost ops (SK_DISCARD pick, SK_CHANGE_LP HALF, SK_TRIBUTE, SK_SEND_SELF_TO_GY) and SK_REQUIRE: rejected shapes.
_SPELL_ACTIVATE = {"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE"}
COST_REJECTS = [
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True}]},
     "pick with who OPP needs picker SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "picker": "OPP", "pick": True}]},
     "picker is only for who OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1, "picker": "OPP"}]},
     "picker needs pick true"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": "BOTH"}]},
     "picker must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": True}]},
     "picker must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 2, "pick": True, "picker": "SELF"}]},
     "pick needs count 1"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "picker": "SELF"}]},
     "picker needs pick true"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True}]},
     "pick with who OPP needs picker SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "count": 1, "pick": True, "picker": "SELF"}]},
     "picker is only for who OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "count": 1, "pick": True}]},
     "pick needs who OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True, "picker": "OPP",
                                    "filter": {"card_kind": "MONSTER"}}]},
     "pick takes no filter"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_SEARCH", "count": 1, "picker": "OPP"}]},
     "unknown keys ['picker']"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 2, "pick": True}]},
     "pick needs count 1"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": "ALL"}]},
     "count ALL is not valid for this op"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": "yes"}]},
     "pick must be true or false"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": "HALF"}]},
     "amount HALF needs who SELF"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_CHANGE_LP", "amount": "HALF"}]},
     "missing keys ['who']"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": "ALL"}]},
     "amount must be an integer"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "amount": "HALF"}]},
     "unknown keys ['amount']"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "who": "SELF"}]}, "unknown keys ['who']"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "count": 0}]}, "count must be an integer in 1..5, got 0"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "count": 6}]}, "count must be an integer in 1..5, got 6"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "count": "2"}]}, "count must be an integer in 1..5, got '2'"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "count": True}]}, "count must be an integer in 1..5, got True"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "count": 1.0}]}, "count must be an integer in 1..5, got 1.0"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "pick": 1}]}, "pick must be true or false"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_TRIBUTE", "filter": {"card_kind": "NOPE"}}]},
     "card_kind"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_SEND_SELF_TO_GY", "pick": True}]},
     "pick is not used by this op"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_SEND_SELF_TO_GY", "count": 1}]}, "unknown keys ['count']"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}]},
     "SK_REQUIRE is a gate; it needs trigger ACTIVATE, IGNITION"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}]},
     "SK_REQUIRE is a gate; it needs trigger ACTIVATE, IGNITION"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE"}]}, "needs at least one condition key"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "SELF", "lp_min": 1000}]},
     "who is not used without one of"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "hand_min": 1}]}, "missing keys ['who']"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH", "hand_min": 1}]},
     "who must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "SELF", "card_on_field": "NOT_A_CARD"}]},
     "card_on_field 'NOT_A_CARD' is not a card id"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "lp_min": 40000}]},
     "lp_min must be an integer in 0..32767"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "hand_max": 256, "who": "OPP"}]},
     "hand_max must be an integer in 0..255"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "lp_min": 1000, "foo": 1}]}, "unknown keys ['foo']"),
    # PG9 "cost": true (a Spell's activation LP cost) shapes.
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 500, "cost": True}]},
     "an SK_CHANGE_LP cost needs who SELF and a negative amount or HALF"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500, "cost": True}]},
     "an SK_CHANGE_LP cost needs who SELF and a negative amount or HALF"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "lp_min": 500, "cost": True}]},
     "must be followed by an SK_CHANGE_LP cost step"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "opp_hand_min": 1, "cost": True},
                                   {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500, "cost": True}]},
     "cost marks the lp_min condition, so it needs lp_min"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "cost": True}]},
     "cost is only for SK_CHANGE_LP and SK_REQUIRE"),
    ({"cardId": "DRAINING_SHIELD", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500, "cost": True}]},
     "only a Spell Card's ACTIVATE entry can mark an LP cost"),
]


# SK_CHANGE_POSITION, SK_TOKEN and "exact": rejected shapes.
_TOKEN_STEP = {"op": "SK_TOKEN", "who": "SELF", "count": 1, "token": "MOON_TOKEN", "position": "DEFENSE"}
POSITION_TOKEN_REJECTS = [
    ({"cardId": "RYU_KISHIN_CLOWN", "trigger": "ON_SUMMON",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1}]},
     "missing keys ['position']"),
    ({"cardId": "RYU_KISHIN_CLOWN", "trigger": "ON_SUMMON",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "SIDEWAYS"}]},
     "position 'SIDEWAYS' is not one of"),
    ({"cardId": "RYU_KISHIN_CLOWN", "trigger": "ON_SUMMON",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 2, "position": "TOGGLE", "pick": True}]},
     "pick needs count 1"),
    ({"cardId": "LEVEL_LIMIT_AREA_B", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": "ALL", "position": "TOGGLE"}]},
     "TOGGLE is not allowed in a PERMANENT entry"),
    ({"cardId": "RYU_KISHIN_CLOWN", "trigger": "ON_SUMMON",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "ATTACK", "zone": "MONSTERS"}]},
     "unknown keys ['zone']"),
    ({"cardId": "RYU_KISHIN_CLOWN", "trigger": "ON_SUMMON",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "ATTACK", "pick": "yes"}]},
     "pick must be true or false"),
    ({"cardId": "LEVEL_LIMIT_AREA_B", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "FACE_DOWN_DEFENSE"}]},
     "FACE_DOWN_DEFENSE is not allowed in a PERMANENT entry"),
    ({"cardId": "LEVEL_LIMIT_AREA_B", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "OPP", "count": "ALL", "position": "FACE_UP_ATTACK"}]},
     "FACE_UP_ATTACK is not allowed in a PERMANENT entry"),
    ({"cardId": "LEVEL_LIMIT_AREA_B", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "SELF", "count": 1, "position": "FACE_UP_DEFENSE"}]},
     "FACE_UP_DEFENSE is not allowed in a PERMANENT entry"),
    ({"cardId": "OJAMA_TRIO", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{**_TOKEN_STEP, "who": "BOTH"}]}, "who must be SELF or OPP"),
    ({"cardId": "OJAMA_TRIO", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{**_TOKEN_STEP, "count": 6}]}, "count must be an integer in 1..5"),
    ({"cardId": "OJAMA_TRIO", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{**_TOKEN_STEP, "count": "ALL"}]}, "count must be an integer in 1..5"),
    ({"cardId": "OJAMA_TRIO", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{**_TOKEN_STEP, "position": "TOGGLE"}]}, "position must be ATTACK or DEFENSE"),
    ({"cardId": "OJAMA_TRIO", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{**_TOKEN_STEP, "token": "NOT_A_CARD"}]}, "token 'NOT_A_CARD' is not a card id"),
    ({"cardId": "OJAMA_TRIO", "trigger": "TRAP_ON_OPP_TURN_START",
      "steps": [{**_TOKEN_STEP, "filter": {"card_kind": "MONSTER"}}]}, "unknown keys ['filter']"),
    ({"cardId": "LEVEL_LIMIT_AREA_B", "kind": "SPELL", "trigger": "PERMANENT",
      "steps": [_TOKEN_STEP]}, "SK_TOKEN is not allowed in a PERMANENT entry"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "exact": True}]},
     "unknown keys ['exact']"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": "ALL",
                                    "exact": True}]}, "exact needs a numeric count"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 1,
                                    "exact": True}]}, "exact needs who SELF"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "exact": "yes"}]},
     "exact must be true or false"),
]


# SK_CHANGE_POSITION: each position value renders as its EFFECT_POS_* name (the new values 3..5 included). The
# accepted shapes are Book of Moon, Book of Taiyou and The Executor of the Underworld - Pluto (see the manifest).
POSITION_VALUE_ROWS = [
    ({"cardId": "BOOK_OF_MOON", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "FACE_DOWN_DEFENSE", "pick": True}]},
     "EFFECT_SCRIPT_SK_CHANGE_POSITION, EFFECT_WHO_BOTH, (EFFECT_POS_FACE_DOWN_DEFENSE | EFFECT_STEP_PICK), 1, 0, "),
    ({"cardId": "BOOK_OF_TAIYOU", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "FACE_UP_ATTACK", "pick": True}]},
     "EFFECT_SCRIPT_SK_CHANGE_POSITION, EFFECT_WHO_BOTH, (EFFECT_POS_FACE_UP_ATTACK | EFFECT_STEP_PICK), 1, 0, "),
    ({"cardId": "BOOK_OF_TAIYOU", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHANGE_POSITION", "who": "OPP", "count": "ALL", "position": "FACE_UP_DEFENSE"}]},
     "EFFECT_SCRIPT_SK_CHANGE_POSITION, EFFECT_WHO_OPP, EFFECT_POS_FACE_UP_DEFENSE, EFFECT_COUNT_ALL, 0, "),
]


def check_position_values() -> None:
    """Every SK_CHANGE_POSITION position renders its EFFECT_POS_* name, and the old values keep their numbers."""
    for entry, fragment in POSITION_VALUE_ROWS:
        text = render_scripts_table([dict(entry)], "in-memory position value sample")
        if fragment not in text:
            raise SystemExit(f"position value sample lacks {fragment!r}")
    if POSITION_ENUM["ATTACK"] != "EFFECT_POS_ATTACK" or POSITION_ENUM["DEFENSE"] != "EFFECT_POS_DEFENSE" \
            or POSITION_ENUM["TOGGLE"] != "EFFECT_POS_TOGGLE":
        raise SystemExit("the old SK_CHANGE_POSITION position names moved")
    print(f"position values ok ({len(POSITION_VALUE_ROWS)} rows, {len(POSITION_ENUM)} values)")


def check_position_token_rejections() -> None:
    """Every rejected SK_CHANGE_POSITION / SK_TOKEN / exact shape must raise with its fragment."""
    for entry, fragment in POSITION_TOKEN_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory position/token rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"rejection {entry['steps']} was accepted; it must be rejected")
    print(f"position/token rejections ok ({len(POSITION_TOKEN_REJECTS)} cases)")


# SK_REQUIRE who BOTH: accepted only for card_on_field alone (the card is on either duelist's field). Each case
# is rendered alone; the rejected ones must raise with the fragment.
REQUIRE_BOTH_REJECTS = [
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH", "hand_min": 1}]},
     "who must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH", "gy_min": 1}]},
     "who must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH", "hand_max": 3}]},
     "who must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH", "card_on_field": "NEO_SPACE",
                                    "hand_min": 1}]},
     "who must be SELF or OPP"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH", "card_on_field": "NOT_A_CARD"}]},
     "card_on_field 'NOT_A_CARD' is not a card id"),
]


def check_require_both() -> None:
    """SK_REQUIRE who BOTH + card_on_field renders as EFFECT_WHO_BOTH (either duelist); the count keys refuse it."""
    text = render_scripts_table([{**_SPELL_ACTIVATE, "steps": [{"op": "SK_REQUIRE", "who": "BOTH",
                                                                "card_on_field": "NEO_SPACE"}]}],
                                "in-memory require both sample")
    if "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_BOTH, EFFECT_REQ_CARD_ON_FIELD," not in text:
        raise SystemExit("SK_REQUIRE BOTH + card_on_field did not render as EFFECT_WHO_BOTH")
    for entry, fragment in REQUIRE_BOTH_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory require both rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"require BOTH rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"require BOTH {entry['steps']} was accepted; it must be rejected")
    print(f"require BOTH ok (1 accepted shape, {len(REQUIRE_BOTH_REJECTS)} rejected)")


# PG8: the opponent-hand picks. Each accepted shape must render the picker bit it names (and no bit for picker SELF).
PICKER_SAMPLES = [
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": "SELF"}]},
     "(0 | EFFECT_STEP_PICK)"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": "OPP"}]},
     "((0 | EFFECT_STEP_PICK) | EFFECT_STEP_PICKER_OPP)"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True, "picker": "SELF"}]},
     "(EFFECT_ZONE_HAND | EFFECT_STEP_PICK)"),
    ({**_SPELL_ACTIVATE, "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True, "picker": "OPP"}]},
     "((EFFECT_ZONE_HAND | EFFECT_STEP_PICK) | EFFECT_STEP_PICKER_OPP)"),
]


def check_picker_samples() -> None:
    """The PG8 picker shapes render with their a1 bits (checked on the rendered text)."""
    for entry, fragment in PICKER_SAMPLES:
        text = render_scripts_table([dict(entry)], "in-memory picker sample")
        if fragment not in text:
            raise SystemExit(f"picker sample {entry['steps']}: rendering lacks {fragment!r}")
    print(f"picker samples ok ({len(PICKER_SAMPLES)} cases)")


def check_cost_rejections() -> None:
    """Every rejected cost / SK_REQUIRE shape must raise with its fragment; the valid shapes are in the samples."""
    for entry, fragment in COST_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory cost rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"cost rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"cost rejection {entry['steps']} was accepted; it must be rejected")
    print(f"cost rejections ok ({len(COST_REJECTS)} cases)")
    check_picker_samples()


# SK_STAGE TURN / SELF_TURN (until the End Phase) and the gated monster triggers: rejected shapes, each with a fragment
# of the SystemExit message. Rendered alone, as the other rejection lists are.
TURN_STAGE_REJECTS = [
    ({"op": "SK_STAGE", "mode": "SELF_TURN", "who": "SELF", "amount": 1},
     "who/count are not used with mode SELF_TURN"),
    ({"op": "SK_STAGE", "mode": "TURN", "amount": 1}, "mode TURN needs who and count"),
    ({"op": "SK_STAGE", "who": "SELF", "mode": "SELF_TURN", "count": 1, "amount": 1},
     "who/count are not used with mode SELF_TURN"),
    ({"op": "SK_STAGE", "mode": "SELF_TURN", "amount": 1, "pick": True},
     "pick is not allowed for mode SELF_TURN"),
    ({"op": "SK_STAGE", "mode": "SELF_TURN", "amount": 1, "include_face_down": True},
     "include_face_down is only for mode PERM, TEMP or TURN"),
    ({"op": "SK_STAGE", "mode": "TURN", "who": "SELF", "count": 1, "amount": 0},
     "amount must be non-zero"),
]
TURN_TARGET_REJECTS = [
    ({"cardId": "MIRROR_FORCE", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "SELF_TURN", "amount": 1}]},
     "with target ATTACKER mode must be PERM, TEMP or TURN"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
      "steps": [{"op": "SK_STAGE", "target": "EVENT", "mode": "SELF_TURN", "amount": 1}]},
     "with target EVENT mode must be PERM, TEMP or TURN"),
]
# Gated monster triggers and "fires_without_target": a rejected shape renders as an error. Each entry is one card's entry.
GATED_TRIGGER_REJECTS = [
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE", "fires_without_target": True,
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "fires_without_target is only for the gated triggers"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "fires_without_target": "yes",
      "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]},
     "fires_without_target must be true or false"),
    ({"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "IGNITION", "fires_without_target": True,
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "fires_without_target is only for the gated triggers"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "PERMANENT", "fires_without_target": True,
      "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]},
     "fires_without_target is only for the gated triggers"),
]
# Gated triggers accept SK_REQUIRE (a gate), and the gated rows carry the gate condition and the flag when set.
GATED_REQUIRE_SAMPLES = [
    {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON",
     "steps": [{"op": "SK_REQUIRE", "who": "SELF", "hand_min": 1}, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]},
    {"cardId": "MAGIC_CYLINDER", "trigger": "ON_DESTROYED",
     "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}, {"op": "SK_MILL", "who": "BOTH", "count": 2}]},
    {"cardId": "POT_OF_GREED", "kind": "SPELL", "trigger": "ON_STANDBY", "fires_without_target": True,
     "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "SPELL_OR_TRAP"}}]},
]


def check_turn_stage_and_gate_rules() -> None:
    """SK_STAGE TURN / SELF_TURN: samples render and the rejected shapes raise. Gated triggers: SK_REQUIRE and
    fires_without_target render, and the flag reaches the registry row."""
    rejects = [({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}, fragment)
               for step, fragment in TURN_STAGE_REJECTS] + TURN_TARGET_REJECTS
    for entry, fragment in rejects:
        try:
            render_scripts_table([entry], "in-memory TURN rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"TURN stage {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"TURN stage {entry['steps']} was accepted; it must be rejected")
    for step in ({"op": "SK_STAGE", "mode": "TURN", "who": "SELF", "count": 1, "amount": 2,
                  "pick": True, "filter": {"card_kind": "MONSTER"}},
                 {"op": "SK_STAGE", "mode": "TURN", "who": "SELF", "count": 1, "amount": 1,
                  "include_face_down": True}):
        render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}],
                             "in-memory TURN sample")
    for entry, fragment in GATED_TRIGGER_REJECTS:
        try:
            render_scripts_table([entry], "in-memory gated rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"gated trigger {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"gated trigger {entry['cardId']} was accepted; it must be rejected")
    rows, _ = build_registry_rows({"scripts": GATED_REQUIRE_SAMPLES, "effects": []})
    for index, sample in enumerate(GATED_REQUIRE_SAMPLES):
        got = [r for r in rows if r.script_index == index]
        if not got:
            raise SystemExit(f"gated sample {sample['cardId']}: no registry row")
        if any(r.condition != TRIGGER_SPECS[sample["trigger"]].condition for r in got):
            raise SystemExit(f"gated sample {sample['cardId']}: wrong condition")
        has_flag = "EFFECT_FLAG_FIRES_WITHOUT_TARGET" in got[0].flags
        if has_flag != bool(sample.get("fires_without_target")):
            raise SystemExit(f"gated sample {sample['cardId']}: flag {has_flag} does not match its key")
    print(f"TURN stage and gate rules ok ({len(rejects)} stage rejections, "
          f"{len(GATED_TRIGGER_REJECTS)} gated rejections)")


def check_include_face_down_rejections() -> None:
    """include_face_down is valid only on SK_STAGE PERM / TEMP / TURN without pick; other shapes raise."""
    for step, fragment in INCLUDE_FACE_DOWN_REJECTS:
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}
        try:
            render_scripts_table([entry], "in-memory include_face_down rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"include_face_down {step}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"include_face_down {step} was accepted; it must be rejected")
    print(f"include_face_down rejections ok ({len(INCLUDE_FACE_DOWN_REJECTS)} cases)")


# Monster event triggers (ON_ANY_SPELL, ON_BATTLE_DESTROYS, ON_BATTLE_DAMAGE, ON_OPP_SUMMON) and the EVENT / EVENT_CONTROLLER /
# types additions: rejected shapes, with a fragment of the SystemExit message. Each entry is rendered alone.
MONSTER_EVENT_REJECTS = [
    ({"cardId": "MONSTER_REBORN", "trigger": "ON_ANY_SPELL", "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "trigger ON_ANY_SPELL is for monsters; MONSTER_REBORN is a SPELL_CARD"),
    ({"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "ON_BATTLE_DAMAGE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "trigger ON_BATTLE_DAMAGE is for monsters; SIXTH_SENSE is a TRAP_CARD"),
    ({"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_BATTLE_DESTROYS",
      "steps": [{"op": "SK_DESTROY", "target": "EVENT"}]},
     "a step with target EVENT is only valid in an ON_OPP_SUMMON or ON_ATTACK_DECLARED entry"),
    ({"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_BATTLE_DAMAGE",
      "steps": [{"op": "SK_DESTROY", "target": "EVENT"}]},
     "a step with target EVENT is only valid in an ON_OPP_SUMMON or ON_ATTACK_DECLARED entry"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
      "steps": [{"op": "SK_CHANGE_LP", "target": "EVENT", "amount": -500}]},
     "target is not used by this op"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [{"op": "SK_DESTROY", "target": "EVENT", "count": 1}]},
     "unknown keys ['count']"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [{"op": "SK_DESTROY", "target": "EVENT", "pick": True}]},
     "unknown keys ['pick']"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
      "steps": [{"op": "SK_STAGE", "target": "EVENT", "mode": "SELF_PERM", "amount": 1}]},
     "with target EVENT mode must be PERM, TEMP or TURN"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [{"op": "SK_STAGE", "target": "EVENT", "mode": "TEMP"}]},
     "missing keys ['amount']"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
      "steps": [{"op": "SK_STAGE", "target": "EVENT", "mode": "TEMP", "amount": 0}]},
     "amount must be non-zero"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [{"op": "SK_DESTROY", "target": "DEFENDER"}]},
     "is not one of ['ATTACKER', 'EVENT']"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]},
     "a step with target ATTACKER is only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
      "steps": [{"op": "SK_DRAW", "who": "EVENT_CONTROLLER", "count": 1}]},
     "who EVENT_CONTROLLER is only for SK_CHANGE_LP"),
    ({"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
      "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -500}]},
     "who EVENT_CONTROLLER is only for SK_CHANGE_LP or SK_DRAW in an ON_ANY_SPELL, TRAP_ON_ANY_SPELL, ON_ANY_EQUIP or ON_ANY_EQUIP_LEAVE entry"),
    ({"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
      "steps": [{"op": "SK_BIND", "who": "EVENT_CONTROLLER", "rules": ["CANNOT_ATTACK"]}]},
     "who 'EVENT_CONTROLLER' is not one of"),
    ({"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
                 "filter": {"types": ["FISH"], "type": "FISH"}}]},
     "type and types are exclusive"),
    ({"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
      "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS", "count": 1, "filter": {"types": []}}]},
     "types must be a non-empty list"),
    ({"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
      "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS", "count": 1, "filter": {"types": "AQUA"}}]},
     "types must be a non-empty list"),
    ({"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
      "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS", "count": 1, "filter": {"types": ["DRAGONX"]}}]},
     "unknown card type 'DRAGONX'"),
    ({"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
      "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS", "count": 1, "filter": {"types": ["FISH", "FISH"]}}]},
     "types repeats 'FISH'"),
]


def check_monster_event_rejections() -> None:
    """Every rejected monster-event / EVENT / types shape must raise with its fragment."""
    for entry, fragment in MONSTER_EVENT_REJECTS:
        try:
            render_scripts_table([entry], "in-memory monster event rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"monster event {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"monster event {entry} was accepted; it must be rejected")
    print(f"monster event rejections ok ({len(MONSTER_EVENT_REJECTS)} cases)")


# The new triggers' registry rows: the event code, and PER_COPY where the design says so (ON_ANY_SPELL, ON_OPP_SUMMON and
# the trap copy on any Spell fire for every face-up or Set copy; the battle triggers name one zone).
MONSTER_EVENT_ROW_WANT = {
    "ON_ANY_SPELL": ("EFFECT_EVENT_ON_CARD_ACTIVATE", True),
    "ON_BATTLE_DESTROYS": ("EFFECT_EVENT_ON_BATTLE_DESTROYS", False),
    "ON_BATTLE_DAMAGE": ("EFFECT_EVENT_ON_BATTLE_DAMAGE", False),
    "ON_OPP_SUMMON": ("EFFECT_EVENT_ON_SUMMON", True),
    "TRAP_ON_ANY_SPELL": ("EFFECT_EVENT_ON_CARD_ACTIVATE", True),
    "TRAP_ON_CARD_SENT_TO_GY": ("EFFECT_EVENT_ON_SENT_TO_GY", True),
    "TRAP_ON_OPP_DRAW": ("EFFECT_EVENT_ON_DRAW", True),
    "TRAP_ON_MY_DRAW": ("EFFECT_EVENT_ON_DRAW", True),
    "TRAP_ON_MY_DISCARD": ("EFFECT_EVENT_ON_DISCARD", True),
    "ON_FLIP": ("EFFECT_EVENT_ON_FLIP", False),
    "ON_SENT_TO_GY": ("EFFECT_EVENT_ON_SENT_TO_GY", False),
    "ON_MY_SUMMON": ("EFFECT_EVENT_ON_SUMMON", True),
    "ON_ADDED_TO_HAND_FROM_DECK": ("EFFECT_EVENT_ON_ADDED_FROM_DECK", False),
    "ON_BATTLED": ("EFFECT_EVENT_ON_BATTLED", False),
    "ON_END_OF_BATTLE_PHASE": ("EFFECT_EVENT_ON_END_OF_BATTLE_PHASE", False),
}


# SK_ATK_SCALE, EVENT_OWNER and event_filter rejection cases: (entry, fragment of the SystemExit message).
ATK_SCALE_REJECTS = [
    ({"cardId": "LIMITER_REMOVAL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ATK_SCALE", "who": "SELF", "count": 1}]}, "missing keys ['factor']"),
    ({"cardId": "LIMITER_REMOVAL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ATK_SCALE", "who": "SELF", "count": 1, "factor": "TRIPLE"}]}, "factor 'TRIPLE' is not one of"),
    ({"cardId": "LIMITER_REMOVAL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ATK_SCALE", "who": "SELF", "count": 2, "factor": "HALF", "pick": True}]},
     "pick needs count 1"),
    ({"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
      "steps": [{"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "HALF", "who": "OPP"}]},
     "unknown keys ['who']"),
    ({"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "HALF"}]}, "needs stays_on_field true"),
    ({"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN", "stays_on_field": True,
      "steps": [{"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "HALF"}]}, "is only valid in a TRAP_ON_ATTACK"),
    ({"cardId": "FATAL_ABACUS", "kind": "TRAP", "trigger": "TRAP_ON_ANY_SPELL", "stays_on_field": True,
      "event_filter": {"card_kind": "MONSTER"},
      "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500}]}, "event_filter is only for"),
    ({"cardId": "FATAL_ABACUS", "kind": "TRAP", "trigger": "TRAP_ON_CARD_SENT_TO_GY", "stays_on_field": True,
      "event_filter": {"level_min": 1},
      "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_OWNER", "amount": -500}]}, "event_filter must be a filter object"),
    ({"cardId": "FATAL_ABACUS", "kind": "TRAP", "trigger": "TRAP_ON_CARD_SENT_TO_GY", "stays_on_field": True,
      "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}, {"op": "SK_DRAW", "who": "EVENT_OWNER", "count": 1}]},
     "who EVENT_OWNER is only for SK_CHANGE_LP"),
    ({"cardId": "CURSE_OF_DARKNESS", "kind": "TRAP", "trigger": "TRAP_ON_ANY_SPELL", "stays_on_field": True,
      "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_OWNER", "amount": -500}]}, "who EVENT_OWNER is only for SK_CHANGE_LP"),
]


def check_sent_to_gy_and_atk_scale() -> None:
    """Every rejected SK_ATK_SCALE / event_filter / EVENT_OWNER shape raises with its fragment; the sample rows carry the
    event code, the per-copy flag, the filter index and the owner's duelist."""
    for entry, fragment in ATK_SCALE_REJECTS:
        try:
            render_scripts_table([entry], "in-memory ATK scale rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"ATK scale {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"ATK scale {entry} was accepted; it must be rejected")
    sample = next(s for s in SKELETON_TRIGGER_SAMPLES if s["trigger"] == "TRAP_ON_CARD_SENT_TO_GY")
    text = render_scripts_table([sample], "in-memory sent-to-GY sample")
    if "EFFECT_WHO_EVENT_OWNER" not in text:
        raise SystemExit("who EVENT_OWNER did not render")
    rows, _ = build_registry_rows({"scripts": [sample], "effects": []})
    if len(rows) != 1 or rows[0].code != "EFFECT_EVENT_ON_SENT_TO_GY" or "EFFECT_FLAG_PER_COPY" not in rows[0].flags \
            or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags:
        raise SystemExit(f"sent-to-GY sample registry row is wrong: {[(r.code, r.flags) for r in rows]}")
    atk = render_scripts_table([{"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                                 "stays_on_field": True,
                                 "steps": [{"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "HALF"}]}],
                                "in-memory ATK scale attacker sample")
    if "EFFECT_ATK_HALF" not in atk or "EFFECT_STEP_ATTACKER" not in atk:
        raise SystemExit("SK_ATK_SCALE ATTACKER step did not render its factor")
    negate_rows, _ = build_registry_rows({"scripts": [TRAP_WINDOW_SAMPLE], "effects": []})
    plain_rows, _ = build_registry_rows({"scripts": [{"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                                                      "stays_on_field": True, "steps": []}], "effects": []})
    if "EFFECT_FLAG_NEGATES_ATTACK" not in negate_rows[0].flags or "EFFECT_FLAG_NEGATES_ATTACK" in plain_rows[0].flags:
        raise SystemExit("EFFECT_FLAG_NEGATES_ATTACK must follow SK_NEGATE_ATTACK")
    print(f"ATK scale and sent-to-GY ok ({len(ATK_SCALE_REJECTS)} rejections)")


# GY_STANDBY / GY_END_PHASE: a step that takes a card out of a Graveyard is refused (the copies' positions would shift).
# (entry, fragment of the SystemExit message).
GY_TRIGGER_REJECTS = [
    ({"cardId": "DARKLORD_MARIE", "trigger": "GY_STANDBY",
      "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 1}]},
     "takes cards out of a Graveyard"),
    ({"cardId": "DARKLORD_MARIE", "trigger": "GY_END_PHASE",
      "steps": [{"op": "SK_ADD_FROM_GY", "count": 1, "filter": {"card_kind": "MONSTER"}}]},
     "takes cards out of a Graveyard"),
    ({"cardId": "DARKLORD_MARIE", "trigger": "GY_STANDBY",
      "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1, "filter": {"card_kind": "MONSTER"}}]},
     "GRAVEYARD zone or from"),
    ({"cardId": "DARKLORD_MARIE", "trigger": "GY_END_PHASE",
      "steps": [{"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "GRAVEYARD"], "count": 1,
                 "filter": {"card_kind": "MONSTER"}}]},
     "GRAVEYARD zone or from"),
]


def check_graveyard_triggers() -> None:
    """GY_STANDBY / GY_END_PHASE: the rejected shapes raise with their fragment; the samples register one per-copy row on
    the ON_TURN_STANDBY event with the side's guard and no OPT flag; SK_MILL and SK_CHANGE_LP are accepted."""
    for entry, fragment in GY_TRIGGER_REJECTS:
        try:
            render_scripts_table([entry], "in-memory GY trigger rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"GY trigger {entry['trigger']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"GY trigger {entry['trigger']} was accepted; it must be rejected")
    accepted = render_scripts_table([
        {"cardId": "DARKLORD_MARIE", "trigger": "GY_END_PHASE",
         "steps": [{"op": "SK_MILL", "who": "BOTH", "count": 1}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 100}]},
    ], "in-memory GY trigger sample")
    if "EFFECT_SCRIPT_SK_MILL" not in accepted:
        raise SystemExit("GY trigger sample with SK_MILL did not render")
    rows, _ = build_registry_rows({"scripts": [s for s in SKELETON_TRIGGER_SAMPLES if s["trigger"] in GY_TRIGGERS],
                                   "effects": []})
    want = {"GY_STANDBY": "EffectCond_SkelGyStandby", "GY_END_PHASE": "EffectCond_SkelGyEndPhase"}
    seen = set()
    for row in rows:
        sample = [s for s in SKELETON_TRIGGER_SAMPLES if s["trigger"] in GY_TRIGGERS][row.script_index]
        trigger = sample["trigger"]
        seen.add(trigger)
        if row.condition != want[trigger]:
            raise SystemExit(f"{trigger} row condition {row.condition}, want {want[trigger]}")
        if row.code != "EFFECT_EVENT_ON_TURN_STANDBY" or "EFFECT_FLAG_PER_COPY" not in row.flags:
            raise SystemExit(f"{trigger} row must be ON_TURN_STANDBY and per copy: {row.code} {row.flags}")
        if "EFFECT_FLAG_OPT" in row.flags:
            raise SystemExit(f"{trigger} row must not carry EFFECT_FLAG_OPT (it is per copy, once a turn)")
    if seen != GY_TRIGGERS:
        raise SystemExit(f"GY trigger samples registered {sorted(seen)}, want {sorted(GY_TRIGGERS)}")
    print(f"graveyard trigger rules ok ({len(GY_TRIGGER_REJECTS)} rejections, {len(seen)} triggers)")


def check_monster_event_rows() -> None:
    """Each new trigger's sample renders one row with its event code and per-copy flag; EVENT, EVENT_CONTROLLER and the
    types mask render."""
    rows, _ = build_registry_rows({"scripts": SKELETON_TRIGGER_SAMPLES, "effects": []})
    for index, sample in enumerate(SKELETON_TRIGGER_SAMPLES):
        trig = sample["trigger"]
        if trig not in MONSTER_EVENT_ROW_WANT:
            continue
        code, per_copy = MONSTER_EVENT_ROW_WANT[trig]
        got = [r for r in rows if r.script_index == index]
        if len(got) != 1 or got[0].code != code:
            raise SystemExit(f"{trig}: want one row with {code}, got {[r.code for r in got]}")
        if ("EFFECT_FLAG_PER_COPY" in got[0].flags) != per_copy:
            raise SystemExit(f"{trig}: PER_COPY flag should be {per_copy}; flags are {got[0].flags}")
    by_card = {s["cardId"]: s for s in SKELETON_TRIGGER_SAMPLES}
    event_text = render_scripts_table([by_card["KING_TIGER_WANGHU"]], "in-memory EVENT sample")
    if "EFFECT_STEP_EVENT" not in event_text:
        raise SystemExit("target EVENT did not render")
    who_text = render_scripts_table([by_card["CURSE_OF_DARKNESS"]], "in-memory EVENT_CONTROLLER sample")
    if "EFFECT_WHO_EVENT_CONTROLLER" not in who_text:
        raise SystemExit("who EVENT_CONTROLLER did not render")
    types_text = render_scripts_table([{"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL", "steps": [
        {"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS", "count": 1,
         "filter": {"card_kind": "MONSTER", "level_max": 4, "types": ["FISH", "SEA_SERPENT", "AQUA"]}}]}],
        "in-memory types sample")
    if "(1u << TYPE_FISH) | (1u << TYPE_SEA_SERPENT) | (1u << TYPE_AQUA)" not in types_text \
            or "EFFECT_FILTER_HAS_TYPES" not in types_text:
        raise SystemExit("types filter did not render its mask")
    print(f"monster event rows ok ({len(MONSTER_EVENT_ROW_WANT)} triggers)")


# SK_FUSION_SUMMON: a one-shot Spell (ACTIVATE, kind SPELL) Fusion Summons from the materials' zones. Rendered by
# check_skeleton_sample (check_fusion_summon). The sample shows the zone order, BANISH with HAND and a filter.
FUSION_SUMMON_SAMPLE = {
    "cardId": "DRAGONS_MIRROR", "kind": "SPELL", "trigger": "ACTIVATE",
    "steps": [{"op": "SK_FUSION_SUMMON", "from": ["GRAVEYARD", "HAND", "FIELD"], "materials": "BANISH",
               "filter": {"card_kind": "MONSTER", "type": "DRAGON"}}],
}
_FUSION_STEP = {"op": "SK_FUSION_SUMMON", "from": ["FIELD", "GRAVEYARD"], "materials": "BANISH",
                "filter": {"card_kind": "MONSTER", "type": "DRAGON"}}


def _fusion_entry(step: dict, **over) -> dict:
    entry = {"cardId": "DRAGONS_MIRROR", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [step]}
    entry.update(over)
    return entry


# SK_FUSION_SUMMON rejection cases: (entry, fragment of the SystemExit message).
FUSION_SUMMON_REJECTS = [
    (_fusion_entry({"op": "SK_FUSION_SUMMON"}), "missing keys ['from']"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": []}), "from must be a non-empty list"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": "FIELD"}), "from must be a non-empty list"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["DECK"]}), "from 'DECK' is not one of"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD", "FIELD"]}), "from repeats a zone"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "materials": "DESTROY"}),
     "materials 'DESTROY' is not one of"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "who": "SELF"}), "unknown keys ['who']"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "count": 1}), "unknown keys ['count']"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "pick": True}), "unknown keys ['pick']"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"card_kind": "SPELL"}}),
     "filter card_kind must be ANY or MONSTER"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"face_up_only": True}}),
     "filter flag face_up_only needs a zone"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"card_kind": "MONSTER", "bogus": 1}}),
     "unknown keys ['bogus']"),
    (_fusion_entry(dict(_FUSION_STEP), trigger="IGNITION", kind=None), "SK_FUSION_SUMMON needs trigger ACTIVATE"),
    (_fusion_entry(dict(_FUSION_STEP), kind="TRAP"), "SK_FUSION_SUMMON needs trigger ACTIVATE and kind SPELL"),
    (_fusion_entry(dict(_FUSION_STEP), stays_on_field=True), "SK_FUSION_SUMMON needs no stays_on_field"),
    ({"cardId": "DRAGONS_MIRROR", "kind": "SPELL", "steps": [dict(_FUSION_STEP)]},
     "SK_FUSION_SUMMON is only valid in an ACTIVATE SPELL entry"),
]


# SK_TRIBUTE "count" (a2): the plain form stays a2 = 1; count 2 encodes 2, with or without pick. Rendered by check_tribute_count.
_TRIBUTE_ENTRY = {"cardId": "PHOTON_GENERATOR_UNIT", "kind": "SPELL", "trigger": "ACTIVATE"}


def check_tribute_count() -> None:
    """SK_TRIBUTE count: the default and count 1 render a2 = 1 (unchanged); count 2 renders a2 = 2, also with pick; every bad
    count (0, 6, a string, a bool, a float) is refused with its fragment."""
    cases = [
        ({"op": "SK_TRIBUTE", "filter": {"card_id": "CYBER_DRAGON"}}, "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, 0, 1, 0, "),
        ({"op": "SK_TRIBUTE", "count": 1}, "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, 0, 1, 0, 0 },"),
        ({"op": "SK_TRIBUTE", "count": 2, "filter": {"card_id": "CYBER_DRAGON"}},
         "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, 0, 2, 0, "),
        ({"op": "SK_TRIBUTE", "count": 2, "pick": True}, "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 2, 0, 0 },"),
    ]
    for step, fragment in cases:
        text = render_scripts_table([{**_TRIBUTE_ENTRY, "steps": [dict(step)]}], "in-memory tribute count sample")
        if fragment not in text:
            raise SystemExit(f"SK_TRIBUTE {step}: row lacks {fragment!r}")
    rejects = [
        (0, "count must be an integer in 1..5, got 0"),
        (6, "count must be an integer in 1..5, got 6"),
        ("2", "count must be an integer in 1..5, got '2'"),
        (True, "count must be an integer in 1..5, got True"),
        (1.0, "count must be an integer in 1..5, got 1.0"),
    ]
    for value, fragment in rejects:
        try:
            render_scripts_table([{**_TRIBUTE_ENTRY, "steps": [{"op": "SK_TRIBUTE", "count": value}]}],
                                 "in-memory tribute count rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_TRIBUTE count {value!r}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_TRIBUTE count {value!r} was accepted; it must be rejected")
    print(f"SK_TRIBUTE count ok ({len(cases)} rows, {len(rejects)} rejections)")


def check_fusion_summon() -> None:
    """Every rejected SK_FUSION_SUMMON shape must raise with its fragment; the sample must render its encoded row."""
    for entry, fragment in FUSION_SUMMON_REJECTS:
        clean = {k: v for k, v in entry.items() if v is not None}
        try:
            render_scripts_table([clean], "in-memory fusion summon rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_FUSION_SUMMON {clean}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_FUSION_SUMMON {clean} was accepted; it must be rejected")
    text = render_scripts_table([FUSION_SUMMON_SAMPLE], "in-memory fusion summon sample")
    want = ("{ EFFECT_SCRIPT_SK_FUSION_SUMMON, 0, (EFFECT_FUSION_FROM_HAND | EFFECT_FUSION_FROM_FIELD | "
            "EFFECT_FUSION_FROM_GRAVEYARD), 0, EFFECT_FUSION_BANISH, 1 },")
    if want not in text:
        raise SystemExit(f"SK_FUSION_SUMMON sample row missing: {want}")
    print(f"SK_FUSION_SUMMON rejections ok ({len(FUSION_SUMMON_REJECTS)} cases)")


# SK_EQUIP: the pilot's shape (ACTIVATE, kind SPELL, stays_on_field, one step). Rendered by check_skeleton_sample.
_EQUIP_STEP = {"op": "SK_EQUIP", "who": "SELF", "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast"},
               "amount": 1}
EQUIP_TRIGGER_SAMPLE = {
    "cardId": "GLADIATOR_BEASTS_BATTLE_GLADIUS", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
    "steps": [dict(_EQUIP_STEP)],
}


def _equip_entry(step: dict, **over) -> dict:
    entry = {"cardId": "GLADIATOR_BEASTS_BATTLE_GLADIUS", "kind": "SPELL", "trigger": "ACTIVATE",
             "stays_on_field": True, "steps": [step]}
    entry.update(over)
    return entry


_EQUIP_NOT_ACTIVATE = "SK_EQUIP needs trigger ACTIVATE, kind SPELL and stays_on_field true"
# SK_EQUIP rejection cases: (entry, fragment of the SystemExit message). None values are dropped before rendering.
EQUIP_REJECTS = [
    (_equip_entry({"op": "SK_EQUIP"}), "needs amount above 0 or rules"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 0}), "needs amount above 0 or rules"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 6}), "amount must be an integer 0..5"),
    (_equip_entry({"op": "SK_EQUIP", "amount": -1}), "amount must be an integer 0..5"),
    (_equip_entry({"op": "SK_EQUIP", "amount": "1"}), "amount must be an integer 0..5"),
    (_equip_entry({"op": "SK_EQUIP", "amount": True}), "amount must be an integer 0..5"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "rules": []}), "rules must be a non-empty list"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "rules": ["CANNOT_ATTACK", "CANNOT_ATTACK"]}), "rules has a repeat"),
    (_equip_entry({"op": "SK_EQUIP", "rules": ["NO_TRAPS"]}), "is not wired to equips"),
    (_equip_entry({"op": "SK_EQUIP", "stat_row": True}), "SK_EQUIP stat_row needs a PERMANENT entry"),
    (_equip_entry({"op": "SK_EQUIP", "stat_row": "yes", "amount": 1}), "stat_row must be true or false"),
    (_equip_entry({"op": "SK_EQUIP", "rules": ["NO_SPELLS"]}), "is not wired to equips"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "count": 1}), "unknown keys ['count']"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "zone": "MONSTERS"}), "unknown keys ['zone']"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "until": "END_OF_TURN"}), "unknown keys ['until']"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "who": "NOBODY"}), "who 'NOBODY' is not one of"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "who": "EVENT_CONTROLLER"}), "who 'EVENT_CONTROLLER' is not one of"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "pick": "yes"}), "pick must be true or false"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "filter": {"card_kind": "SPELL"}}),
     "filter card_kind must be MONSTER"),
    (_equip_entry({"op": "SK_EQUIP", "amount": 1, "filter": {"card_kind": "MONSTER", "bogus": 1}}), "bogus"),
    (_equip_entry(dict(_EQUIP_STEP), stays_on_field=False), _EQUIP_NOT_ACTIVATE),
    (_equip_entry(dict(_EQUIP_STEP), stays_on_field=None), _EQUIP_NOT_ACTIVATE),
    (_equip_entry(dict(_EQUIP_STEP), trigger="IGNITION", kind=None, stays_on_field=None), "SK_EQUIP needs trigger ACTIVATE"),
    (_equip_entry(dict(_EQUIP_STEP), kind="TRAP"), "SK_EQUIP needs trigger ACTIVATE, kind SPELL"),
    (_equip_entry(dict(_EQUIP_STEP), steps=[dict(_EQUIP_STEP), {"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "SK_EQUIP must be the entry's only step"),
]


def check_equip_rejections() -> None:
    """Every rejected SK_EQUIP shape must raise with its fragment; the pilot shape must register its stays flag and row."""
    for entry, fragment in EQUIP_REJECTS:
        clean = {k: v for k, v in entry.items() if v is not None}
        try:
            render_scripts_table([clean], "in-memory equip rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_EQUIP {clean}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_EQUIP {clean} was accepted; it must be rejected")
    rows, _ = build_registry_rows({"scripts": [EQUIP_TRIGGER_SAMPLE], "effects": []})
    if len(rows) != 1 or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags:
        raise SystemExit(f"SK_EQUIP sample registry row lacks EFFECT_FLAG_STAYS_ON_FIELD: {rows}")
    want = "  { GLADIATOR_BEASTS_BATTLE_GLADIUS, 1, 0 },"
    if want not in render_equip_table([EQUIP_TRIGGER_SAMPLE], load_card_ids()):
        raise SystemExit(f"SK_EQUIP sample equip row missing: {want}")
    print(f"SK_EQUIP rejections ok ({len(EQUIP_REJECTS)} cases)")


# TRAP_MANUAL_ACTIVATE (trigger ACTIVATE, kind TRAP): the pilot's shape (ICARUS_ATTACK, a Trap Card with spellEffect 2).
MANUAL_TRAP_SAMPLE = {
    "cardId": "ICARUS_ATTACK", "kind": "TRAP", "trigger": "ACTIVATE",
    "steps": [{"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER", "type": "WINGED_BEAST"}, "pick": True},
              {"op": "SK_DESTROY", "who": "BOTH", "zone": "FIELD", "count": 1, "pick": True},
              {"op": "SK_DESTROY", "who": "BOTH", "zone": "FIELD", "count": 1, "pick": True}],
}
# Rejections: (entry, fragment of the SystemExit message). A Spell card cannot be a manual Trap; a Trap with
# spellEffect 0 (JAR_OF_GREED) has no Set Spell path.
MANUAL_TRAP_REJECTS = [
    ({"cardId": "MONSTER_REBORN", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "is for Trap Cards; MONSTER_REBORN is a SPELL_CARD"),
    ({"cardId": "JAR_OF_GREED", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "needs spellEffect 2"),
    ({"cardId": "SKELETON_NOT_A_CARD", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "is not in tools/card_data_manifest.json"),
]


def check_manual_trap() -> None:
    """TRAP_MANUAL_ACTIVATE: a Trap ACTIVATE entry gets one EFFECT_KIND_TRAP row with EFFECT_FLAG_MANUAL_TRAP;
    a Spell card or a Trap without spellEffect 2 is refused."""
    for entry, fragment in MANUAL_TRAP_REJECTS:
        try:
            render_scripts_table([entry], "in-memory manual trap rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"manual trap {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"manual trap {entry['cardId']} was accepted; it must be rejected")
    rows, _ = build_registry_rows({"scripts": [MANUAL_TRAP_SAMPLE], "effects": []})
    if len(rows) != 1 or rows[0].kind != "EFFECT_KIND_TRAP" or "EFFECT_FLAG_MANUAL_TRAP" not in rows[0].flags \
            or "EFFECT_FLAG_STAYS_ON_FIELD" in rows[0].flags:
        raise SystemExit(f"manual trap sample registry row lacks its kind or flag: {rows}")
    expanded = expand_scripts([MANUAL_TRAP_SAMPLE])[0]
    if [st["op"] for st in expanded["steps"]][-2:] != ["SK_DESTROY_SELF", "END"]:
        raise SystemExit(f"manual trap (not continuous) steps: {[st['op'] for st in expanded['steps']]}")
    # The plain Spell path of the same card is not added: a Spell ACTIVATE row has no manual flag.
    spell_rows, _ = build_registry_rows({"scripts": [{"cardId": "MONSTER_REBORN", "kind": "SPELL",
                                                      "trigger": "ACTIVATE",
                                                      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
                                         "effects": []})
    if any("EFFECT_FLAG_MANUAL_TRAP" in r.flags for r in spell_rows):
        raise SystemExit("a Spell ACTIVATE row got EFFECT_FLAG_MANUAL_TRAP")
    print(f"manual trap ok ({len(MANUAL_TRAP_REJECTS)} rejections, 1 sample row)")


def _log_id_sets(title: str) -> None:
    """Print each id set the last render built (ID_SET_LOG): its key and size, and the card names of a coin_toss set."""
    print(f"{title}: {len(ID_SET_LOG)} id set(s)")
    for label, ids, names in ID_SET_LOG:
        print(f"  id set {label}: {len(ids)} cards")
        if label in ("coin_toss", "coin_tossing"):
            print("    " + ", ".join(names))


def check_id_set_keys() -> None:
    """The id-set keys and attack_only are accepted with their flags; two id-set keys, a bad any_of sub-key, an empty set,
    and attack_only with defense_only are refused."""
    for filt, flag in ID_SET_KEY_SAMPLES:
        text = render_scripts_table([_filter_entry(filt)], "in-memory id-set key sample")
        if flag not in text:
            raise SystemExit(f"filter {filt} did not set {flag}")
    for filt, fragment in ID_SET_KEY_REJECTS:
        try:
            render_scripts_table([_filter_entry(filt)], "in-memory id-set key rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"filter {filt}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"filter {filt} was accepted; it should be refused ({fragment!r})")
    print(f"id-set keys ok ({len(ID_SET_KEY_SAMPLES)} accepted, {len(ID_SET_KEY_REJECTS)} rejections)")


# DT9 (Cyber Kirin, IGNITION): SK_TRIBUTE this_card (the card is the cost), then SK_NO_EFFECT_DAMAGE_THIS_TURN who SELF.
DT9_RENDER_SAMPLES = [
    ({"cardId": "CYBER_KIRIN", "trigger": "IGNITION",
      "steps": [{"op": "SK_TRIBUTE", "this_card": True}, {"op": "SK_NO_EFFECT_DAMAGE_THIS_TURN", "who": "SELF"}]},
     "EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN, EFFECT_WHO_SELF, 0, 0, 0, 0"),
]
DT9_REJECTS = [
    ({"cardId": "CYBER_KIRIN", "trigger": "IGNITION", "steps": [{"op": "SK_NO_EFFECT_DAMAGE_THIS_TURN", "who": "OPP"}]},
     "who must be SELF"),
    ({"cardId": "CYBER_KIRIN", "trigger": "ACTIVATE", "kind": "SPELL",
      "steps": [{"op": "SK_NO_EFFECT_DAMAGE_THIS_TURN", "who": "SELF"}]},
     "only for an IGNITION entry"),
]


def check_skeleton_sample() -> int:
    """Render in-memory scripts that use every SK_ op and every trigger; write nothing."""
    ID_SET_LOG.clear()
    render_scripts_table(json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"], "manifest id sets")
    _log_id_sets("manifest id sets")
    ID_SET_LOG.clear()
    check_id_set_keys()
    _log_id_sets("self-test id sets")
    text = render_scripts_table([SKELETON_SAMPLE_SCRIPT], "in-memory skeleton sample")
    # SK_NEGATE is only legal in an ON_OPP_ACTIVATE entry, so it is rendered by the trigger samples.
    text += render_scripts_table(SKELETON_TRIGGER_SAMPLES, "in-memory trigger samples")
    # SK_BIND is only legal in a stays_on_field ACTIVATE entry, so it has its own sample.
    text += render_scripts_table([BIND_TRIGGER_SAMPLE], "in-memory bind sample")
    # SK_FUSION_SUMMON is only legal in an ACTIVATE SPELL entry, so it has its own sample (check_fusion_summon).
    text += render_scripts_table([FUSION_SUMMON_SAMPLE], "in-memory fusion summon sample")
    # PG18 (Negate Attack, Final Countdown, Salvage, Watapon, Inferno Fire Blast): the renders check_pg18_small_blocks checks.
    for pg18_entry, _ in PG18_RENDER_SAMPLES:
        text += render_scripts_table([pg18_entry], "in-memory PG18 render sample")
    # PG20 (the hand and Deck blocks): the renders check_pg20_hand_blocks checks.
    for pg20_entry, _ in PG20_RENDER_SAMPLES:
        text += render_scripts_table([pg20_entry], "in-memory PG20 render sample")
    # SK_EQUIP is only legal in a stays_on_field ACTIVATE SPELL entry with one step, so it has its own sample (check_equip_rejections).
    text += render_scripts_table([EQUIP_TRIGGER_SAMPLE], "in-memory equip sample")
    # Trap window: a continuous TRAP_ON_ATTACK trap with a target ATTACKER step (its own render).
    text += render_scripts_table([TRAP_WINDOW_SAMPLE], "in-memory trap window sample")
    # SK_TAKE_CONTROL and SK_SWAP_CONTROL: one sample each (check_control_rejections checks the rows).
    text += render_scripts_table([TAKE_CONTROL_SAMPLE], "in-memory take control sample")
    text += render_scripts_table([SWAP_CONTROL_SAMPLE], "in-memory swap control sample")
    # SK_STAT_DELTA: its accepted shapes (check_stat_delta checks the rows and the rejections).
    for stat_entry, _ in STAT_DELTA_SAMPLES:
        text += render_scripts_table([stat_entry], "in-memory stat delta sample")
    # PG13 (Reload, Double Summon, Man-Thro' Tro'): their own renders (check_pg13_small_blocks checks the rows and rejections).
    for pg13_entry, _ in PG13_RENDER_SAMPLES:
        text += render_scripts_table([pg13_entry], "in-memory PG13 render sample")
    # PG21 (dice, timed locks, the End Phase turn-player rows): the renders check_pg21_dice_locks checks.
    for pg21_entry, _ in PG21_RENDER_SAMPLES:
        text += render_scripts_table([pg21_entry], "in-memory PG21 render sample")
    for pg25_entry, _ in PG25_RENDER_SAMPLES:
        text += render_scripts_table([pg25_entry], "in-memory PG25 render sample")
    for pg26_entry, _ in PG26_RENDER_SAMPLES:
        text += render_scripts_table([pg26_entry], "in-memory PG26 render sample")
    for pg28_entry, _ in PG28_RENDER_SAMPLES:
        text += render_scripts_table([pg28_entry], "in-memory PG28 render sample")
    for pg29_entry, _ in PG29_RENDER_SAMPLES:
        text += render_scripts_table([pg29_entry], "in-memory PG29 render sample")
    for pg30_entry, _ in PG30_RENDER_SAMPLES:
        text += render_scripts_table([pg30_entry], "in-memory PG30 render sample")
    for pg31_entry, _ in PG31_RENDER_SAMPLES:
        text += render_scripts_table([pg31_entry], "in-memory PG31 render sample")
    for pg32_entry, _ in PG32_RENDER_SAMPLES:
        if pg32_entry["trigger"] != "RULE":
            text += render_scripts_table([pg32_entry], "in-memory PG32 render sample")
    for pg33_entry, _ in PG33_RENDER_SAMPLES:
        if pg33_entry["trigger"] != "RULE":
            text += render_scripts_table([pg33_entry], "in-memory PG33 render sample")
    for pg37_entry, _ in PG37_RENDER_SAMPLES:
        if pg37_entry["trigger"] != "RULE":
            text += render_scripts_table([pg37_entry], "in-memory PG37 render sample")
    for pg38_entry, _ in PG38_RENDER_SAMPLES:
        if pg38_entry["trigger"] != "RULE":
            text += render_scripts_table([pg38_entry], "in-memory PG38 render sample")
    for pg40_entry, _ in PG40_RENDER_SAMPLES:
        text += render_scripts_table([pg40_entry], "in-memory PG40 render sample")
    for pg42_entry, _ in PG42_RENDER_SAMPLES:
        text += render_scripts_table([pg42_entry], "in-memory PG42 render sample")
    for pg43_entry, _ in PG43_RENDER_SAMPLES:
        text += render_scripts_table([pg43_entry], "in-memory PG43 render sample")
    for pg44_entry, _ in PG44_RENDER_SAMPLES:
        text += render_scripts_table([pg44_entry], "in-memory PG44 render sample")
    for gb1_entry, _ in GB1_RENDER_SAMPLES:
        text += render_scripts_table([gb1_entry], "in-memory GB1 render sample")
    for b3_entry, _ in B3_RENDER_SAMPLES:
        text += render_scripts_table([b3_entry], "in-memory B3 render sample")
    for inf5_entry, _ in INF5_RENDER_SAMPLES:
        text += render_scripts_table([inf5_entry], "in-memory INF5 render sample")
    for choice_entry, _ in CHOICE_SAMPLES:
        text += render_scripts_table([choice_entry], "in-memory SK_CHOICE render sample")
    for select_entry, _ in SELECT_SAMPLES:
        text += render_scripts_table([select_entry], "in-memory SK_SELECT render sample")
    for dt9_entry, row in DT9_RENDER_SAMPLES:
        dt9_text = render_scripts_table([dt9_entry], "in-memory DT9 render sample")
        if row not in dt9_text:
            raise SystemExit(f"DT9 sample did not render {row!r}")
        text += dt9_text
    for dt9_entry, fragment in DT9_REJECTS:
        try:
            render_scripts_table([dt9_entry], "in-memory DT9 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"DT9 {dt9_entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"DT9 {dt9_entry['steps']} was accepted; it must be rejected")
    missing = [c for c in OP_ENUM.values() if c.startswith("EFFECT_SCRIPT_SK_")
               and c not in text]
    if missing:
        raise SystemExit(f"skeleton sample did not render: {missing}")
    for name in SKELETON_SPECS:
        if OP_ENUM[name] not in text:
            raise SystemExit(f"skeleton sample missing op {name}")
    if "sEffectFilters[" not in text or "sEffectFilterName" not in text:
        raise SystemExit("skeleton sample did not emit the filter table")
    print(f"skeleton sample ok ({len(SKELETON_SAMPLE_SCRIPT['steps'])} steps)")

    triggers = [s["trigger"] for s in SKELETON_TRIGGER_SAMPLES]
    if set(triggers) != set(TRIGGER_SPECS):
        raise SystemExit(f"trigger samples cover {sorted(set(triggers))}, not every trigger")
    rows, _ = build_registry_rows({"scripts": SKELETON_TRIGGER_SAMPLES, "effects": []})
    for index, sample in enumerate(SKELETON_TRIGGER_SAMPLES):
        spec = TRIGGER_SPECS[sample["trigger"]]
        got = [r for r in rows if r.script_index == index]
        if len(got) != len(spec.rows):
            raise SystemExit(f"{sample['trigger']}: {len(got)} registry rows, want {len(spec.rows)}")
        if any(r.condition != _trigger_condition(sample["trigger"], sample.get("who")) for r in got):
            raise SystemExit(f"{sample['trigger']}: wrong condition on registry row")
    print(f"trigger samples ok ({len(SKELETON_TRIGGER_SAMPLES)} triggers, "
          f"{sum(len(TRIGGER_SPECS[t].rows) for t in triggers)} registry rows)")

    check_delayed_destroy_rejections()
    check_graveyard_triggers()
    check_include_face_down_rejections()
    check_turn_stage_and_gate_rules()
    check_cost_rejections()
    check_require_both()
    check_position_token_rejections()
    check_position_values()
    check_counter_rejections()
    check_bind_rejections()
    check_lp_trigger_rejections()
    check_coin_branches()
    check_trap_window_rejections()
    check_manual_trap()
    check_sent_to_gy_and_atk_scale()
    check_trap_event_rejections()
    check_monster_event_rejections()
    check_monster_event_rows()
    check_two_effect_card()
    check_rule_entries()
    check_wide_rule_flag()
    check_while_conditions()
    check_grant_entries()
    check_last_card_and_summon_who()
    check_summon_position()
    check_lp_formula()
    check_prior_count_and_filters()
    check_deck_draw_flip()
    check_fusion_summon()
    check_equip_rejections()
    check_summon_list_and_except_self()
    check_event_card_summon()
    check_battled_rows()
    check_tribute_count()
    check_summon_mode()
    check_sent_to_gy_self()
    check_skip_draw_rejections()
    check_control_rejections()
    check_gy_ignition()
    check_hand_ignition()
    check_player_activated_pair()
    check_search_lock_name()
    check_stat_delta()
    check_b1_blocks()
    check_tributed_info()
    check_pg13_small_blocks()
    check_pg18_small_blocks()
    check_pg20_hand_blocks()
    check_pg21_dice_locks()
    check_pg25_excavate_control()
    check_pg26_five_cards()
    check_pg28_drop_off_reasoning()
    check_pg29_five_cards()
    check_pg30_four_cards()
    check_pg31_four_cards()
    check_pg32_four_cards()
    check_pg33_two_cards()
    check_pg37_four_cards()
    check_pg38_four_cards()
    check_pg39_four_cards()
    check_pg40_defusion_magsci()
    check_dt8b_desynchro()
    check_pg42_four_cards()
    check_pg43_shapes()
    check_pg44_shapes()
    check_gb1_shapes()
    check_b3_shapes()
    check_inf5_shapes()
    check_gb2_shapes()
    check_pg35_call_of_the_mummy()
    check_pg36_attack_window()
    return 0


# Filter keys of the id-set and attack_only kind, each in an IGNITION SK_DESTROY (MONSTERS, a zone the filter can match).
def _filter_entry(filt: dict) -> dict:
    return {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "IGNITION",
            "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "filter": dict(filt)}]}


ID_SET_KEY_SAMPLES = [
    ({"card_kind": "MONSTER", "attack_only": True}, "EFFECT_FILTER_ATTACK_ONLY"),
    ({"mentions": "Dark Magician"}, "EFFECT_FILTER_HAS_ID_SET"),
    ({"mentions_or_named": "Dark Magician", "card_kind": "SPELL_OR_TRAP"}, "EFFECT_FILTER_HAS_ID_SET"),
    ({"coin_toss": True}, "EFFECT_FILTER_HAS_ID_SET"),
    ({"any_of": [{"card_kind": "SPELL"}, {"card_kind": "TRAP", "name_contains": "Trap"}]}, "EFFECT_FILTER_HAS_ID_SET"),
]
ID_SET_KEY_REJECTS = [
    ({"mentions": "Dark Magician", "coin_toss": True}, "one id-set key per filter"),
    ({"any_of": [{"card_kind": "SPELL", "mentions": "Dark Magician"}, {"card_kind": "TRAP"}]},
     "any_of sub-filter has keys"),
    ({"any_of": [{"card_kind": "SPELL", "type": "WARRIOR"}, {"card_kind": "TRAP", "type": "WARRIOR"}]},
     "matches no card"),
    ({"any_of": [{"card_kind": "SPELL"}]}, "needs 2-4 sub-filters"),
    ({"mentions": "No Such Card Name"}, "is not the name of a card"),
    ({"card_kind": "MONSTER", "attack_only": True, "defense_only": True}, "attack_only and defense_only are exclusive"),
]


# SK_BIND: a continuous spell (ACTIVATE, stays_on_field) binds one monster. Rendered by check_skeleton_sample.
BIND_TRIGGER_SAMPLE = {
    "cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
    "steps": [{"op": "SK_BIND", "who": "OPP", "pick": True,
               "rules": ["CANNOT_ATTACK", "CANNOT_CHANGE_POSITION"],
               "destroy_self_when_target_leaves": True}],
}

# SK_BIND rejection cases: (entry, fragment of the SystemExit message).
_BIND_STEP = {"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"]}


def _bind_entry(step: dict, **over) -> dict:
    entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE",
             "stays_on_field": True, "steps": [step]}
    entry.update(over)
    return entry


BIND_REJECTS = [
    (_bind_entry({"op": "SK_BIND", "who": "OPP"}), "missing keys ['rules']"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": []}), "rules must be a non-empty list"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK", "CANNOT_ATTACK"]}),
     "rules has a repeat"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["NO_TRAPS"]}),
     "bind rule 'NO_TRAPS' is not wired to bindings"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["NO_SPELLS"]}),
     "bind rule 'NO_SPELLS' is not wired to bindings"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"], "count": 1}),
     "unknown keys ['count']"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"], "zone": "MONSTERS"}),
     "unknown keys ['zone']"),
    (_bind_entry({"op": "SK_BIND", "rules": ["CANNOT_ATTACK"]}), "missing keys ['who']"),
    (_bind_entry({"op": "SK_BIND", "who": "NOBODY", "rules": ["CANNOT_ATTACK"]}),
     "who 'NOBODY' is not one of"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"], "pick": "yes"}),
     "pick must be true or false"),
    (_bind_entry({"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"],
                  "destroy_self_when_target_leaves": 1}),
     "destroy_self_when_target_leaves must be true or false"),
    (_bind_entry(dict(_BIND_STEP), stays_on_field=False),
     "SK_BIND needs trigger ACTIVATE with stays_on_field true"),
    (_bind_entry(dict(_BIND_STEP), trigger="ON_STANDBY", kind="SPELL", stays_on_field=None),
     "SK_BIND needs trigger ACTIVATE"),
    (_bind_entry(dict(_BIND_STEP), kind="TRAP"), "SK_BIND needs kind SPELL"),
]


def check_bind_rejections() -> None:
    """Every rejected SK_BIND shape must raise with its fragment; the valid sample must register its stays flag."""
    for entry, fragment in BIND_REJECTS:
        clean = {k: v for k, v in entry.items() if v is not None}
        try:
            render_scripts_table([clean], "in-memory bind rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_BIND {clean}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_BIND {clean} was accepted; it must be rejected")
    rows, _ = build_registry_rows({"scripts": [BIND_TRIGGER_SAMPLE], "effects": []})
    if len(rows) != 1 or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags:
        raise SystemExit(f"SK_BIND sample registry row lacks EFFECT_FLAG_STAYS_ON_FIELD: {rows}")
    print(f"SK_BIND rejections ok ({len(BIND_REJECTS)} cases)")


def _trigger_condition(trigger: str, who) -> str:
    """The registry condition of a trigger row: the spec's guard, with Self / Opp for an LP trigger's who."""
    condition = TRIGGER_SPECS[trigger].condition
    if trigger in LP_WHO_TRIGGERS:
        condition += "Self" if who == "SELF" else "Opp"
    return condition


# LP triggers: "who" is required and only for ON_LP_GAIN / ON_EFFECT_DAMAGE; the EVENT amount is only in those two.
LP_SAMPLE_STEP = {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}
LP_EVENT_AMOUNT = {"from": "EVENT", "sign": -1, "mul": 1}
LP_REJECTS = [
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_LP_GAIN", "steps": [LP_SAMPLE_STEP]}, "needs who SELF or OPP"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_EFFECT_DAMAGE", "who": "BOTH", "steps": [LP_SAMPLE_STEP]},
     "needs who SELF or OPP"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_SUMMON", "who": "SELF", "steps": [LP_SAMPLE_STEP]},
     "who (a trigger key) is only for"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_SUMMON", "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
      "amount": LP_EVENT_AMOUNT}]}, "an EVENT amount is only valid in an ON_LP_GAIN or ON_EFFECT_DAMAGE entry"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_LP_GAIN", "who": "SELF", "steps": [{"op": "SK_CHANGE_LP",
      "who": "OPP", "amount": {"from": "EVENT", "sign": 2, "mul": 1}}]}, "amount sign must be -1 or 1"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_EFFECT_DAMAGE", "who": "OPP", "steps": [{"op": "SK_CHANGE_LP",
      "who": "OPP", "amount": {"from": "EVENT", "sign": 1, "mul": 0}}]}, "amount mul must be an integer"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_EFFECT_DAMAGE", "who": "OPP", "steps": [{"op": "SK_CHANGE_LP",
      "who": "OPP", "amount": {"from": "EVENT", "sign": 1}}]}, "amount missing keys"),
    ({"cardId": "SKELETON_SAMPLE", "trigger": "ON_EFFECT_DAMAGE", "who": "OPP", "steps": [{"op": "SK_CHANGE_LP",
      "who": "OPP", "amount": {"from": "EVENT", "sign": 1, "mul": 1, "div": 2}}]}, "amount keys"),
]


def check_lp_trigger_rejections() -> None:
    """LP trigger "who" and the EVENT amount: every rejected shape raises with its fragment; the samples register the
    who-guard (Self / Opp) and the EVENT amount encodes EFFECT_LP_EVENT with s0 = sign * mul."""
    for entry, fragment in LP_REJECTS:
        try:
            render_scripts_table([entry], "in-memory LP trigger rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"LP trigger {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"LP trigger {entry} was accepted; it must be rejected")
    for sample in SKELETON_TRIGGER_SAMPLES:
        if sample["trigger"] not in LP_WHO_TRIGGERS:
            continue
        rows, _ = build_registry_rows({"scripts": [sample], "effects": []})
        want = _trigger_condition(sample["trigger"], sample["who"])
        if not rows or any(r.condition != want for r in rows):
            raise SystemExit(f"LP trigger sample {sample['trigger']} rows {[r.condition for r in rows]}, want {want}")
    event = render_scripts_table([{"cardId": "SKELETON_SAMPLE", "trigger": "ON_LP_GAIN", "who": "SELF", "steps": [
        {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "EVENT", "sign": -1, "mul": 3}}]}],
        "in-memory EVENT amount sample")
    if "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_EVENT, 0, -3, 0 }," not in event:
        raise SystemExit("EVENT amount sample does not encode EFFECT_LP_EVENT with s0 = sign * mul")
    print(f"LP trigger rejections ok ({len(LP_REJECTS)} cases)")


# SK_COIN heads / tails branches: valid shapes and the exact row each one encodes (a0 = tails, a1 = heads - 1), then the
# rejected shapes, each with a fragment of the SystemExit message.
COIN_TAILS_SAMPLES = [
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "{ EFFECT_SCRIPT_SK_COIN, 0, 0, 0, 0, 0 }"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 1, "tails": 1}, {"op": "SK_DRAW", "who": "SELF", "count": 2},
                {"op": "SK_DRAW", "who": "OPP", "count": 2}]},
     "{ EFFECT_SCRIPT_SK_COIN, 1, 0, 0, 0, 0 }"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 3}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
                {"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "SK_DRAW", "who": "OPP", "count": 1}]},
     "{ EFFECT_SCRIPT_SK_COIN, 0, 2, 0, 0, 0 }"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 2, "tails": 2}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
                {"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "SK_DRAW", "who": "OPP", "count": 1},
                {"op": "SK_DRAW", "who": "OPP", "count": 1}, {"op": "SK_DRAW", "who": "BOTH", "count": 1}]},
     "{ EFFECT_SCRIPT_SK_COIN, 2, 1, 0, 0, 0 }"),
]
COIN_TAILS_REJECTS = [
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [{"op": "SK_COIN"}]},
     "SK_COIN needs 1 step(s) after it"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 2, "tails": 1}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
                {"op": "SK_DRAW", "who": "OPP", "count": 1}]},
     "SK_COIN needs 3 step(s) after it"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "tails": 1}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "SK_COIN needs 2 step(s) after it"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 0}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "heads must be an integer 1..4"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 5}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "heads must be an integer 1..4"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "tails": 5}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "tails must be an integer 0..4"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "tails": True}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "tails must be an integer 0..4"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "who": "SELF"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "SK_COIN takes heads and tails only"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN"}, {"op": "SK_COIN"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "SK_COIN cannot be inside a heads or tails branch"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 1, "tails": 1}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
                {"op": "SK_COIN"}, {"op": "SK_DRAW", "who": "OPP", "count": 1}]},
     "SK_COIN cannot be inside a heads or tails branch"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN", "heads": 1, "tails": 1}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
                {"op": "SK_DESTROY_SELF"}]},
     "SK_DESTROY_SELF cannot be inside a heads or tails branch"),
    ({"cardId": "CUP_OF_ACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_COIN"}, {"op": "SK_DESTROY_SELF"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "SK_DESTROY_SELF cannot be inside a heads or tails branch"),
]


# INF12 SK_CHOICE (Poison of the Old Man): valid shapes and their rows (a0 = second, a1 = first - 1, a2 = ai_branch), and the
# rejected shapes with their message fragments.
CHOICE_SAMPLES = [
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 2}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1200},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800}]},
     "{ EFFECT_SCRIPT_SK_CHOICE, 1, 0, 2, 0, 0 }"),
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "first": 2, "second": 1, "ai_branch": 1}, {"op": "SK_DRAW", "who": "SELF", "count": 1},
                {"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "SK_DRAW", "who": "OPP", "count": 1}]},
     "{ EFFECT_SCRIPT_SK_CHOICE, 1, 1, 1, 0, 0 }"),
]

CHOICE_REJECTS = [
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 1}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1200}]},
     "SK_CHOICE needs 2 step(s) after it"),
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 3}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1200},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800}]},
     "SK_CHOICE needs ai_branch 1 or 2"),
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 1, "who": "SELF"}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1200},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800}]},
     "SK_CHOICE takes first, second and ai_branch only"),
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 1}, {"op": "SK_CHOICE", "ai_branch": 1},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800}]},
     "SK_CHOICE cannot be inside a first or second branch"),
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 1}, {"op": "SK_DESTROY_SELF"},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800}]},
     "SK_DESTROY_SELF cannot be inside a first or second branch"),
    ({"cardId": "POISON_OF_THE_OLD_MAN", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_CHOICE", "ai_branch": 1}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1200},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800}]},
     "SK_CHOICE is only valid in an ACTIVATE SPELL entry"),
]


def check_coin_branches() -> None:
    """SK_COIN heads / tails: each valid shape renders its encoded row; each rejected shape raises with its fragment."""
    for entry, row in CHOICE_SAMPLES:
        text = render_scripts_table([entry], "in-memory choice sample")
        if row not in text:
            raise SystemExit(f"choice sample {entry['steps'][0]}: row {row} not rendered")
    for entry, fragment in CHOICE_REJECTS:
        try:
            render_scripts_table([entry], "in-memory choice rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_CHOICE {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_CHOICE {entry['steps']} was accepted; it must be rejected")
    print(f"SK_CHOICE branches ok ({len(CHOICE_SAMPLES)} shapes, {len(CHOICE_REJECTS)} rejections)")
    for entry, row in COIN_TAILS_SAMPLES:
        text = render_scripts_table([entry], "in-memory coin sample")
        if row not in text:
            raise SystemExit(f"coin sample {entry['steps'][0]}: row {row} not rendered")
    for entry, fragment in COIN_TAILS_REJECTS:
        try:
            render_scripts_table([entry], "in-memory coin rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"SK_COIN {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"SK_COIN {entry['steps']} was accepted; it must be rejected")
    print(f"SK_COIN branches ok ({len(COIN_TAILS_SAMPLES)} shapes, {len(COIN_TAILS_REJECTS)} rejections)")


# Two effects on one card: the first entry keeps s<CARD>Steps, the second gets s<CARD>_2Steps.
TWO_EFFECT_SAMPLE = [
    {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "IGNITION",
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
    {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "PERMANENT",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]},
]

# Each must be rejected by the generator with a message containing the fragment.
TWO_EFFECT_REJECTIONS = [
    ("four trigger entries",
     [dict(TWO_EFFECT_SAMPLE[0]), dict(TWO_EFFECT_SAMPLE[1]),
      {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_SUMMON",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
      {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_ATTACKED",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
     "at most 3"),
    ("two IGNITIONs",
     [dict(TWO_EFFECT_SAMPLE[0]), dict(TWO_EFFECT_SAMPLE[0])],
     "two player-activated entries"),
    ("same trigger twice",
     [{"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_SUMMON",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
      {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_SUMMON",
       "steps": [{"op": "SK_DRAW", "who": "OPP", "count": 1}]}],
     "two entries with trigger ON_SUMMON"),
    ("ON_DESTROYED and ON_BATTLE_DESTROYED",
     [{"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_DESTROYED", "kind": "SPELL",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
      {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_BATTLE_DESTROYED", "kind": "SPELL",
       "steps": [{"op": "SK_DRAW", "who": "OPP", "count": 1}]}],
     "ON_DESTROYED already covers battle destruction"),
    ("plain entry and trigger with the same kind",
     [{"cardId": "BLUE_EYES_WHITE_DRAGON", "kind": "SPELL",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "END"}]},
      {"cardId": "BLUE_EYES_WHITE_DRAGON", "kind": "SPELL", "trigger": "ACTIVATE",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
     "their kinds must differ"),
]


def check_two_effect_card() -> None:
    """Two entries on one card render two arrays and two rows; the bad cases raise SystemExit."""
    text = render_scripts_table(TWO_EFFECT_SAMPLE, "in-memory two-effect sample")
    for sym in ("sBLUE_EYES_WHITE_DRAGONSteps[]", "sBLUE_EYES_WHITE_DRAGON_2Steps[]",
                "ARRAY_COUNT(sBLUE_EYES_WHITE_DRAGON_2Steps)"):
        if sym not in text:
            raise SystemExit(f"two-effect sample did not render {sym}")
    rows, _ = build_registry_rows({"scripts": TWO_EFFECT_SAMPLE, "effects": []})
    mine = [r for r in rows if r.card == "BLUE_EYES_WHITE_DRAGON"]
    if sorted(r.script_index for r in mine) != [0, 1]:
        raise SystemExit("two-effect sample: registry rows do not point at both scripts")
    if sorted(r.kind for r in mine) != ["EFFECT_KIND_ACTIVATED", "EFFECT_KIND_PERMANENT"]:
        raise SystemExit("two-effect sample: wrong kinds on the registry rows")

    three = render_scripts_table(TWO_EFFECT_SAMPLE + [{"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_SUMMON",
                                                       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}], "three")
    if "sBLUE_EYES_WHITE_DRAGON_3Steps[]" not in three:
        raise SystemExit("three-entry sample did not render sBLUE_EYES_WHITE_DRAGON_3Steps[] (PG30 limit is 3)")

    for label, entries, fragment in TWO_EFFECT_REJECTIONS:
        try:
            render_scripts_table(entries, label)
            build_registry_rows({"scripts": entries, "effects": []})
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"{label}: rejected with {str(exc)!r}, want {fragment!r}")
            continue
        raise SystemExit(f"{label}: was not rejected")
    print(f"two-effect card ok (2 rows, {len(TWO_EFFECT_REJECTIONS)} rejections)")


# RULE entries in memory: a monster with two flags, a monster with a RULE plus an IGNITION, and the
# Sorcerer of Dark Magic Trap lock (NO_TRAPS_ON_YOUR_TURN).
RULE_SAMPLES = [
    {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "RULE", "rules": ["DIRECT_ATTACK", "PIERCING"]},
    {"cardId": "DARK_MAGICIAN", "trigger": "RULE", "rules": ["CANNOT_ATTACK"]},
    {"cardId": "SORCERER_OF_DARK_MAGIC", "trigger": "RULE", "rules": ["NO_TRAPS_ON_YOUR_TURN"]},
    {"cardId": "DARK_MAGICIAN", "trigger": "IGNITION",
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
]

# Each must be rejected by the generator with a message containing the fragment.
RULE_REJECTIONS = [
    ("RULE with steps",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"],
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
     "may not have 'steps'"),
    ("RULE with opt",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"], "opt": True}],
     "may not have 'opt'"),
    ("unknown flag",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["INVINCIBLE"]}],
     "unknown rule 'INVINCIBLE'"),
    ("repeated flag",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING", "PIERCING"]}],
     "repeats a flag"),
    ("empty rules",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": []}],
     "rules must be a non-empty list"),
    ("spell card, monster flag, no grant",
     [{"cardId": "MONSTER_REBORN", "trigger": "RULE", "rules": ["PIERCING"]}],
     "without a grant its RULE flags are global locks"),
    ("monster grant with a global flag",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["NO_TRAPS"],
       "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
     "a monster grant gives"),
    ("self-only flag in a monster grant",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["DOUBLE_DIRECT_BATTLE_DAMAGE"],
       "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
     "a monster grant gives"),
    ("param without a param flag",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"], "param": 5}],
     "is only for"),
    ("param flag without a param",
     [{"cardId": "OBNOXIOUS_CELTIC_GUARDIAN", "trigger": "RULE", "rules": ["BATTLE_IMMUNE_VS_ATK_MIN"]}],
     "needs a \"param\""),
    ("ATK param out of range",
     [{"cardId": "OBNOXIOUS_CELTIC_GUARDIAN", "trigger": "RULE", "rules": ["BATTLE_IMMUNE_VS_ATK_MIN"],
       "param": 0}],
     "must be an integer 1..65535"),
    ("unknown type name for a type param",
     [{"cardId": "THE_SANCTUARY_IN_THE_SKY", "trigger": "RULE", "rules": ["BATTLE_DAMAGE_ZERO_FOR_TYPE"],
       "param": "DRAGON"}],
     "must be one of"),
    ("two param flags on one card",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["SS_ONLY_ATTRIBUTE", "BATTLE_DAMAGE_ZERO_FOR_TYPE"],
       "param": "WIND"}],
     "one param per card"),
    ("grant with a non-monster filter",
     [{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["PIERCING"],
       "grant": {"who": "SELF", "filter": {"card_kind": "SPELL"}}}],
     "filter card_kind must be MONSTER"),
    ("grant with a global flag",
     [{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["NO_TRAPS"],
       "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
     "a grant gives"),
    ("grant with a bad who",
     [{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["PIERCING"],
       "grant": {"who": "EVENT_CONTROLLER", "filter": {"card_kind": "MONSTER"}}}],
     "who must be one of"),
    ("grant on a plain entry",
     [{"cardId": "MIRROR_WALL", "kind": "TRAP", "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
     "needs a trigger"),
    ("two RULE entries on one card",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"]},
      {"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["DIRECT_ATTACK"]}],
     "two RULE entries"),
    ("RULE counts toward the three-entry limit",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"]},
      {"cardId": "SUMMONED_SKULL", "trigger": "IGNITION",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
      {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
      {"cardId": "SUMMONED_SKULL", "trigger": "ON_ATTACKED",
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
     "at most 3"),
    ("NO_TRAPS_ON_YOUR_TURN on a spell card",
     [{"cardId": "MONSTER_REBORN", "trigger": "RULE", "rules": ["NO_TRAPS_ON_YOUR_TURN"]}],
     "without a grant its RULE flags are global locks"),
    ("NO_TRAPS_ON_YOUR_TURN in lower case",
     [{"cardId": "SORCERER_OF_DARK_MAGIC", "trigger": "RULE", "rules": ["no_traps_on_your_turn"]}],
     "unknown rule 'no_traps_on_your_turn'"),
    ("RULE keys on a plain entry",
     [{"cardId": "SUMMONED_SKULL", "kind": "SPELL", "rules": ["PIERCING"],
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "END"}]}],
     "needs a trigger"),
]


def check_rule_entries() -> None:
    """RULE rows render sorted with the right masks; the bad cases raise SystemExit."""
    card_ids = load_card_ids()
    text = "\n".join(render_rule_table(RULE_SAMPLES, card_ids))
    for want in ("  { BLUE_EYES_WHITE_DRAGON, EFFECT_RULE_PIERCING | EFFECT_RULE_DIRECT_ATTACK, 0, 0 },",
                 "  { DARK_MAGICIAN, EFFECT_RULE_CANNOT_ATTACK, 0, 0 },",
                 "  { SORCERER_OF_DARK_MAGIC, EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN, 0, 0 },",
                 "#define EFFECT_RULE_ROW_COUNT 3"):
        if want not in text:
            raise SystemExit(f"rule table did not render {want!r}")
    values = [entry[0] for entry in _rule_entries(RULE_SAMPLES, card_ids)]
    if len(values) != 3 or values != sorted(values):
        raise SystemExit("rule table is not sorted by cardId")
    lines = [line for line in text.splitlines() if line.startswith("  { ") and "EFFECT_RULE_" in line]
    if [card_ids[line.split()[1].rstrip(",")] for line in lines] != values:
        raise SystemExit("rule table rows do not follow the sorted card order")

    # A RULE entry is not a script: DARK_MAGICIAN's IGNITION is its only step array, and the rule
    # rows add no registry row.
    scripts_text = render_scripts_table(RULE_SAMPLES, "in-memory rule sample")
    if "sDARK_MAGICIANSteps[]" not in scripts_text or "sBLUE_EYES_WHITE_DRAGONSteps" in scripts_text:
        raise SystemExit("RULE entry rendered a step array")
    rows, _ = build_registry_rows({"scripts": RULE_SAMPLES, "effects": []})
    if len(rows) != 1 or rows[0].card != "DARK_MAGICIAN" or rows[0].kind != "EFFECT_KIND_ACTIVATED":
        raise SystemExit("RULE entry added a registry row")

    empty = "\n".join(render_rule_table([], card_ids))
    if "{ CARD_NONE, 0, 0, 0 }" not in empty or "#define EFFECT_RULE_ROW_COUNT 0" not in empty:
        raise SystemExit("empty rule table has no valid placeholder form")

    for label, entries, fragment in RULE_REJECTIONS:
        try:
            render_scripts_table(entries, label)
            build_registry_rows({"scripts": entries, "effects": []})
            render_rule_table(entries, card_ids)
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"{label}: rejected with {str(exc)!r}, want {fragment!r}")
            continue
        raise SystemExit(f"{label}: was not rejected")
    print(f"rule entries ok ({len(RULE_SAMPLES)} entries, {len(RULE_REJECTIONS)} rejections)")


# Self-test for a flag at bit 32 (check_wide_rule_flag). The flag is in-memory only: this header text stands in for
# include/effect.h, and the name is added to RULE_ENUM for the duration of the check. No real flag is added.
WIDE_RULE_SAMPLE_NAME = "SAMPLE_BIT32"
WIDE_RULE_SAMPLE_C = "EFFECT_RULE_SAMPLE_BIT32"
WIDE_RULE_SAMPLE_HEADER = "#define EFFECT_RULE_SAMPLE_BIT32 ((u64)1 << 32)\n"


def check_wide_rule_flag() -> None:
    """A flag at bit 32 round-trips through the generator: its define parses to bit 32, a RULE row and an SK_BIND step
    mask carry its name, the mask reads back as 1 << 32, and the step mask table holds it at the step's index."""
    if rule_define_bits(WIDE_RULE_SAMPLE_HEADER) != {WIDE_RULE_SAMPLE_C: 32}:
        raise SystemExit("wide rule sample: the define does not parse to bit 32")
    global RULE_FLAG_NAMES
    card_ids = load_card_ids()
    saved_names = RULE_FLAG_NAMES
    RULE_FLAG_NAMES = saved_names + (WIDE_RULE_SAMPLE_NAME,)
    RULE_ENUM[WIDE_RULE_SAMPLE_NAME] = WIDE_RULE_SAMPLE_C
    try:
        row_entries = [{"cardId": "DARK_MAGICIAN", "trigger": "RULE", "rules": [WIDE_RULE_SAMPLE_NAME]}]
        (entry,) = _rule_entries(row_entries, card_ids)
        mask = " | ".join(RULE_ENUM[name] for name in entry[2])
        if mask != WIDE_RULE_SAMPLE_C:
            raise SystemExit(f"wide rule sample: the row mask is {mask!r}")
        value = 0
        for token in mask.split("|"):
            value |= 1 << rule_define_bits(WIDE_RULE_SAMPLE_HEADER)[token.strip()]
        if value != 1 << 32:
            raise SystemExit("wide rule sample: the mask does not read back as bit 32")
        filters = FilterTable(card_ids)
        index = filters.step_mask_index(f"({mask})")
        if index == 0 or f"  ({mask}), /* {index} */" not in "\n".join(filters.render()):
            raise SystemExit("wide rule sample: the step mask table does not hold the mask at its index")
    finally:
        del RULE_ENUM[WIDE_RULE_SAMPLE_NAME]
        RULE_FLAG_NAMES = saved_names
    print("wide rule flag ok (bit 32 round-trips through the row and the step mask table)")


# while conditions in memory: one sample per kind (the three pilots among them), then the rejections. Each rejection must
# raise SystemExit with its fragment.
WHILE_SAMPLES = [
    {"cardId": "AMPHIBIOUS_BUGROTH_MK_3", "trigger": "RULE", "rules": ["DIRECT_ATTACK"], "while": {"field": "UMI"}},
    {"cardId": "BLACK_TYRANNO", "trigger": "RULE", "rules": ["DIRECT_ATTACK"], "while": {"opp_only_defense": True}},
    {"cardId": "DANCING_FAIRY", "trigger": "ON_STANDBY", "while": {"self_position": "DEFENSE"},
     "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1000}]},
    {"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"],
     "while": {"opp_only_faceup_atk_min": 1500}},
    {"cardId": "DARK_MAGICIAN", "trigger": "RULE", "rules": ["CANNOT_ATTACK"],
     "while": {"self_hand_and_backrow_empty": True}},
    {"cardId": "SORCERER_OF_DARK_MAGIC", "trigger": "IGNITION", "while": {"opp_turn": True},
     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
    {"cardId": "ARSENAL_BUG", "trigger": "PERMANENT", "while": {"no_other_own_type": "INSECT"},
     "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "set_to": 1000, "mode": "SCAN", "this_card": True}]},
    {"cardId": "YATA_GARASU", "trigger": "ON_END_PHASE", "while": {"self_summoned_or_flipped_this_turn": True},
     "steps": [{"op": "SK_RETURN_TO_HAND", "this_card": True}]},
    # GB1: the two Gladiator Beast while kinds (the stat clause and the tag-out row).
    {"cardId": "GLADIATOR_BEAST_LAQUARI", "trigger": "PERMANENT", "while": {"self_summoned_by_gb": True},
     "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 2100, "mode": "SCAN", "this_card": True}]},
    {"cardId": "GLADIATOR_BEAST_LAQUARI", "trigger": "ON_END_OF_BATTLE_PHASE", "optional": True,
     "while": {"self_battled_this_turn": True}, "steps": [{"op": "SK_RETURN_SELF_TO_DECK"}]},
    # PG30 (Tornado Wall): umi_on_field true (the RULE, param 0) and false (the destroy row, param 1, the negation).
    {"cardId": "TORNADO_WALL", "trigger": "RULE", "rules": ["NO_BATTLE_DAMAGE_TO_CONTROLLER"], "while": {"umi_on_field": True}},
    # PG32 (Mask of Dispel): marked_gone true (the destroy row, param 0) and false (the negation, param 1).
    {"cardId": "MASK_OF_DISPEL", "trigger": "PERMANENT", "while": {"marked_gone": True}, "steps": [{"op": "SK_DESTROY", "this_card": True}]},
    {"cardId": "GAIA_THE_FIERCE_KNIGHT", "trigger": "RULE", "rules": ["CANNOT_ATTACK"], "while": {"marked_gone": False}},
    {"cardId": "TORNADO_WALL", "trigger": "PERMANENT", "while": {"umi_on_field": False},
     "steps": [{"op": "SK_DESTROY", "this_card": True}]},
    # PG37 (Armed Dragon LV5 End Phase, Horus LV4 End Phase): the owner destroyed a monster by battle this turn (true only).
    {"cardId": "ARMED_DRAGON_LV5", "optional": True, "trigger": "ON_END_PHASE", "while": {"self_battle_killed_this_turn": True},
     "steps": [{"op": "SK_SEND_SELF_TO_GY"}]},
    # GB2: the two new while kinds (Alexander: IMMUNE_TO_SPELLS while Special Summoned; Torax: a GB summon and a battle).
    {"cardId": "GLADIATOR_BEAST_ALEXANDER", "trigger": "RULE", "rules": ["IMMUNE_TO_SPELLS"],
     "while": {"self_special_summoned": True}},
    {"cardId": "GLADIATOR_BEAST_TORAX", "optional": True, "trigger": "ON_END_OF_BATTLE_PHASE",
     "while": {"self_summoned_by_gb_and_battled": True}, "steps": [{"op": "SK_RETURN_SELF_TO_DECK"}]},
    # B2: the LP whiles (Aromage Cananga's PERMANENT stat clause, Aromage Bergamot's Plant grant), lp_higher and lp_lower.
    {"cardId": "AROMAGE_CANANGA", "trigger": "PERMANENT", "while": {"lp_higher": True},
     "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": -500, "mode": "SCAN", "who": "OPP",
                "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
    {"cardId": "AROMAGE_BERGAMOT", "trigger": "RULE", "rules": ["PIERCING"], "while": {"lp_lower": True},
     "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER", "type": "PLANT"}}},
    # INF8 (Elemental HERO Mariner): the owner has a face-down Spell or Trap (self_backrow_face_down, true only).
    {"cardId": "ELEMENTAL_HERO_MARINER", "trigger": "RULE", "rules": ["DIRECT_ATTACK"], "while": {"self_backrow_face_down": True}},
    # INF8 (Boot Up Soldier Dread Dynamo): a PERMANENT scan while the owner controls a Gadget monster (the filter index param).
    {"cardId": "BOOT_UP_SOLDIER_DREAD_DYNAMO", "trigger": "PERMANENT", "while": {"self_controls_monster": {"card_kind": "MONSTER", "name_contains": "Gadget"}},
     "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 2000, "mode": "SCAN", "this_card": True}]},
    # INF9 (Captain Gold): the PERMANENT destroy while the field is not Skyscraper (field_not, a FIELD_CUSTOM_* name).
    {"cardId": "ELEMENTAL_HERO_CAPTAIN_GOLD", "trigger": "PERMANENT", "while": {"field_not": "CUSTOM_SKYSCRAPER"},
     "steps": [{"op": "SK_DESTROY", "this_card": True}]},
    # INF9 (Adusted Gold's attack clause, the negation of self_controls_monster): no owner Fusion means no attack.
    {"cardId": "EVIL_HERO_ADUSTED_GOLD", "trigger": "RULE", "rules": ["CANNOT_ATTACK"],
     "while": {"self_controls_no_monster": {"card_kind": "MONSTER", "color": "FUSION"}}},
]

WHILE_REJECTS = [
    ("unknown while key",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"], "while": {"turn": True}}],
     "unknown while key 'turn'"),
    ("two while keys",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"],
       "while": {"field": "UMI", "opp_turn": True}}],
     "takes exactly one key"),
    ("empty while",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"], "while": {}}],
     "takes exactly one key"),
    ("while not an object",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"], "while": "UMI"}],
     "must be an object"),
    ("bad field name",
     [{"cardId": "AMPHIBIOUS_BUGROTH_MK_3", "trigger": "RULE", "rules": ["DIRECT_ATTACK"], "while": {"field": "MOON"}}],
     "is not a field name"),
    ("field name with the FIELD_ prefix",
     [{"cardId": "AMPHIBIOUS_BUGROTH_MK_3", "trigger": "RULE", "rules": ["DIRECT_ATTACK"],
       "while": {"field": "FIELD_UMI"}}],
     "is not a field name"),
    ("bad self_position",
     [{"cardId": "DANCING_FAIRY", "trigger": "ON_STANDBY", "while": {"self_position": "SIDEWAYS"},
       "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1000}]}],
     "self_position must be ATTACK or DEFENSE"),
    ("ATK below range",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"],
       "while": {"opp_only_faceup_atk_min": 0}}],
     "out of range"),
    ("ATK above range",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"],
       "while": {"opp_only_faceup_atk_min": 10001}}],
     "out of range"),
    ("ATK given as a string",
     [{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"],
       "while": {"opp_only_faceup_atk_min": "1500"}}],
     "out of range"),
    ("bool form given false",
     [{"cardId": "BLACK_TYRANNO", "trigger": "RULE", "rules": ["DIRECT_ATTACK"], "while": {"opp_only_defense": False}}],
     "takes true only"),
    ("grant while with two keys",
     [{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["PIERCING"],
       "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}, "while": {"opp_turn": True, "lp_higher": True}}],
     "takes exactly one key"),
    ("lp_lower given false",
     [{"cardId": "AROMAGE_BERGAMOT", "trigger": "RULE", "rules": ["PIERCING"], "while": {"lp_lower": False},
       "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
     "takes true only"),
    ("UNTIL_OPP_TURN_END outside ON_LP_GAIN",
     [{"cardId": "AROMAGE_BERGAMOT", "trigger": "ON_SUMMON", "steps": [{"op": "SK_STAT_DELTA", "this_card": True,
       "stat": "BOTH", "amount": 1000, "mode": "UNTIL_OPP_TURN_END"}]}],
     "UNTIL_OPP_TURN_END needs this_card true in an ON_LP_GAIN entry"),
    ("UNTIL_OPP_TURN_END with who",
     [{"cardId": "AROMAGE_BERGAMOT", "trigger": "ON_LP_GAIN", "who": "SELF", "steps": [{"op": "SK_STAT_DELTA",
       "this_card": True, "who": "SELF", "stat": "BOTH", "amount": 1000, "mode": "UNTIL_OPP_TURN_END"}]}],
     "takes no who"),
    ("UNTIL_OPP_TURN_END with PER",
     [{"cardId": "AROMAGE_BERGAMOT", "trigger": "ON_LP_GAIN", "who": "SELF", "steps": [{"op": "SK_STAT_DELTA",
       "this_card": True, "stat": "BOTH", "amount": 1000, "mode": "UNTIL_OPP_TURN_END", "per": {"who": "SELF", "zone": "FIELD"}}]}],
     "takes no who, filter, per"),
    ("while on a plain entry",
     [{"cardId": "SUMMONED_SKULL", "kind": "SPELL", "while": {"opp_turn": True},
       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "END"}]}],
     "needs a trigger"),
]


def _struct_block(text: str, card: str) -> list[str]:
    """Lines of the sEffectScripts row that starts with '    <card>,' (up to its closing '  },')."""
    lines = text.splitlines()
    start = lines.index(f"    {card},", lines.index("static const struct EffectScript sEffectScripts[] "
                                                  "__attribute__((section(\".text\"))) = {"))
    end = start
    while lines[end] != "  },":
        end += 1
    return lines[start:end]


def check_while_conditions() -> None:
    """while: the table has one entry per kind, the rows carry the right index, and the bad cases raise SystemExit."""
    card_ids = load_card_ids()
    table_text = "\n".join(render_while_table(WHILE_SAMPLES))
    for want in ("  { EFFECT_WHILE_ALWAYS, 0, 0 },",
                 "  { EFFECT_WHILE_FIELD, 0, FIELD_UMI },",
                 "  { EFFECT_WHILE_OPP_ONLY_DEFENSE, 0, 0 },",
                 "  { EFFECT_WHILE_SELF_POSITION, 0, EFFECT_POS_DEFENSE },",
                 "  { EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN, 0, 1500 },",
                 "  { EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY, 0, 0 },",
                 "  { EFFECT_WHILE_OPP_TURN, 0, 0 },",
                 "  { EFFECT_WHILE_NO_OTHER_OWN_TYPE, 0, TYPE_INSECT },",
                 "  { EFFECT_WHILE_SUMMONED_OR_FLIPPED_THIS_TURN, 0, 0 },",
                 "  { EFFECT_WHILE_UMI_ON_FIELD, 0, 0 },",
                 "  { EFFECT_WHILE_UMI_ON_FIELD, 0, 1 },",
                 "  { EFFECT_WHILE_MARKED_GONE, 0, 0 },",
                 "  { EFFECT_WHILE_MARKED_GONE, 0, 1 },",
                 "  { EFFECT_WHILE_BATTLE_KILLED_THIS_TURN, 0, 0 },",
                 "  { EFFECT_WHILE_SUMMONED_BY_GB, 0, 0 },",
                 "  { EFFECT_WHILE_BATTLED_THIS_TURN, 0, 0 },",
                 "  { EFFECT_WHILE_SELF_SPECIAL_SUMMONED, 0, 0 },",
                 "  { EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED, 0, 0 },",
                 "  { EFFECT_WHILE_LP_HIGHER, 0, 0 },",
                 "  { EFFECT_WHILE_LP_LOWER, 0, 0 },",
                 "  { EFFECT_WHILE_SELF_BACKROW_FACE_DOWN, 0, 0 },",
                 "  { EFFECT_WHILE_SELF_CONTROLS_MONSTER, 0, 1 },",
                 "  { EFFECT_WHILE_FIELD_NOT, 0, FIELD_CUSTOM_SKYSCRAPER },",
                 "  { EFFECT_WHILE_SELF_CONTROLS_NO_MONSTER, 0, 2 },",
                 "#define EFFECT_WHILE_COND_COUNT 24"):
        if want not in table_text:
            raise SystemExit(f"while table did not render {want!r}")
    if {kind for kind, _ in while_table(WHILE_SAMPLES)[0]} != set(WHILE_KIND_NAMES):
        raise SystemExit("while samples do not cover every while kind")

    rule_text = "\n".join(render_rule_table(WHILE_SAMPLES, card_ids))
    for want in ("  { AMPHIBIOUS_BUGROTH_MK_3, EFFECT_RULE_DIRECT_ATTACK, 1, 0 },",
                 "  { BLACK_TYRANNO, EFFECT_RULE_DIRECT_ATTACK, 2, 0 },",
                 "  { SUMMONED_SKULL, EFFECT_RULE_PIERCING, 4, 0 },",
                 "  { DARK_MAGICIAN, EFFECT_RULE_CANNOT_ATTACK, 5, 0 },"):
        if want not in rule_text:
            raise SystemExit(f"rule table did not render {want!r}")

    scripts_text = render_scripts_table(WHILE_SAMPLES, "in-memory while sample")
    block = _struct_block(scripts_text, "DANCING_FAIRY")
    if block[-1] != "    0," or block[-2] != "    3," or block[-3] != "    0,":
        raise SystemExit(f"DANCING_FAIRY script row has {block[-3:]}, want eventFilter 0, whileCond 3, summonMode 0")

    # A row without "while" (here: the IGNITION has one, a bare trigger does not) keeps index 0.
    plain = render_scripts_table([SKELETON_SAMPLE_SCRIPT], "in-memory plain sample")
    if _struct_block(plain, "SKELETON_SAMPLE")[-1] != "    0,":
        raise SystemExit("an entry without while did not render whileCond 0")

    for label, entries, fragment in WHILE_REJECTS:
        try:
            render_scripts_table(entries, label)
            build_registry_rows({"scripts": entries, "effects": []})
            render_rule_table(entries, card_ids)
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"{label}: rejected with {str(exc)!r}, want {fragment!r}")
            continue
        raise SystemExit(f"{label}: was not rejected")
    print(f"while conditions ok ({len(WHILE_SAMPLES)} entries, {len(WHILE_REJECTS)} rejections)")


# Grants and global locks in memory: a grant trap (monsters of both sides, level 4+), a grant trap for its own
# controller (Dragon-type), a Trap that locks Traps and a monster that locks Spells.
GRANT_SAMPLES = [
    {"cardId": "GRAVITY_BIND", "trigger": "RULE", "rules": ["CANNOT_ATTACK"],
     "grant": {"who": "BOTH", "filter": {"card_kind": "MONSTER", "level_min": 4}}},
    {"cardId": "DRAGON_S_RAGE", "trigger": "RULE", "rules": ["PIERCING"],
     "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER", "type": "DRAGON"}}},
    {"cardId": "ROYAL_DECREE", "trigger": "RULE", "rules": ["NO_TRAPS"]},
    {"cardId": "SPELL_CANCELLER", "trigger": "RULE", "rules": ["NO_SPELLS"]},
    {"cardId": "ULTIMATE_OBEDIENT_FIEND", "trigger": "RULE", "rules": ["ATTACK_ONLY_IF_ALONE"]},
]


def check_grant_entries() -> None:
    """Grant rows render with their who and filter index; global locks stay in the rule table; no registry row."""
    card_ids = load_card_ids()
    scripts_text = render_scripts_table(GRANT_SAMPLES, "in-memory grant sample")
    grant_lines = [line for line in scripts_text.splitlines() if line.startswith("  { ") and "EFFECT_RULE_" in line]
    if "  { GRAVITY_BIND, EFFECT_WHO_BOTH, 1, EFFECT_RULE_CANNOT_ATTACK, 0 }," not in grant_lines:
        raise SystemExit(f"grant table did not render GRAVITY_BIND: {grant_lines}")
    if "  { DRAGON_S_RAGE, EFFECT_WHO_SELF, 2, EFFECT_RULE_PIERCING, 0 }," not in grant_lines:
        raise SystemExit(f"grant table did not render DRAGON_S_RAGE: {grant_lines}")
    if "#define EFFECT_GRANT_ROW_COUNT 2" not in scripts_text:
        raise SystemExit("grant table row count is not 2")
    rule_text = "\n".join(render_rule_table(GRANT_SAMPLES, card_ids))
    if "GRAVITY_BIND" in rule_text or "DRAGON_S_RAGE" in rule_text:
        raise SystemExit("a grant card has self rule bits")
    for want in ("  { ROYAL_DECREE, EFFECT_RULE_NO_TRAPS, 0, 0 },", "  { SPELL_CANCELLER, EFFECT_RULE_NO_SPELLS, 0, 0 },",
                 "  { ULTIMATE_OBEDIENT_FIEND, EFFECT_RULE_ATTACK_ONLY_IF_ALONE, 0, 0 },",
                 "#define EFFECT_RULE_ROW_COUNT 3"):
        if want not in rule_text:
            raise SystemExit(f"rule table did not render {want!r}")
    rows, _ = build_registry_rows({"scripts": GRANT_SAMPLES, "effects": []})
    if rows:
        raise SystemExit("RULE entries added registry rows")
    empty = "\n".join(render_grant_table([], card_ids, FilterTable(card_ids), {(WHILE_ALWAYS): 0}))
    if "{ CARD_NONE, 0, 0, 0, 0 }" not in empty or "#define EFFECT_GRANT_ROW_COUNT 0" not in empty:
        raise SystemExit("empty grant table has no valid placeholder form")
    print(f"grant entries ok ({len(GRANT_SAMPLES)} entries)")


# LAST_CARD amounts, SK_SPECIAL_SUMMON from_who / to_who and the atk_max_lp filter key. Accepted shapes (the pilots'
# entries) and the rejected shapes, each with a fragment of the SystemExit message.
LAST_CARD_SAMPLES = [
    {"cardId": "THESTALOS_THE_FIRESTORM_MONARCH", "trigger": "ON_SUMMON",
     "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1},
               {"op": "SK_CHANGE_LP", "who": "OPP",
                "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1, "mul": 100}}]},
    {"cardId": "SPHINX_TELEIA", "trigger": "ON_BATTLE_DESTROYS",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                "amount": {"from": "LAST_CARD", "stat": "DEF", "sign": -1, "div": 2}}]},
    {"cardId": "RING_OF_DESTRUCTION", "kind": "TRAP", "trigger": "TRAP_ON_OPP_TURN_START",
     "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                "filter": {"card_kind": "MONSTER", "face_up_only": True, "atk_max_lp": True}},
               {"op": "SK_CHANGE_LP", "who": "BOTH",
                "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1}}]},
    {"cardId": "MAGICIANS_CIRCLE", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
     "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                "filter": {"card_kind": "MONSTER", "type": "SPELLCASTER", "atk_max": 2000}},
               {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "from_who": "OPP", "to_who": "OPP", "count": 1,
                "filter": {"card_kind": "MONSTER", "type": "SPELLCASTER", "atk_max": 2000}}]},
    {"cardId": "AUTONOMOUS_ACTION_UNIT", "kind": "SPELL", "trigger": "ACTIVATE",
     "steps": [{"op": "SK_REQUIRE", "lp_min": 1500},
               {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1500},
               {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "count": 1,
                "filter": {"card_kind": "MONSTER"}}]},
]

_LAST_CARD_STEP = {"op": "SK_CHANGE_LP", "who": "OPP"}
_LAST_CARD_TRAP = {"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK"}

LAST_CARD_REJECTS = [
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "DECK", "stat": "ATK", "sign": -1}}]},
     "amount from must be LAST_CARD"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "sign": -1}}]},
     "amount missing keys ['stat']"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "LV", "sign": -1}}]},
     "amount stat must be one of"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": 2}}]},
     "amount sign must be -1 or 1"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": True}}]},
     "amount sign must be -1 or 1"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1,
                                                                "div": 3}}]},
     "amount div must be 1 or 2"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1,
                                                                "mul": 0}}]},
     "amount mul must be an integer in 1..1000, got 0"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1,
                                                                "mul": 1001}}]},
     "amount mul must be an integer in 1..1000, got 1001"),
    ({**_LAST_CARD_TRAP, "steps": [{**_LAST_CARD_STEP, "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1,
                                                                "extra": 1}}]},
     "amount keys ['extra'] are not allowed"),
    ({"cardId": "NEGATE_ATTACK", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_STAGE", "who": "OPP", "mode": "TEMP", "count": 1,
                 "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1}}]},
     "an amount object is only for SK_CHANGE_LP"),
    ({**_LAST_CARD_TRAP, "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "from_who": "BOTH"}]},
     "from_who must be SELF or OPP, got 'BOTH'"),
    ({**_LAST_CARD_TRAP, "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "to_who": "EVENT_CONTROLLER"}]},
     "to_who must be SELF or OPP"),
    ({**_LAST_CARD_TRAP, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "to_who": "OPP"}]},
     "unknown keys ['to_who']"),
    ({**_LAST_CARD_TRAP, "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
                                   "filter": {"atk_max_lp": "yes"}}]},
     "atk_max_lp must be true or false"),
]


def check_last_card_and_summon_who() -> None:
    """LAST_CARD amounts, SK_SPECIAL_SUMMON from_who / to_who and atk_max_lp: the pilot shapes render with the
    expected C arguments, and every rejected shape raises with its fragment."""
    text = render_scripts_table(LAST_CARD_SAMPLES, "in-memory LAST_CARD and summon-who samples")
    expected = [
        "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_LEVEL, -100, 0 },",
        "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_DEF | EFFECT_LAST_DIV_2, -1, 0 },",
        "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_BOTH, EFFECT_LP_LAST_CARD, EFFECT_LAST_ATK, -1, 0 },",
        "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_OPP, EFFECT_ZONE_DECK, 1, EFFECT_WHO_OPP, ",
        "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_DECK, 1, EFFECT_WHO_SELF, ",
        "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, 1, EFFECT_WHO_OPP, ",
    ]
    for fragment in expected:
        if fragment not in text:
            raise SystemExit(f"LAST_CARD sample lacks {fragment!r}")
    for entry, fragment in LAST_CARD_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory LAST_CARD rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"LAST_CARD rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"LAST_CARD rejection {entry['steps']} was accepted; it must be rejected")
    print(f"LAST_CARD and summon-who ok ({len(LAST_CARD_SAMPLES)} samples, {len(LAST_CARD_REJECTS)} rejections)")


# SK_SPECIAL_SUMMON position: the Surface pilot shape (GY, Defense) and the rejected shapes, each with a fragment.
_SUMMON_POS_BASE = {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1}
SUMMON_POSITION_SAMPLES = [
    {"cardId": "SURFACE", "kind": "SPELL", "trigger": "ACTIVATE",
     "steps": [{**_SUMMON_POS_BASE, "position": "DEFENSE",
                "filter": {"card_kind": "MONSTER", "level_max": 3, "types": ["FISH", "SEA_SERPENT", "AQUA"]}}]},
    {"cardId": "SURFACE", "kind": "SPELL", "trigger": "ACTIVATE",
     "steps": [{**_SUMMON_POS_BASE, "from_who": "OPP", "position": "FACE_DOWN_DEFENSE"}]},
]

# (sample entry, fragment of the rendered table row or of the SystemExit message)
SUMMON_POSITION_ROWS = [
    (SUMMON_POSITION_SAMPLES[0],
     "EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, 1, "
     "(EFFECT_WHO_SELF | (EFFECT_SUMMON_POS_DEFENSE << EFFECT_SUMMON_POS_SHIFT)), "),
    (SUMMON_POSITION_SAMPLES[1],
     "EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, 1, "
     "(EFFECT_WHO_OPP | (EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE << EFFECT_SUMMON_POS_SHIFT)), "),
]

SUMMON_POSITION_REJECTS = [
    ({"cardId": "SURFACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{**_SUMMON_POS_BASE, "position": "SIDEWAYS"}]},
     "position 'SIDEWAYS' is not one of"),
    ({"cardId": "SURFACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{**_SUMMON_POS_BASE, "position": "defense"}]},
     "position 'defense' is not one of"),
    ({"cardId": "SURFACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{**_SUMMON_POS_BASE, "position": None}]},
     "position None is not one of"),
    ({"cardId": "SURFACE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "position": "DEFENSE"}]},
     "unknown keys ['position']"),
]


def check_summon_position() -> None:
    """SK_SPECIAL_SUMMON position: DEFENSE and FACE_DOWN_DEFENSE encode into the high byte of s0, the default (no key
    or ATTACK) renders exactly as the bare from_who, and every bad value or misplaced key raises with its fragment."""
    for entry, fragment in SUMMON_POSITION_ROWS:
        text = render_scripts_table([dict(entry)], "in-memory summon position sample")
        if fragment not in text:
            raise SystemExit(f"summon position sample lacks {fragment!r}")
    plain = {**SUMMON_POSITION_SAMPLES[0], "steps": [dict(_SUMMON_POS_BASE)]}
    explicit = {**SUMMON_POSITION_SAMPLES[0], "steps": [{**_SUMMON_POS_BASE, "position": "ATTACK"}]}
    if render_scripts_table([plain], "default") != render_scripts_table([explicit], "default"):
        raise SystemExit("position ATTACK does not render the same as no position key")
    if "EFFECT_WHO_SELF, 0 }" not in render_scripts_table([plain], "default"):
        raise SystemExit("default SK_SPECIAL_SUMMON s0 is no longer the bare from_who")
    for entry, fragment in SUMMON_POSITION_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory summon position rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"position rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"position rejection {entry['steps']} was accepted; it must be rejected")
    print(f"summon position ok ({len(SUMMON_POSITION_ROWS)} rows, {len(SUMMON_POSITION_REJECTS)} rejections)")


# SK_SPECIAL_SUMMON "from" as a list (multi-zone), and the filter key except_self_name. Rendered by check_skeleton_sample.
def _summon_list_entry(from_value, **over) -> dict:
    entry = {"cardId": "DRAGONS_MIRROR", "kind": "SPELL", "trigger": "ACTIVATE",
             "steps": [{"op": "SK_SPECIAL_SUMMON", "from": from_value, "count": 1}]}
    entry.update(over)
    return entry


SUMMON_LIST_ROWS = [
    (_summon_list_entry(["HAND", "DECK", "GRAVEYARD"]),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_MULTI_FLAG | EFFECT_ZONE_MULTI_HAND | "
     "EFFECT_ZONE_MULTI_DECK | EFFECT_ZONE_MULTI_GRAVEYARD), 1, EFFECT_WHO_SELF, 0 },"),
    (_summon_list_entry(["GRAVEYARD", "HAND"]),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_MULTI_FLAG | EFFECT_ZONE_MULTI_HAND | "
     "EFFECT_ZONE_MULTI_GRAVEYARD), 1, EFFECT_WHO_SELF, 0 },"),
    (_summon_list_entry("DECK"), "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_DECK, 1, EFFECT_WHO_SELF, 0 },"),
]

SUMMON_LIST_REJECTS = [
    (_summon_list_entry(["HAND"]), "from list needs 2 or 3 zones, got 1"),
    (_summon_list_entry([]), "from list needs 2 or 3 zones, got 0"),
    (_summon_list_entry(["HAND", "HAND"]), "from repeats a zone"),
    (_summon_list_entry(["HAND", "FIELD"]), "from 'FIELD' is not one of"),
    (_summon_list_entry(["HAND", "MONSTERS"]), "from 'MONSTERS' is not one of"),
    (_summon_list_entry("FIELD"), "from 'FIELD' not allowed"),
    (_summon_list_entry(["HAND", "DECK"], **{}) | {"steps": [{"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "DECK"],
                                                              "count": 1, "from_who": "BOTH"}]},
     "from_who must be SELF or OPP"),
]

EXCEPT_SELF_NAME_ENTRY = {
    "cardId": "DRAGONS_MIRROR", "kind": "SPELL", "trigger": "ACTIVATE",
    "steps": [{"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "DECK", "GRAVEYARD"], "count": 1,
               "filter": {"card_kind": "MONSTER", "name_contains": "Amazoness", "except_self_name": True}}],
}
EXCEPT_SELF_NAME_REJECTS = [
    ({**EXCEPT_SELF_NAME_ENTRY, "steps": [{"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "DECK"], "count": 1,
                                             "filter": {"except_self_name": "yes"}}]},
     "except_self_name must be true or false"),
    (_fusion_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"except_self_name": True}}),
     "filter flag except_self_name needs the owning card"),
]


# SK_SPECIAL_SUMMON event_card (PG7): the two approved shapes (Ghost Knight of Jackal, Goyo Guardian) and the rejected shapes.
def _event_card_entry(trigger: str = "ON_BATTLE_DESTROYS", **step_over) -> dict:
    step = {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "SELF", "position": "DEFENSE",
            "event_card": True}
    step.update(step_over)
    return {"cardId": "GHOST_KNIGHT_OF_JACKAL", "optional": True, "trigger": trigger, "steps": [step]}


EVENT_CARD_SAMPLES = [
    _event_card_entry(),
    {"cardId": "GOYO_GUARDIAN", "optional": True, "trigger": "ON_BATTLE_DESTROYS",
     "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "SELF",
                "position": "DEFENSE", "event_card": True}]},
]
EVENT_CARD_SAMPLE_FRAGMENT = ("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, "
                              "EFFECT_COUNT_EVENT_CARD, (EFFECT_WHO_OPP | (EFFECT_SUMMON_POS_DEFENSE << "
                              "EFFECT_SUMMON_POS_SHIFT)), 0 },")
EVENT_CARD_REJECTS = [
    (_event_card_entry(trigger="ON_BATTLE_DESTROYED"), "event_card needs trigger ON_BATTLE_DESTROYS, got 'ON_BATTLE_DESTROYED'"),
    (_event_card_entry(trigger="ON_SENT_TO_GY"), "event_card needs trigger ON_BATTLE_DESTROYS, got 'ON_SENT_TO_GY'"),
    (_event_card_entry(count=1), "event_card is exclusive with count"),
    (_event_card_entry(filter={"card_kind": "MONSTER"}), "event_card is exclusive with filter"),
    (_event_card_entry(**{"from": "DECK"}), "event_card needs from GRAVEYARD, got 'DECK'"),
    (_event_card_entry(**{"from": ["HAND", "GRAVEYARD"]}), "event_card needs from GRAVEYARD"),
    (_event_card_entry(from_who="SELF"), "event_card needs from_who OPP"),
    (_event_card_entry(event_card="yes"), "event_card must be true, got 'yes'"),
    (_event_card_entry(event_card=False), "event_card must be true, got False"),
    ({"cardId": "GHOST_KNIGHT_OF_JACKAL", "optional": True, "trigger": "ON_BATTLE_DESTROYS",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "event_card": True}]},
     "unknown keys ['event_card']"),
    ({"cardId": "GHOST_KNIGHT_OF_JACKAL", "optional": True, "trigger": "ON_BATTLE_DESTROYS",
      "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "SELF"}]},
     "missing keys ['count']"),
]


# PG23 ON_BATTLED samples (Harpie Lady #3's bind, D.D. Warrior's this_card banish) and the rejected shapes: (entry, fragment).
BATTLED_SAMPLES = [
    {"cardId": "D_D_WARRIOR", "trigger": "ON_BATTLED",
     "steps": [{"op": "SK_BANISH", "target": "EVENT"}, {"op": "SK_BANISH", "this_card": True}]},
    {"cardId": "HARPIE_LADY_3", "trigger": "ON_BATTLED",
     "steps": [{"op": "SK_BIND", "target": "EVENT", "rules": ["CANNOT_ATTACK"], "until": "OPP_NEXT_2_TURNS"}]},
    {"cardId": "HYPER_HAMMERHEAD", "trigger": "ON_BATTLED", "opp_not_destroyed": True,
     "steps": [{"op": "SK_RETURN_TO_HAND", "target": "EVENT"}]},
]
BATTLED_BIND_SAMPLE_FRAGMENT = "EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS"
BATTLED_REJECTS = [
    ({"cardId": "DES_KANGAROO", "trigger": "ON_BATTLE_DESTROYS", "self_attacked": True,
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "self_attacked is only for trigger ON_BATTLED"),
    ({"cardId": "DES_KANGAROO", "trigger": "ON_BATTLED", "self_attacked": "yes",
      "steps": [{"op": "SK_DESTROY", "target": "EVENT"}]}, "self_attacked must be true"),
    ({"cardId": "D_D_WARRIOR", "trigger": "ON_BATTLE_DESTROYS",
      "steps": [{"op": "SK_BANISH", "this_card": True}]}, "this_card"),
    ({"cardId": "D_D_WARRIOR", "trigger": "ON_BATTLED",
      "steps": [{"op": "SK_BANISH", "this_card": True, "who": "SELF"}]}, "unknown keys"),
    ({"cardId": "HARPIE_LADY_3", "trigger": "ON_BATTLED",
      "steps": [{"op": "SK_BIND", "target": "EVENT", "rules": ["CANNOT_ATTACK"], "until": "END_OF_TURN"}]},
     "until must be OPP_NEXT_2_TURNS"),
    ({"cardId": "HARPIE_LADY_3", "trigger": "ON_BATTLE_DESTROYS",
      "steps": [{"op": "SK_BIND", "target": "EVENT", "rules": ["CANNOT_ATTACK"], "until": "OPP_NEXT_2_TURNS"}]},
     "a step with target EVENT is only valid"),
    ({"cardId": "HARPIE_LADY_3", "trigger": "ON_BATTLED",
      "steps": [{"op": "SK_BIND", "target": "EVENT", "rules": ["CANNOT_ATTACK"]}]}, "until must be OPP_NEXT_2_TURNS"),
]


def check_battled_rows() -> None:
    """ON_BATTLED (PG23): the samples render (the bind carries its turn-count flag, the this_card banish its EFFECT_STEP_THIS_CARD), and
    every rejected shape raises with its fragment."""
    text = render_scripts_table(BATTLED_SAMPLES, "in-memory ON_BATTLED samples")
    if BATTLED_BIND_SAMPLE_FRAGMENT not in text:
        raise SystemExit("ON_BATTLED samples do not render the bind's turn-count flag")
    if "EFFECT_STEP_THIS_CARD" not in text or "EFFECT_STEP_EVENT" not in text:
        raise SystemExit("ON_BATTLED samples do not render the this_card step and the event-card steps")
    for entry, fragment in BATTLED_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory ON_BATTLED rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"ON_BATTLED rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"ON_BATTLED rejection {entry['steps']} was accepted; it must be rejected")
    print(f"ON_BATTLED ok ({len(BATTLED_SAMPLES)} samples, {len(BATTLED_REJECTS)} rejections)")


def check_event_card_summon() -> None:
    """SK_SPECIAL_SUMMON event_card: both approved rows render the event_card marker (EFFECT_COUNT_EVENT_CARD in the count
    slot, from_who OPP in s0), and every rejected shape raises with its fragment."""
    text = render_scripts_table(EVENT_CARD_SAMPLES, "in-memory event_card samples")
    if text.count(EVENT_CARD_SAMPLE_FRAGMENT) != len(EVENT_CARD_SAMPLES):
        raise SystemExit("event_card samples do not render the EFFECT_COUNT_EVENT_CARD row")
    for entry, fragment in EVENT_CARD_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory event_card rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"event_card rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"event_card rejection {entry['steps']} was accepted; it must be rejected")
    print(f"event_card ok ({len(EVENT_CARD_SAMPLES)} samples, {len(EVENT_CARD_REJECTS)} rejections)")


def check_summon_list_and_except_self() -> None:
    """SK_SPECIAL_SUMMON with a list "from" encodes the multi-zone mask (a string keeps its enum); bad lists are refused;
    the filter key except_self_name sets EFFECT_FILTER_EXCEPT_SELF_NAME and is refused on a Fusion filter."""
    for entry, fragment in SUMMON_LIST_ROWS:
        text = render_scripts_table([dict(entry)], "in-memory summon list sample")
        if fragment not in text:
            raise SystemExit(f"summon list sample lacks {fragment!r}")
    text = render_scripts_table([dict(EXCEPT_SELF_NAME_ENTRY)], "in-memory except_self_name sample")
    if "EFFECT_FILTER_EXCEPT_SELF_NAME" not in text:
        raise SystemExit("except_self_name did not set EFFECT_FILTER_EXCEPT_SELF_NAME")
    for entry, fragment in SUMMON_LIST_REJECTS + EXCEPT_SELF_NAME_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory summon list rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"summon list rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"summon list rejection {entry['steps']} was accepted; it must be rejected")
    print(f"SK_SPECIAL_SUMMON list and except_self_name ok ({len(SUMMON_LIST_ROWS)} rows, "
          f"{len(SUMMON_LIST_REJECTS) + len(EXCEPT_SELF_NAME_REJECTS)} rejections)")


# PER_PRIOR_COUNT on SK_STAGE, and the filter keys special_summoned / color / highest_atk. Accepted shapes (the pilots'
# shapes) and rejections, each with a fragment of the message.
PRIOR_SAMPLES = [
    {"cardId": "BAZOO_THE_SOUL_EATER", "trigger": "IGNITION", "steps": [
        {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 3, "filter": {"card_kind": "MONSTER"}},
        {"op": "SK_STAGE", "mode": "SELF_TURN", "amount": PRIOR_COUNT_AMOUNT}]},
    {"cardId": "WHITE_HORNED_DRAGON", "trigger": "ON_SUMMON", "steps": [
        {"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 5, "filter": {"card_kind": "SPELL"}},
        {"op": "SK_STAGE", "mode": "SELF_PERM", "amount": PRIOR_COUNT_AMOUNT}]},
    {"cardId": "KURIBOH", "trigger": "ON_SUMMON", "steps": [
        {"op": "SK_DISCARD", "who": "SELF", "count": 1},
        {"op": "SK_STAGE", "who": "SELF", "mode": "TEMP", "count": 1, "amount": PRIOR_COUNT_AMOUNT}]},
    {"cardId": "JOWGEN_THE_SPIRITUALIST", "trigger": "IGNITION", "opt": False, "steps": [
        {"op": "SK_DISCARD", "who": "SELF", "count": 1},
        {"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
         "filter": {"card_kind": "MONSTER", "special_summoned": True}}]},
    {"cardId": "MANJU_OF_THE_TEN_THOUSAND_HANDS", "trigger": "ON_SUMMON", "steps": [
        {"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "color": "RITUAL"}}]},
    {"cardId": "BOTTOMLESS_SHIFTING_SAND", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY", "stays_on_field": True,
     "steps": [{"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
                "filter": {"card_kind": "MONSTER", "face_up_only": True, "highest_atk": True}}]},
]
_PRIOR_TRAP = {"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK"}
_PRIOR_DESTROY = {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1}
PRIOR_REJECTS = [
    ({"cardId": "BAZOO_THE_SOUL_EATER", "trigger": "IGNITION", "steps": [
        {"op": "SK_STAGE", "mode": "SELF_TURN", "amount": PRIOR_COUNT_AMOUNT}]},
     "not allowed on the first step"),
    ({**_PRIOR_TRAP, "steps": [_PRIOR_DESTROY, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": PRIOR_COUNT_AMOUNT}]},
     "amount PER_PRIOR_COUNT is only for SK_STAGE"),
    ({"cardId": "WHITE_HORNED_DRAGON", "trigger": "ON_SUMMON", "steps": [
        {"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 5, "filter": {"card_kind": "SPELL"}},
        {"op": "SK_STAGE", "mode": "SELF_PERM", "amount": "PER_BANISHED"}]},
     "amount must be an integer"),
    ({"cardId": "MANJU_OF_THE_TEN_THOUSAND_HANDS", "trigger": "ON_SUMMON", "steps": [
        {"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "color": "RITUAL_CARD"}}]},
     "color 'RITUAL_CARD' is not one of"),
    ({"cardId": "JOWGEN_THE_SPIRITUALIST", "trigger": "IGNITION", "opt": False, "steps": [
        {"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
         "filter": {"card_kind": "ANY", "special_summoned": "yes"}}]},
     "special_summoned must be true or false"),
    ({"cardId": "BOTTOMLESS_SHIFTING_SAND", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY", "stays_on_field": True,
      "steps": [{"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
                 "filter": {"card_kind": "ANY", "highest_atk": True}}]},
     "highest_atk needs card_kind MONSTER"),
    ({"cardId": "BOTTOMLESS_SHIFTING_SAND", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY", "stays_on_field": True,
      "steps": [{"op": "SK_DESTROY", "who": "BOTH", "zone": "FIELD", "count": "ALL",
                 "filter": {"card_kind": "MONSTER", "highest_atk": True}}]},
     "highest_atk is only for SK_DESTROY with zone MONSTERS"),
    ({"cardId": "BOTTOMLESS_SHIFTING_SAND", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY", "stays_on_field": True,
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                 "filter": {"card_kind": "MONSTER", "highest_atk": True}}]},
     "highest_atk takes no pick and no target"),
    ({"cardId": "BOTTOMLESS_SHIFTING_SAND", "kind": "TRAP", "trigger": "TRAP_ON_MY_STANDBY", "stays_on_field": True,
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
                 "filter": {"card_kind": "MONSTER", "highest_atk": "yes"}}]},
     "highest_atk must be true or false"),
]


def check_prior_count_and_filters() -> None:
    """PER_PRIOR_COUNT on SK_STAGE and the special_summoned / color / highest_atk filter keys: the samples render with the
    right C words, and the rejected shapes raise."""
    text = render_scripts_table(PRIOR_SAMPLES, "in-memory PER_PRIOR_COUNT and filter-key samples")
    for fragment in ("EFFECT_STAGE_PRIOR_COUNT", "EFFECT_FILTER_SPECIAL_SUMMONED", "EFFECT_FILTER_HAS_COLOR",
                     "RITUAL_CARD", "EFFECT_FILTER_HIGHEST_ATK"):
        if fragment not in text:
            raise SystemExit(f"PER_PRIOR_COUNT sample lacks {fragment!r}")
    for entry, fragment in PRIOR_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory PER_PRIOR_COUNT rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PER_PRIOR_COUNT rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PER_PRIOR_COUNT rejection {entry['steps']} was accepted; it must be rejected")
    print(f"PER_PRIOR_COUNT and filter keys ok ({len(PRIOR_SAMPLES)} samples, {len(PRIOR_REJECTS)} rejections)")


# SK_DRAW "to_hand_size", SK_RETURN_TO_HAND zone SPELL_TRAP, SK_RETURN_TO_DECK, SK_ATK_SCALE (ADD_DEF, pick,
# destroy_at_end_phase), SK_REQUIRE opp_hand_min and the ON_FLIP trigger: rejection cases (entry, message fragment).
DECK_DRAW_FLIP_REJECTS = [
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "to_hand_size": 4}]},
     "needs exactly one of count and to_hand_size"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF"}]}, "needs exactly one of count and to_hand_size"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "to_hand_size": 0}]}, "to_hand_size must be an integer in 1..20"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_HAND", "who": "OPP", "zone": "DECK", "count": 1}]}, "zone 'DECK' not allowed"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "zone": "SPELL_TRAP", "count": 1}]},
     "zone 'SPELL_TRAP' not allowed"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True}]},
     "pick with who OPP needs picker SELF or OPP"),
    ({"cardId": "MIRROR_WALL", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
      "steps": [{"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "ADD_DEF"}]},
     "factor ADD_DEF is not used with target ATTACKER"),
    ({"cardId": "LIMITER_REMOVAL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ATK_SCALE", "who": "SELF", "count": 1, "factor": "ADD_DEF", "pick": True,
                 "destroy_at_end_phase": "yes"}]}, "destroy_at_end_phase must be true or false"),
    ({"cardId": "LIMITER_REMOVAL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ATK_SCALE", "who": "SELF", "count": 2, "factor": "ADD_DEF", "pick": True}]},
     "pick needs count 1"),
    ({"cardId": "LIMITER_REMOVAL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ATK_SCALE", "who": "SELF", "count": 1, "factor": "ZERO"}]},
     "factor ZERO is only for target ATTACKER"),
    ({"cardId": "SIXTH_SENSE", "kind": "TRAP", "trigger": "ON_FLIP",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "trigger ON_FLIP is for monsters"),
    ({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_REQUIRE", "opp_hand_min": 4, "who": "OPP"}]}, "who is not used without one of"),
]

# The accepted deck, draw, flip and ATK DEF shapes: rendered by check_deck_draw_flip.
DECK_DRAW_FLIP_OK = {
    "cardId": "WILD_NATURES_RELEASE", "kind": "SPELL", "trigger": "ACTIVATE",
    "steps": [
        {"op": "SK_ATK_SCALE", "who": "SELF", "count": 1, "factor": "ADD_DEF", "pick": True,
         "destroy_at_end_phase": True,
         "filter": {"card_kind": "MONSTER", "types": ["BEAST", "BEAST_WARRIOR"], "face_up_only": True}},
        {"op": "SK_RETURN_TO_HAND", "who": "BOTH", "zone": "SPELL_TRAP", "count": 1, "pick": True},
        {"op": "SK_DRAW", "who": "SELF", "to_hand_size": 4},
    ],
}
DECK_DRAW_FLIP_TRAP = {
    "cardId": "TRAP_DUSTSHOOT", "kind": "TRAP", "trigger": "TRAP_ON_OPP_TURN_START",
    "steps": [{"op": "SK_REQUIRE", "opp_hand_min": 4},
              {"op": "SK_RETURN_TO_DECK", "who": "OPP", "zone": "HAND", "count": 1,
               "filter": {"card_kind": "MONSTER"}}],
}


def check_deck_draw_flip() -> None:
    """Each rejected shape raises with its fragment; the accepted shapes render their factor, zone and delayed-destroy flags, and
    the ON_FLIP row carries the event code and the flip guard. Nothing is written."""
    for entry, fragment in DECK_DRAW_FLIP_REJECTS:
        try:
            render_scripts_table([entry], "in-memory deck/draw/flip rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"deck/draw/flip {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"deck/draw/flip {entry} was accepted; it must be rejected")
    text = render_scripts_table([DECK_DRAW_FLIP_OK, DECK_DRAW_FLIP_TRAP], "in-memory deck/draw/flip sample")
    for want in ("EFFECT_ATK_ADD_DEF", "EFFECT_ATK_DESTROY_AT_END_PHASE", "EFFECT_ZONE_SPELL_TRAP",
                 "EFFECT_SCRIPT_SK_RETURN_TO_DECK", "EFFECT_SCRIPT_SK_REQUIRE", "EFFECT_REQ_HAND_MIN"):
        if want not in text:
            raise SystemExit(f"deck/draw/flip sample did not render {want}")
    flip = next(s for s in SKELETON_TRIGGER_SAMPLES if s["trigger"] == "ON_FLIP")
    rows, _ = build_registry_rows({"scripts": [flip], "effects": []})
    if len(rows) != 1 or rows[0].code != "EFFECT_EVENT_ON_FLIP" or rows[0].condition != "EffectCond_SkelSelfFlipped" \
            or "EFFECT_FLAG_PER_COPY" in rows[0].flags:
        raise SystemExit(f"ON_FLIP registry row is wrong: {[(r.code, r.condition, r.flags) for r in rows]}")
    print(f"deck, draw and flip checks ok ({len(DECK_DRAW_FLIP_REJECTS)} rejections)")


# SK_CHANGE_LP_PER_COUNT, the any-mul LAST_CARD amount and the ATTACKER amount: the three pilot shapes (rendered in memory) and
# their rejections, each with a fragment of the message.
LP_FORMULA_SAMPLES = [
    {"cardId": "DES_KOALA", "trigger": "ON_FLIP",
     "steps": [{"op": "SK_CHANGE_LP_PER_COUNT", "who": "OPP", "count_who": "OPP", "zone": "HAND", "each": -500}]},
    {"cardId": "NEEDLE_BURROWER", "trigger": "ON_BATTLE_DESTROYS",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1, "mul": 500}}]},
    {"cardId": "MAGIC_CYLINDER", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1}},
               {"op": "SK_NEGATE_ATTACK"}]},
]
LP_FORMULA_EXPECTED = [
    "{ EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT, EFFECT_WHO_OPP, EFFECT_ZONE_HAND, EFFECT_WHO_OPP, -500, 0 },",
    "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_LEVEL, -500, 0 },",
    "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_ATTACKER, 0, -1, 0 },",
]

_PER_COUNT_STEP = {"op": "SK_CHANGE_LP_PER_COUNT", "who": "OPP", "count_who": "OPP", "zone": "HAND", "each": -500}
_LP_FORMULA_FLIP = {"cardId": "DES_KOALA", "trigger": "ON_FLIP"}
_LP_FORMULA_ATTACK = {"cardId": "MAGIC_CYLINDER", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK"}
_ATTACKER_AMOUNT = {"from": "ATTACKER", "stat": "ATK", "sign": -1}
_LP_FORMULA_CYLINDER_STEP = {"op": "SK_CHANGE_LP", "who": "OPP", "amount": _ATTACKER_AMOUNT}

LP_FORMULA_REJECTS = [
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "count_who": "EVENT_CONTROLLER"}]},
     "count_who must be SELF, OPP or BOTH"),
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "zone": "DECK"}]}, "zone 'DECK' not allowed"),
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "zone": "MONSTERS_X"}]}, "zone 'MONSTERS_X' not allowed"),
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "who": "BOTH"}]}, "who must be SELF or OPP"),
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "each": 0}]}, "each must be non-zero"),
    ({**_LP_FORMULA_FLIP, "steps": [{k: v for k, v in _PER_COUNT_STEP.items() if k != "each"}]},
     "missing keys ['each']"),
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "amount": -500}]}, "unknown keys ['amount']"),
    ({**_LP_FORMULA_FLIP, "steps": [{**_PER_COUNT_STEP, "target": "EVENT"}]},
     "a step with target EVENT is only valid in an ON_OPP_SUMMON"),
    ({**_LP_FORMULA_FLIP, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                     "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1, "mul": 0}}]},
     "amount mul must be an integer in 1..1000, got 0"),
    ({"cardId": "NEEDLE_BURROWER", "trigger": "ON_BATTLE_DESTROYS",
      "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                 "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1, "mul": 1001}}]},
     "amount mul must be an integer in 1..1000, got 1001"),
    ({**_LP_FORMULA_ATTACK, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {**_ATTACKER_AMOUNT, "mul": 2}}]},
     "amount keys ['mul'] are not allowed"),
    ({**_LP_FORMULA_ATTACK, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {**_ATTACKER_AMOUNT, "stat": "DEF"}}]},
     "an ATTACKER amount stat must be ATK"),
    ({**_LP_FORMULA_ATTACK, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {**_ATTACKER_AMOUNT, "sign": 2}}]},
     "amount sign must be -1 or 1"),
    ({**_LP_FORMULA_ATTACK, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                       "amount": {"from": "ATTACKER", "stat": "ATK"}}]},
     "amount missing keys ['sign']"),
    ({"cardId": "MAGIC_CYLINDER", "kind": "TRAP", "trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN",
      "steps": [_LP_FORMULA_CYLINDER_STEP]}, "an ATTACKER amount is only valid in a TRAP_ON_ATTACK entry"),
    ({"cardId": "NEEDLE_BURROWER", "trigger": "ON_BATTLE_DESTROYS", "steps": [_LP_FORMULA_CYLINDER_STEP]},
     "an ATTACKER amount is only valid in a TRAP_ON_ATTACK entry"),
]


def check_lp_formula() -> None:
    """SK_CHANGE_LP_PER_COUNT and the LP amounts: the pilot shapes render with the expected C arguments, and every rejected
    shape raises with its fragment."""
    text = render_scripts_table(LP_FORMULA_SAMPLES, "in-memory LP formula samples")
    for fragment in LP_FORMULA_EXPECTED:
        if fragment not in text:
            raise SystemExit(f"LP formula sample lacks {fragment!r}")
    for entry, fragment in LP_FORMULA_REJECTS:
        try:
            render_scripts_table([dict(entry)], "in-memory LP formula rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"LP formula rejection {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"LP formula rejection {entry['steps']} was accepted; it must be rejected")
    print(f"LP formula ok ({len(LP_FORMULA_SAMPLES)} samples, {len(LP_FORMULA_REJECTS)} rejections)")


# summon_mode: each value is accepted on ON_SUMMON (and ON_OPP_SUMMON) and rendered as its bit; the other triggers and an
# unknown value are refused. Samples are monsters (MONSTER_EVENT_TRIGGERS need a monster card).
SUMMON_MODE_OK = {mode: bit for mode, bit in SUMMON_MODE_BITS.items()}


def check_summon_mode() -> None:
    """summon_mode: every value renders its bit on ON_SUMMON and ON_OPP_SUMMON; other triggers and unknown values
    raise; a row without the key renders 0."""
    for mode, bit in SUMMON_MODE_OK.items():
        entry = {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": mode,
                 "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]}
        block = _struct_block(render_scripts_table([entry], "in-memory summon_mode sample"), "SUMMONED_SKULL")
        if block[-1] != f"    {bit},":
            raise SystemExit(f"summon_mode {mode} should render {bit}, got {block[-1]!r}")
        opp = dict(entry, trigger="ON_OPP_SUMMON", cardId="KING_TIGER_WANGHU",
                   steps=[{"op": "SK_DESTROY", "target": "EVENT",
                           "filter": {"card_kind": "MONSTER", "atk_max": 1400, "face_up_only": True}}])
        block = _struct_block(render_scripts_table([opp], "in-memory summon_mode ON_OPP_SUMMON sample"),
                              "KING_TIGER_WANGHU")
        if block[-1] != f"    {bit},":
            raise SystemExit(f"summon_mode {mode} on ON_OPP_SUMMON should render {bit}, got {block[-1]!r}")
    plain = _struct_block(render_scripts_table([{"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON",
                                                 "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]}],
                                                "in-memory no summon_mode"), "SUMMONED_SKULL")
    if plain[-1] != "    0,":
        raise SystemExit(f"a row without summon_mode should render 0, got {plain[-1]!r}")
    for trig in ("ON_ANY_SPELL", "ON_DESTROYED", "ACTIVATE"):
        entry = {"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": trig, "summon_mode": "NORMAL",
                 "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
        try:
            render_scripts_table([entry], "in-memory summon_mode rejection")
        except SystemExit as exc:
            if "summon_mode is only for" not in str(exc):
                raise SystemExit(f"summon_mode on {trig}: message {exc} lacks the fragment")
            continue
        raise SystemExit(f"summon_mode on {trig} was accepted; it must be rejected")
    bad = {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "SACRIFICE",
           "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]}
    try:
        render_scripts_table([bad], "in-memory unknown summon_mode")
    except SystemExit as exc:
        if "summon_mode must be one of" not in str(exc):
            raise SystemExit(f"unknown summon_mode: message {exc} lacks the fragment")
    else:
        raise SystemExit("unknown summon_mode was accepted; it must be rejected")
    print(f"summon_mode ok ({len(SUMMON_MODE_OK)} values)")


# "tributes" / "tributed_filter" (ON_SUMMON with summon_mode TRIBUTE): the samples render the count in 0xC0 of summonMode
# (TRIBUTE 0x02 + count << 6: 66, 130, 194) and a non-zero eventFilter; every bad shape is refused with its fragment.
TRIBUTE_INFO_STEP = [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]
TRIBUTE_INFO_FILTER = {"card_kind": "MONSTER", "name_contains": "Lightsworn"}
TRIBUTE_INFO_SAMPLES = [
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": 1,
      "steps": TRIBUTE_INFO_STEP}, 66),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": 2,
      "steps": TRIBUTE_INFO_STEP}, 130),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": 3,
      "steps": TRIBUTE_INFO_STEP}, 194),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE",
      "tributed_filter": TRIBUTE_INFO_FILTER, "steps": TRIBUTE_INFO_STEP}, 2),
]
TRIBUTE_INFO_REJECTS = [
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "tributes": 3, "steps": TRIBUTE_INFO_STEP},
     "tributes and tributed_filter needs summon_mode TRIBUTE"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "NORMAL", "tributes": 3,
      "steps": TRIBUTE_INFO_STEP}, "tributes and tributed_filter needs summon_mode TRIBUTE"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "SPECIAL",
      "tributed_filter": TRIBUTE_INFO_FILTER, "steps": TRIBUTE_INFO_STEP},
     "tributes and tributed_filter needs summon_mode TRIBUTE"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": 0,
      "steps": TRIBUTE_INFO_STEP}, "tributes must be 1, 2 or 3"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": 4,
      "steps": TRIBUTE_INFO_STEP}, "tributes must be 1, 2 or 3"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": True,
      "steps": TRIBUTE_INFO_STEP}, "tributes must be 1, 2 or 3"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes": "2",
      "steps": TRIBUTE_INFO_STEP}, "tributes must be 1, 2 or 3"),
    ({"cardId": "KING_TIGER_WANGHU", "trigger": "ON_OPP_SUMMON", "summon_mode": "TRIBUTE", "tributes": 2,
      "steps": [{"op": "SK_DESTROY", "target": "EVENT", "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
     "tributes and tributed_filter are only for ON_SUMMON"),
    ({"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "summon_mode": "TRIBUTE",
      "tributed_filter": TRIBUTE_INFO_FILTER, "steps": TRIBUTE_INFO_STEP},
     "tributes and tributed_filter are only for ON_SUMMON"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE",
      "tributed_filter": {"card_kind": "MONSTER", "face_up_only": True}, "steps": TRIBUTE_INFO_STEP},
     "tributed_filter takes card-data keys only"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE",
      "tributed_filter": {"mentions": "Dark Magician"}, "steps": TRIBUTE_INFO_STEP},
     "tributed_filter takes card-data keys only"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE",
      "tributed_filter": {"any_of": [{"card_kind": "SPELL"}, {"card_kind": "TRAP"}]}, "steps": TRIBUTE_INFO_STEP},
     "tributed_filter takes card-data keys only"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE",
      "tributed_filter": {}, "steps": TRIBUTE_INFO_STEP}, "tributed_filter must name at least one card-data key"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE",
      "tributed_filter": ["MONSTER"], "steps": TRIBUTE_INFO_STEP}, "tributed_filter must be a filter object"),
]


# PG13 (Molten Zombie, Precious Cards From Beyond, Man-Thro' Tro', Reload, Double Summon): the samples render the new encodings
# (summon_from bits, tributes_min, the exclude_token filter flag, the PRIOR and "all" forms, SK_EXTRA_NORMAL_SUMMON), and every
# rejected shape raises with its fragment.
PG13_SAMPLES = [
    # (entry, summonMode the row must render, or None to skip)
    ({"cardId": "MOLTEN_ZOMBIE", "trigger": "ON_SUMMON", "summon_mode": "SPECIAL", "summon_from": "GRAVEYARD",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, 0x04 | 0x80),
    ({"cardId": "MOLTEN_ZOMBIE", "trigger": "ON_SUMMON", "summon_mode": "SPECIAL", "summon_from": "HAND",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, 0x04 | 0x20),
    ({"cardId": "MOLTEN_ZOMBIE", "trigger": "ON_SUMMON", "summon_mode": "SPECIAL", "summon_from": "DECK",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, 0x04 | 0x40),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON", "summon_mode": "TRIBUTE",
      "tributes_min": 2, "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
     0x02 | (2 << 6)),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON",
      "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]}, 0),
]
PG13_REJECTS = [
    ({"cardId": "MOLTEN_ZOMBIE", "trigger": "ON_SUMMON", "summon_from": "GRAVEYARD",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "summon_from needs summon_mode SPECIAL"),
    ({"cardId": "MOLTEN_ZOMBIE", "trigger": "ON_SUMMON", "summon_mode": "NORMAL", "summon_from": "GRAVEYARD",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "summon_from needs summon_mode SPECIAL"),
    ({"cardId": "KING_TIGER_WANGHU", "trigger": "ON_OPP_SUMMON", "summon_mode": "SPECIAL", "summon_from": "HAND",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "summon_from is only for ON_SUMMON"),
    ({"cardId": "MOLTEN_ZOMBIE", "trigger": "ON_SUMMON", "summon_mode": "SPECIAL", "summon_from": "FIELD",
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "summon_from must be one of"),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON", "summon_mode": "TRIBUTE",
      "tributes_min": 2, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
     "is for a face-up Spell or Trap"),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "MONSTER_ONLY", "trigger": "ON_MY_SUMMON", "summon_mode": "TRIBUTE",
      "tributes_min": 2, "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
     "takes kind"),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON", "summon_mode": "NORMAL",
      "tributes_min": 2, "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
     "tributes_min needs summon_mode TRIBUTE"),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON", "summon_mode": "TRIBUTE",
      "tributes_min": 4, "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
     "tributes_min must be 1, 2 or 3"),
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "tributes_min": 2,
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]}, "tributes_min is only for"),
    ({"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": "ON_MY_SUMMON", "summon_mode": "TRIBUTE",
      "tributes_min": 2, "tributes": 2, "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 2}]},
     "tributes and tributed_filter are only for ON_SUMMON"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": False,
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": "PRIOR"}]}, "needs a card-acting step before it"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "all": True}, {"op": "SK_DRAW", "who": "SELF", "count": "PRIOR",
                                                                             "to_hand_size": 3}]},
     "needs exactly one of count and to_hand_size"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TRIBUTE", "count": "PRIOR"}]}, "count must be an integer"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "count": "ALL"}]}, "count ALL is not valid for SK_RETURN_TO_DECK"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "all": True, "count": 1}]}, "all and count are exclusive"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "all": False}]}, "all must be true"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF"}]}, "missing keys ['count']"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "all": True, "pick": True, "picker": "SELF"}]},
     "all and pick are exclusive"),
    ({"cardId": "DOUBLE_SUMMON", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_EXTRA_NORMAL_SUMMON", "who": "SELF"}]}, "unknown keys ['who']"),
    ({"cardId": "MAN_THRO_TRO", "trigger": "IGNITION", "opt": False,
      "steps": [{"op": "SK_TRIBUTE", "count": 1, "pick": True,
                 "filter": {"card_kind": "MONSTER", "color": "NORMAL", "exclude_token": "yes"}}]},
     "exclude_token must be true or false"),
]
PG13_RENDER_SAMPLES = [
    # (entry, text the rendered table must hold)
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "all": True}, {"op": "SK_DRAW", "who": "SELF", "count": "PRIOR"}]},
     "EFFECT_COUNT_PRIOR"),
    ({"cardId": "RELOAD", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "all": True}]}, "EFFECT_COUNT_ALL"),
    ({"cardId": "DOUBLE_SUMMON", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_EXTRA_NORMAL_SUMMON"}]}, "EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON"),
    ({"cardId": "MAN_THRO_TRO", "trigger": "IGNITION", "opt": False,
      "steps": [{"op": "SK_TRIBUTE", "count": 1, "pick": True,
                 "filter": {"card_kind": "MONSTER", "color": "NORMAL", "exclude_token": True}}]},
     "EFFECT_FILTER_EXCLUDE_TOKEN"),
]


def check_pg13_small_blocks() -> None:
    """PG13: the summon_from, tributes_min, exclude_token, PRIOR / all and SK_EXTRA_NORMAL_SUMMON samples render; every rejected
    shape raises with its fragment."""
    for entry, mode in PG13_SAMPLES:
        block = _struct_block(render_scripts_table([entry], "in-memory PG13 sample"), entry["cardId"])
        if block[-1] != f"    {mode},":
            raise SystemExit(f"PG13 {entry['cardId']} {entry['trigger']} should render summonMode {mode}, got {block[-1]!r}")
    for entry, fragment in PG13_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG13 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG13 {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG13 {entry} was accepted; it must be rejected")
    for entry, text in PG13_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG13 render")
        if text not in rendered:
            raise SystemExit(f"PG13 {entry['cardId']} should render {text}")
    print(f"PG13 small blocks ok ({len(PG13_SAMPLES)} samples, {len(PG13_REJECTS)} rejections, "
          f"{len(PG13_RENDER_SAMPLES)} renders)")


# PG18 (Negate Attack, Final Countdown, Salvage, Watapon, Inferno Fire Blast): (entry, text the rendered table must hold).
PG18_RENDER_SAMPLES = [
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_NEGATE_ATTACK"}, {"op": "SK_END_BATTLE_PHASE"}]}, "EFFECT_SCRIPT_SK_END_BATTLE_PHASE"),
    ({"cardId": "FINAL_COUNTDOWN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_REQUIRE", "lp_min": 2000, "cost": True}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -2000, "cost": True},
                {"op": "SK_WIN_COUNTDOWN", "turns": 20}]}, "EFFECT_SCRIPT_SK_WIN_COUNTDOWN"),
    ({"cardId": "SALVAGE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ADD_FROM_GY", "count": 2, "pick": True, "exact": True,
                 "filter": {"card_kind": "MONSTER", "attribute": "AQUA", "atk_max": 1500}}]}, "EFFECT_STEP_EXACT"),
    ({"cardId": "WATAPON", "trigger": "ON_ADDED_TO_HAND_FROM_DECK", "optional": True,
      "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_id": "WATAPON"}}]},
     "EFFECT_SCRIPT_SK_SPECIAL_SUMMON"),
    ({"cardId": "INFERNO_FIRE_BLAST", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_BIND", "who": "SELF", "pick": True, "filter": {"card_id": "RED_EYES_B_DRAGON", "face_up_only": True},
                 "rules": ["CANNOT_ATTACK"], "until": "END_OF_TURN"},
                {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1}}]},
     "EFFECT_LP_LAST_CARD"),
]
# PG18 rejections: (entry, fragment of the SystemExit message).
PG18_REJECTS = [
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_WIN_COUNTDOWN", "turns": 20}]}, "SK_WIN_COUNTDOWN is only valid in an ACTIVATE SPELL entry"),
    ({"cardId": "FINAL_COUNTDOWN", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_WIN_COUNTDOWN", "turns": 0}]}, "turns must be an integer in 1..255"),
    ({"cardId": "SALVAGE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ADD_FROM_GY", "count": 6, "pick": True, "filter": {"card_kind": "MONSTER"}}]},
     "pick needs count 1..5"),
    ({"cardId": "SALVAGE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ADD_FROM_GY", "count": 2, "exact": True, "who": "OPP", "filter": {"card_kind": "MONSTER"}}]},
     "unknown keys ['who']"),
    ({"cardId": "WATAPON", "trigger": "ON_ADDED_TO_HAND_FROM_DECK", "optional": False,
      "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_id": "WATAPON"}}]},
     "optional must be true"),
]


def check_pg18_small_blocks() -> None:
    """PG18: the Negate Attack, Final Countdown, Salvage, Watapon and Inferno samples render; every rejected shape raises."""
    for entry, text in PG18_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG18 render")
        if text not in rendered:
            raise SystemExit(f"PG18 {entry['cardId']} should render {text}")
    # The Watapon row is a registry row: the event code and the guard (the registry names the guard, not the table).
    watapon = next(e for e, _ in PG18_RENDER_SAMPLES if e["cardId"] == "WATAPON")
    rows, _ = build_registry_rows({"scripts": [watapon], "effects": []})
    if [r.code for r in rows] != ["EFFECT_EVENT_ON_ADDED_FROM_DECK"]:
        raise SystemExit(f"PG18 WATAPON should register one ON_ADDED_FROM_DECK row, got {[r.code for r in rows]}")
    for entry, fragment in PG18_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG18 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG18 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG18 {entry['cardId']} was accepted; it must be rejected")
    print(f"PG18 small blocks ok ({len(PG18_RENDER_SAMPLES)} renders, {len(PG18_REJECTS)} rejections)")


# PG20 (Card Destruction, Royal Tribute, Dust Tornado, Exchange, Painful Choice): the renders and rejections of the hand and
# Deck blocks. Each render is a shape the card's manifest entry uses (the same entries, here in memory).
PG20_RENDER_SAMPLES = [
    ({"cardId": "CARD_DESTRUCTION", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "BOTH", "all": True}, {"op": "SK_DRAW", "who": "BOTH", "count": "PRIOR"}]},
     "EFFECT_COUNT_PRIOR"),
    ({"cardId": "ROYAL_TRIBUTE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_REQUIRE", "who": "SELF", "card_on_field": "NECROVALLEY"},
                {"op": "SK_DISCARD", "who": "BOTH", "all": True, "filter": {"card_kind": "MONSTER"}}]},
     "EFFECT_COUNT_ALL"),
    ({"cardId": "DUST_TORNADO", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "SPELL_TRAP", "count": 1, "pick": True},
                {"op": "SK_SET_FROM_HAND", "filter": {"card_kind": "SPELL_OR_TRAP"}}]},
     "EFFECT_SCRIPT_SK_SET_FROM_HAND"),
    ({"cardId": "EXCHANGE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [{"op": "SK_HAND_EXCHANGE"}]},
     "EFFECT_SCRIPT_SK_HAND_EXCHANGE"),
    ({"cardId": "PAINFUL_CHOICE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DECK_SELECT_OPP_PICK", "count": 5}]}, "EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK"),
]
# PG20 rejections: (entry, fragment of the SystemExit message).
PG20_REJECTS = [
    ({"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
      "steps": [{"op": "SK_HAND_EXCHANGE"}]}, "SK_HAND_EXCHANGE is only valid in an ACTIVATE entry"),
    ({"cardId": "CARD_DESTRUCTION", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "BOTH", "all": True, "count": 1}]}, "all and count are exclusive"),
    ({"cardId": "CARD_DESTRUCTION", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "filter": {"card_kind": "MONSTER"}}]},
     "filter needs \"all\": true"),
    ({"cardId": "CARD_DESTRUCTION", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "BOTH", "all": True, "pick": True}]}, "all and pick are exclusive"),
    ({"cardId": "PAINFUL_CHOICE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DECK_SELECT_OPP_PICK", "count": 4}]}, "count must be 5"),
    ({"cardId": "DUST_TORNADO", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_SET_FROM_HAND"}]}, "missing keys ['filter']"),
    ({"cardId": "EXCHANGE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_HAND_EXCHANGE", "who": "OPP"}]}, "unknown keys ['who']"),
]


def check_pg20_hand_blocks() -> None:
    """PG20: the Card Destruction, Royal Tribute, Dust Tornado, Exchange and Painful Choice shapes render; every rejected shape
    raises with its fragment."""
    for entry, text in PG20_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG20 render")
        if text not in rendered:
            raise SystemExit(f"PG20 {entry['cardId']} should render {text}")
    for entry, fragment in PG20_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG20 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG20 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG20 {entry['cardId']} was accepted; it must be rejected")
    print(f"PG20 hand blocks ok ({len(PG20_RENDER_SAMPLES)} renders, {len(PG20_REJECTS)} rejections)")


def check_tributed_info() -> None:
    """ON_SUMMON "tributes" / "tributed_filter": the samples render their summonMode count and eventFilter, a row with
    neither key renders the old values, and every rejected shape raises with its fragment."""
    for entry, fragment in TRIBUTE_INFO_REJECTS:
        try:
            render_scripts_table([entry], "in-memory tributes rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"tributes {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"tributes {entry} was accepted; it must be rejected")
    for entry, mode in TRIBUTE_INFO_SAMPLES:
        block = _struct_block(render_scripts_table([entry], "in-memory tributes sample"), "SUMMONED_SKULL")
        if block[-1] != f"    {mode},":
            raise SystemExit(f"tributes sample should render summonMode {mode}, got {block[-1]!r}")
        if "tributed_filter" in entry:
            if block[-3] == "    0,":
                raise SystemExit("tributed_filter should render a non-zero eventFilter")
        elif block[-3] != "    0,":
            raise SystemExit(f"a tributes sample without tributed_filter should render eventFilter 0, got {block[-3]!r}")
    plain = _struct_block(render_scripts_table([{"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON",
                                                 "summon_mode": "TRIBUTE",
                                                 "steps": TRIBUTE_INFO_STEP}], "in-memory TRIBUTE only"),
                          "SUMMONED_SKULL")
    if plain[-1] != "    2," or plain[-3] != "    0,":
        raise SystemExit(f"summon_mode TRIBUTE alone should render 2 and eventFilter 0, got {plain[-3:]!r}")
    print(f"ON_SUMMON tributes ok ({len(TRIBUTE_INFO_SAMPLES)} samples, {len(TRIBUTE_INFO_REJECTS)} rejections)")


# ON_SENT_TO_GY (the card's own send): from / cause narrow the send; a bad value, a from or cause on another trigger, and a
# destroy trigger on the same card are refused. The row is one EFFECT_EVENT_ON_SENT_TO_GY row, not per copy.
SENT_TO_GY_STEP = [{"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "BLUE_EYES_WHITE_DRAGON"}}]
SENT_TO_GY_REJECTS = [
    ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "from": "HAND", "steps": SENT_TO_GY_STEP},
     "from / cause are only for ON_SENT_TO_GY"),
    ({"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "from": "GRAVEYARD", "steps": SENT_TO_GY_STEP},
     "from must be one of"),
    ({"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "cause": "SACRIFICE", "steps": SENT_TO_GY_STEP},
     "cause must be one of"),
    ({"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "from": [], "steps": SENT_TO_GY_STEP},
     "from must be a name or a non-empty list"),
    ({"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "summon_mode": "NORMAL", "steps": SENT_TO_GY_STEP},
     "summon_mode is only for"),
]


def check_sent_to_gy_self() -> None:
    """ON_SENT_TO_GY: from / cause render their bits in summonMode (from 0x01 FIELD, 0x02 HAND, 0x04 DECK; cause 0x10 BATTLE,
    0x20 EFFECT); a row without them renders 0; the rejects raise; one row per card, not per copy; a destroy trigger on the
    same card is refused."""
    entry = {"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "from": ["FIELD", "HAND"],
             "cause": "EFFECT", "steps": SENT_TO_GY_STEP}
    block = _struct_block(render_scripts_table([entry], "in-memory ON_SENT_TO_GY sample"), "THE_WHITE_STONE_OF_LEGEND")
    if block[-1].strip() != "35,":
        raise SystemExit(f"ON_SENT_TO_GY from FIELD|HAND cause EFFECT should render 35, got {block[-1]!r}")
    plain = dict(entry)
    del plain["from"], plain["cause"]
    block = _struct_block(render_scripts_table([plain], "in-memory ON_SENT_TO_GY any"), "THE_WHITE_STONE_OF_LEGEND")
    if block[-1].strip() != "0,":
        raise SystemExit(f"ON_SENT_TO_GY with no from / cause should render 0, got {block[-1]!r}")
    deck = dict(entry, **{"from": "DECK", "cause": ["BATTLE", "EFFECT"]})
    block = _struct_block(render_scripts_table([deck], "in-memory ON_SENT_TO_GY deck"), "THE_WHITE_STONE_OF_LEGEND")
    if block[-1].strip() != "52,":
        raise SystemExit(f"ON_SENT_TO_GY from DECK cause BATTLE|EFFECT should render 52, got {block[-1]!r}")
    rows, _ = build_registry_rows({"scripts": [entry], "effects": []})
    if len(rows) != 1 or rows[0].code != "EFFECT_EVENT_ON_SENT_TO_GY" or "EFFECT_FLAG_PER_COPY" in rows[0].flags:
        raise SystemExit(f"ON_SENT_TO_GY registry row is wrong: {[(r.code, r.flags) for r in rows]}")
    for bad, fragment in SENT_TO_GY_REJECTS:
        try:
            render_scripts_table([bad], "in-memory ON_SENT_TO_GY rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"ON_SENT_TO_GY {bad}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"ON_SENT_TO_GY {bad} was accepted; it must be rejected")
    both = [{"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_DESTROYED", "steps": SENT_TO_GY_STEP}, entry]
    try:
        render_scripts_table(both, "in-memory ON_SENT_TO_GY with ON_DESTROYED")
    except SystemExit as exc:
        if "ON_SENT_TO_GY and a destroy trigger" not in str(exc):
            raise SystemExit(f"ON_SENT_TO_GY + ON_DESTROYED: message {exc} lacks the fragment")
    else:
        raise SystemExit("ON_SENT_TO_GY with ON_DESTROYED on one card was accepted; it must be rejected")
    print(f"sent to GY ok ({len(SENT_TO_GY_REJECTS)} rejects)")


# PG21 (Graceful Dice, Dice Jar, Ectoplasmer, Sasuke Samurai #2, Andro Sphinx): the dice ops and the DIE amount, the turn-player
# End Phase row, SK_TIMED_LOCK and the battle-position row. Each render is a shape the manifest uses (the same entries, in memory).
PG21_RENDER_SAMPLES = [
    ({"cardId": "GRACEFUL_DICE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ROLL_DIE"}, {"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": {"from": "DIE", "mul": 100},
                                        "mode": "UNTIL_EOT", "who": "SELF", "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
     "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_SELF, EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_UNTIL_EOT, EFFECT_STAT_DELTA_AMOUNT_DIE, 100,"),
    ({"cardId": "DICE_JAR", "trigger": "ON_FLIP", "steps": [{"op": "SK_DICE_DUEL"}]},
     "{ EFFECT_SCRIPT_SK_DICE_DUEL, 0, 0, 0, 0, 0 }"),
    ({"cardId": "ECTOPLASMER", "kind": "SPELL", "trigger": "ON_END_PHASE", "turn": "BOTH",
      "steps": [{"op": "SK_TRIBUTE", "who": "TURN_PLAYER", "filter": {"card_kind": "MONSTER", "face_up_only": True}, "pick": True},
                {"op": "SK_CHANGE_LP", "who": "OPP_OF_TURN_PLAYER", "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1, "div": 2}}]},
     "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_TURN_PLAYER, EFFECT_STEP_PICK, 1, 0, "),
    ({"cardId": "SASUKE_SAMURAI_2", "trigger": "IGNITION", "opt": True,
      "steps": [{"op": "SK_REQUIRE", "lp_min": 800}, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -800},
                {"op": "SK_TIMED_LOCK", "rules": ["NO_SPELLS", "NO_TRAPS"], "until": "END_PHASE"}]},
     "{ EFFECT_SCRIPT_SK_TIMED_LOCK, 0, 0, 0, "),
    # The DIE amount on SK_CHANGE_LP (no manifest card uses it yet; the shape is checked here).
    ({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_ROLL_DIE"}, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "DIE", "mul": 100, "sign": -1}}]},
     "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_DIE, 0, -100, 0 },"),
    ({"cardId": "ANDRO_SPHINX", "trigger": "ON_BATTLE_DESTROYS", "battle_position": "DEFENSE",
      "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1, "div": 2}}]},
     "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_ATK | EFFECT_LAST_DIV_2, -1, 0 }"),
]


def _pg21_entry(**over) -> dict:
    """A rejection sample: a Spell ACTIVATE with the steps given (over replaces keys; kind None drops the key)."""
    entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": []}
    entry.update(over)
    if entry.get("kind") is None:
        entry.pop("kind", None)
    return entry


PG21_REJECTS = [
    (_pg21_entry(steps=[{"op": "SK_TRIBUTE", "who": "TURN_PLAYER"}]), "needs an ON_END_PHASE entry with turn BOTH"),
    (_pg21_entry(steps=[{"op": "SK_CHANGE_LP", "who": "OPP_OF_TURN_PLAYER", "amount": -500}]),
     "needs an ON_END_PHASE entry with turn BOTH"),
    (_pg21_entry(steps=[{"op": "SK_TRIBUTE", "who": "SELF"}]), "unknown keys ['who']"),
    (_pg21_entry(trigger="ON_END_PHASE", turn="ANY", steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "turn BOTH is only for trigger ON_END_PHASE"),
    (_pg21_entry(trigger="ON_STANDBY", turn="BOTH", steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "turn BOTH is only for trigger ON_END_PHASE"),
    (_pg21_entry(kind="PERMANENT", trigger="ON_END_PHASE", turn="BOTH", steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "turn BOTH needs kind SPELL or TRAP"),
    (_pg21_entry(cardId="DES_KOALA", kind=None, trigger="ON_BATTLE_DESTROYS", battle_position="ATTACK",
                 steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "battle_position DEFENSE is only for trigger ON_BATTLE_DESTROYS"),
    (_pg21_entry(cardId="DES_KOALA", kind=None, trigger="ON_END_PHASE", battle_position="DEFENSE",
                 steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "battle_position DEFENSE is only for trigger ON_BATTLE_DESTROYS"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE", "who": "SELF"}]), "the op takes none"),
    (_pg21_entry(steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "DIE", "mul": 100}, "mode": "UNTIL_EOT"}]),
     "amount DIE needs an SK_ROLL_DIE step before it"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE"}, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "DIE", "mul": 0}}]),
     "amount mul must be an integer in 1..100"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE"}, {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "DIE", "mul": 101},
                                              "mode": "UNTIL_EOT"}]),
     "amount mul must be an integer in 1..100"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE"}, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "DIE", "mul": 5, "div": 2}}]),
     "amount keys"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE"}, {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "DIE", "mul": 100},
                                              "mode": "UNTIL_EOT", "per": {"who": "SELF", "zone": "MONSTERS"}}]),
     "amount DIE takes no per"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE"}, {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "DIE", "mul": 100},
                                              "mode": "UNTIL_EOT", "per_level": True}]),
     "amount DIE takes no per"),
    (_pg21_entry(steps=[{"op": "SK_ROLL_DIE"}, {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "DIE", "mul": 100},
                                              "mode": "SCAN"}]),
     "amount DIE is not for mode SCAN"),
    (_pg21_entry(cardId="DES_KOALA", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_TIMED_LOCK", "rules": ["NO_SPELLS"], "until": "END_PHASE"}]),
     "SK_TIMED_LOCK is only for an ACTIVATE or IGNITION entry"),
    (_pg21_entry(steps=[{"op": "SK_TIMED_LOCK", "rules": ["NO_SPELLS"], "until": "ANY"}]), "until must be END_PHASE"),
    (_pg21_entry(steps=[{"op": "SK_TIMED_LOCK", "rules": ["NO_ATTACK"], "until": "END_PHASE"}]), "is not a timed lock"),
    (_pg21_entry(steps=[{"op": "SK_TIMED_LOCK", "rules": ["NO_SPELLS", "NO_SPELLS"], "until": "END_PHASE"}]), "has a repeat"),
    (_pg21_entry(steps=[{"op": "SK_TIMED_LOCK", "until": "END_PHASE"}]), "missing keys"),
    (_pg21_entry(steps=[{"op": "SK_DICE_DUEL", "who": "SELF"}]), "the op takes none"),
]


# PG25 (Magical Merchant, Monster Gate, Insect Imitation, Tribute Doll, Jowls of Dark Demise): the renders the new ops and keys
# produce, and the rejections. The five cards' own entries are in tools/effect_scripts_manifest.json.
PG25_RENDER_SAMPLES = [
    ({"cardId": "MAGICAL_MERCHANT", "trigger": "ON_FLIP",
      "steps": [{"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "SPELL_OR_TRAP"}, "dest": "HAND"}]},
     "{ EFFECT_SCRIPT_SK_EXCAVATE_UNTIL, EFFECT_WHO_SELF, EFFECT_EXCAVATE_HAND, 0, 0, "),
    ({"cardId": "MONSTER_GATE", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TRIBUTE", "pick": True},
                {"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "MONSTER", "normal_summonable": True}, "dest": "SUMMON"}]},
     "{ EFFECT_SCRIPT_SK_EXCAVATE_UNTIL, EFFECT_WHO_SELF, EFFECT_EXCAVATE_SUMMON, 0, 0, "),
    ({"cardId": "INSECT_IMITATION", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TRIBUTE", "pick": True,
                 "filter": {"card_kind": "MONSTER", "deck_level_rel": {"card_kind": "MONSTER", "type": "INSECT", "level_rel_last": 1}}},
                {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                 "filter": {"card_kind": "MONSTER", "type": "INSECT", "level_rel_last": 1}}]},
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_DECK, 1, EFFECT_WHO_SELF, "),
    ({"cardId": "TRIBUTE_DOLL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TRIBUTE", "pick": True, "filter": {"card_kind": "MONSTER"}},
                {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "pick": True,
                 "filter": {"card_kind": "MONSTER", "level_min": 7, "level_max": 7, "normal_summonable": True}},
                {"op": "SK_BIND", "target": "LAST_CARD", "rules": ["CANNOT_ATTACK"], "until": "END_OF_TURN"}]},
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_HAND | EFFECT_STEP_PICK), 1, EFFECT_WHO_SELF, "),
    ({"cardId": "JOWLS_OF_DARK_DEMISE", "trigger": "ON_FLIP",
      "steps": [{"op": "SK_TAKE_CONTROL", "pick": True, "until": "END_OF_TURN", "direct_attack": True}]},
     "{ EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, EFFECT_STEP_PICK, 1, EFFECT_TAKE_END_OF_TURN | EFFECT_TAKE_DIRECT_ATTACK, 0 }"),
]


def _pg25_entry(**over) -> dict:
    """A rejection sample: a Spell ACTIVATE with the steps given (over replaces keys; kind None drops the key)."""
    entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "steps": []}
    entry.update(over)
    if entry.get("kind") is None:
        entry.pop("kind", None)
    if entry.get("steps", 0) is None:  # GB2: steps=None drops the key (a RULE entry carries none)
        entry.pop("steps")
    return entry


# INF17 (Ace of Sword): SK_SELECT (pick one face-up monster, recorded as LAST CARD, no action) then the coin and the final-ATK LP steps.
# The sample only has to render the op (the self-check looks for every EFFECT_SCRIPT_SK_ enumerator in the rendered text).
SELECT_SAMPLES = [
    (_pg25_entry(cardId="ACE_OF_SWORD", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_SELECT", "who": "BOTH", "pick": True, "filter": {"card_kind": "MONSTER"}},
                        {"op": "SK_COIN", "heads": 1, "tails": 1},
                        {"op": "SK_CHANGE_LP", "who": "OPP",
                         "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1, "final": True}},
                        {"op": "SK_CHANGE_LP", "who": "SELF",
                         "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1, "final": True}}]),
     "EFFECT_SCRIPT_SK_SELECT"),
]

PG25_REJECTS = [
    (_pg25_entry(steps=[{"op": "SK_EXCAVATE_UNTIL", "who": "OPP", "filter": {"card_kind": "MONSTER"}, "dest": "HAND"}]),
     "who 'OPP' is not SELF"),
    (_pg25_entry(steps=[{"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "MONSTER"}, "dest": "DECK"}]),
     "dest 'DECK' is not HAND, SUMMON or SUMMON_UNLESS_DECLARED"),
    (_pg25_entry(steps=[{"op": "SK_EXCAVATE_UNTIL", "dest": "HAND"}]), "missing keys ['filter']"),
    (_pg25_entry(steps=[{"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "MONSTER"}, "dest": "HAND", "count": 2}]),
     "unknown keys ['count']"),
    (_pg25_entry(steps=[{"op": "SK_TAKE_CONTROL", "direct_attack": True}]), "direct_attack needs until END_OF_TURN"),
    (_pg25_entry(steps=[{"op": "SK_TAKE_CONTROL", "until": "END_OF_TURN", "direct_attack": "yes"}]),
     "direct_attack must be true"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER"}}]), "BANISHED takes no pick"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 2, "pick": True,
                         "filter": {"card_kind": "MONSTER"}}]), "pick needs from HAND, GRAVEYARD or DECK and count 1"),
    (_pg25_entry(steps=[{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "level_rel_last": 1}}]),
     "level_rel_last is only for SK_SPECIAL_SUMMON from DECK"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                         "filter": {"card_kind": "MONSTER", "deck_level_rel": {"card_kind": "MONSTER", "level_rel_last": 1}}}]),
     "deck_level_rel is only for SK_TRIBUTE"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                         "filter": {"card_kind": "MONSTER", "level_rel_last": 1}}]),
     "a level_rel_last summon needs the SK_TRIBUTE right before it"),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE"}, {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                         "filter": {"card_kind": "MONSTER", "level_rel_last": 13}}]),
     "level_rel_last must be an integer from -12 to 12"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1,
                         "filter": {"card_kind": "MONSTER", "normal_summonable": False}}]),
     "normal_summonable must be true"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1,
                         "filter": {"card_kind": "SPELL", "normal_summonable": True}}]),
     "normal_summonable needs card_kind MONSTER"),
    (_pg25_entry(steps=[{"op": "SK_BIND", "target": "LAST_CARD", "rules": ["CANNOT_ATTACK"], "until": "END_OF_TURN"}]),
     "SK_BIND target LAST_CARD needs an SK_SPECIAL_SUMMON before it"),
    (_pg25_entry(stays_on_field=True, steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_kind": "MONSTER"}},
                        {"op": "SK_BIND", "target": "LAST_CARD", "rules": ["CANNOT_ATTACK"]}]),
     "with target LAST_CARD until must be END_OF_TURN"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_kind": "MONSTER"}},
                        {"op": "SK_BIND", "target": "LAST_CARD", "rules": ["CANNOT_ATTACK"], "until": "END_OF_TURN",
                         "who": "SELF"}]),
     "with target LAST_CARD only rules, until and binder"),
]


def check_pg25_excavate_control() -> None:
    """PG25: the excavate, LAST CARD tribute, level-relative, normal-summonable, pick and direct-attack shapes render; every rejected
    shape raises with its fragment."""
    for entry, text in PG25_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG25 render")
        if text not in rendered:
            raise SystemExit(f"PG25 {entry['cardId']} should render {text}")
    for entry, fragment in PG25_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG25 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG25 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG25 {entry['steps']} was accepted; it must be rejected")
    print(f"PG25 excavate and control ok ({len(PG25_RENDER_SAMPLES)} renders, {len(PG25_REJECTS)} rejections)")


# PG26 (Card of Sanctity, Monster Recovery, Mystik Wok, Self-Destruct Button, Ultimate Offering): the shapes they use and their
# rejections. The fragments are the rendered C rows (EFFECT_SCRIPT_SK_*) and the messages.
PG26_RENDER_SAMPLES = [
    (_pg25_entry(steps=[{"op": "SK_BANISH", "who": "SELF", "zone": "HAND", "count": "ALL"}]),
     "{ EFFECT_SCRIPT_SK_BANISH, EFFECT_WHO_SELF, EFFECT_ZONE_HAND, EFFECT_COUNT_ALL, 0, "),
    (_pg25_entry(steps=[{"op": "SK_SET_LP", "who": "BOTH", "amount": 0}]),
     "{ EFFECT_SCRIPT_SK_SET_LP, EFFECT_WHO_BOTH, 0, 0, 0, "),
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "lp_behind_by": 7000}]),
     "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_LP_BEHIND_BY, 0, 7000, "),
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "hand_no_opp_owned": True}]),
     "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_HAND_NO_OPP_OWNED, 0, 0, "),
    (_pg25_entry(steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "MONSTERS", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER", "owned_by_self": True}}]),
     "{ EFFECT_SCRIPT_SK_RETURN_TO_DECK, EFFECT_WHO_SELF, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, "),
    (_pg25_entry(steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "HAND", "all": True}]),
     "{ EFFECT_SCRIPT_SK_RETURN_TO_DECK, EFFECT_WHO_SELF, EFFECT_ZONE_HAND, EFFECT_COUNT_ALL, "),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE", "count": 1, "pick": True, "filter": {"card_kind": "MONSTER"}, "note_last": True}]),
     "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK | EFFECT_TRIBUTE_NOTE_LAST, 1, "),
    (_pg25_entry(steps=[{"op": "SK_CHANGE_LP", "who": "SELF", "amount": {"from": "LAST_CARD", "stat": "CHOOSE_ATK_DEF", "sign": 1}}]),
     "EFFECT_LP_LAST_CARD, EFFECT_LAST_CHOOSE_ATK_DEF, 1"),
    (_pg25_entry(cardId="DUST_TORNADO", kind="TRAP", steps=[{"op": "SK_REQUIRE", "lp_behind_by": 7000}, {"op": "SK_SET_LP", "who": "BOTH", "amount": 0}]),
     "{ EFFECT_SCRIPT_SK_SET_LP, EFFECT_WHO_BOTH, 0, 0, 0, "),
]
PG26_REJECTS = [
    (_pg25_entry(steps=[{"op": "SK_SET_LP", "who": "BOTH", "amount": 1}]), "amount must be 0"),
    (_pg25_entry(steps=[{"op": "SK_SET_LP", "who": "BOTH", "amount": 0, "count": 1}]), "unknown keys"),
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "lp_behind_by": 0}]), "lp_behind_by"),
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "hand_no_opp_owned": False}]), "hand_no_opp_owned must be true"),
    (_pg25_entry(steps=[{"op": "SK_BANISH", "who": "SELF", "zone": "HAND", "count": 1, "pick": True}]),
     "pick is not allowed for zone HAND"),
    (_pg25_entry(steps=[{"op": "SK_RETURN_TO_DECK", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True}]),
     "a MONSTERS pick needs who SELF"),
    (_pg25_entry(steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "MONSTERS", "all": True}]),
     "all is for the hand"),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE", "count": 1, "note_last": False}]), "note_last must be true"),
    (_pg25_entry(steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "MONSTERS", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER", "owned_by_self": False}}]), "owned_by_self must be true"),
    (_pg25_entry(steps=[{"op": "SK_CHANGE_LP", "who": "SELF", "amount": {"from": "LAST_CARD", "stat": "CHOOSE_ATK_DEF", "sign": -1}}]),
     "CHOOSE_ATK_DEF takes sign 1"),
    (_pg25_entry(steps=[{"op": "SK_CHANGE_LP", "who": "SELF", "amount": {"from": "LAST_CARD", "stat": "CHOOSE_ATK_DEF", "sign": 1, "div": 2}}]),
     "CHOOSE_ATK_DEF takes sign 1"),
]


def check_pg26_five_cards() -> None:
    """PG26: the Card of Sanctity, Monster Recovery, Mystik Wok, Self-Destruct Button and Ultimate Offering shapes render; every
    rejected shape raises with its fragment."""
    for entry, text in PG26_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG26 render")
        if text not in rendered:
            raise SystemExit(f"PG26 {entry['steps']} should render {text}")
    for entry, fragment in PG26_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG26 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG26 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG26 {entry['steps']} was accepted; it must be rejected")
    print(f"PG26 five cards ok ({len(PG26_RENDER_SAMPLES)} renders, {len(PG26_REJECTS)} rejections)")


# PG28 (Drop Off, Reasoning, and the skeleton ops they add): the shapes they use and their rejections. The fragments are the rendered
# C rows (EFFECT_SCRIPT_SK_*) and the messages.
PG28_RENDER_SAMPLES = [
    (_pg25_entry(steps=[{"op": "SK_DECLARE_LEVEL", "who": "OPP"}]),
     "{ EFFECT_SCRIPT_SK_DECLARE_LEVEL, EFFECT_WHO_OPP, 0, 0, 0, "),
    (_pg25_entry(steps=[{"op": "SK_DECLARE_LEVEL", "who": "OPP"},
                        {"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "MONSTER", "normal_summonable": True},
                         "dest": "SUMMON_UNLESS_DECLARED"}]),
     "{ EFFECT_SCRIPT_SK_EXCAVATE_UNTIL, EFFECT_WHO_SELF, EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED, "),
    (_pg25_entry(cardId="DROP_OFF", kind="TRAP", trigger="TRAP_ON_OPP_DRAW", copy="SET", normal_draw=True,
                 steps=[{"op": "SK_DISCARD", "who": "OPP", "event_card": True}]),
     "{ EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_OPP, EFFECT_DISCARD_EVENT_CARD, 1, "),
    (_pg25_entry(cardId="VAMPIRE_BABY", kind=None, trigger="ON_BATTLE_DESTROYS", show_text=False,
                 steps=[{"op": "SK_NOTE_BATTLE_KILL"}]),
     "{ EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL, 0, 0, 0, 0, 0 },"),
    (_pg25_entry(cardId="VAMPIRE_BABY", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "remembered": True}]),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, EFFECT_COUNT_REMEMBERED_KILL, EFFECT_WHO_OPP, 0 },"),
]
PG28_REJECTS = [
    (_pg25_entry(steps=[{"op": "SK_DECLARE_LEVEL", "who": "SELF"}]), "SK_DECLARE_LEVEL: who must be OPP"),
    (_pg25_entry(steps=[{"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "MONSTER"}, "dest": "SUMMON_UNLESS_DECLARED"}]),
     "needs an earlier SK_DECLARE_LEVEL"),
    (_pg25_entry(steps=[{"op": "SK_DECLARE_LEVEL", "who": "OPP"}, {"op": "SK_EXCAVATE_UNTIL", "who": "OPP",
                        "filter": {"card_kind": "MONSTER"}, "dest": "SUMMON_UNLESS_DECLARED"}]), "is not SELF"),
    (_pg25_entry(steps=[{"op": "SK_DECLARE_LEVEL", "who": "OPP"}, {"op": "SK_EXCAVATE_UNTIL", "filter": {"card_kind": "MONSTER"},
                        "dest": "GRAVEYARD"}]), "is not HAND, SUMMON or"),
    (_pg25_entry(steps=[{"op": "SK_DISCARD", "who": "OPP", "event_card": True}]), "event_card needs trigger TRAP_ON_OPP_DRAW"),
    (_pg25_entry(cardId="DROP_OFF", kind="TRAP", trigger="TRAP_ON_OPP_DRAW", copy="SET", normal_draw=True,
                 steps=[{"op": "SK_DISCARD", "who": "SELF", "event_card": True}]), "event_card needs who OPP"),
    (_pg25_entry(cardId="DROP_OFF", kind="TRAP", trigger="TRAP_ON_OPP_DRAW", copy="SET", normal_draw=True,
                 steps=[{"op": "SK_DISCARD", "who": "OPP", "count": 1, "event_card": True}]), "exclusive with count"),
    (_pg25_entry(steps=[{"op": "SK_NOTE_BATTLE_KILL"}]), "SK_NOTE_BATTLE_KILL needs trigger ON_BATTLE_DESTROYS"),
    (_pg25_entry(cardId="VAMPIRE_BABY", kind=None, trigger="ON_BATTLE_DESTROYS",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "remembered": True}]),
     "remembered needs trigger ON_END_OF_BATTLE_PHASE"),
    (_pg25_entry(cardId="VAMPIRE_BABY", kind=None, trigger="ON_END_OF_BATTLE_PHASE",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "count": 1, "remembered": True}]),
     "remembered is exclusive with count"),
    (_pg25_entry(cardId="VAMPIRE_BABY", kind=None, trigger="ON_END_OF_BATTLE_PHASE",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "SELF", "remembered": True}]),
     "remembered needs from_who OPP"),
    (_pg25_entry(cardId="VAMPIRE_BABY", kind=None, trigger="ON_END_OF_BATTLE_PHASE",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "from_who": "OPP", "remembered": True}]),
     "remembered needs from GRAVEYARD"),
    (_pg25_entry(cardId="APPROPRIATE", kind="TRAP", trigger="TRAP_ON_MY_DRAW", copy="SET", normal_draw=True, stays_on_field=True,
                 steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]), "normal_draw (true) is only"),
]


def check_pg28_drop_off_reasoning() -> None:
    """PG28: the SK_DECLARE_LEVEL / SUMMON_UNLESS_DECLARED / event_card / normal_draw shapes render; every rejected shape raises."""
    for entry, text in PG28_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG28 render")
        if text not in rendered:
            raise SystemExit(f"PG28 {entry['steps']} should render {text}")
    for entry, fragment in PG28_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG28 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG28 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG28 {entry['steps']} was accepted; it must be rejected")
    print(f"PG28 Drop Off and Reasoning ok ({len(PG28_RENDER_SAMPLES)} renders, {len(PG28_REJECTS)} rejections)")


# PG29 (An Owl of Luck, A Cat of Ill Omen, Magical Dimension, Weapon Change): the renders and rejections of the new keys and ops.
PG29_RENDER_SAMPLES = [
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "SPELL", "spell_kind": "FIELD"},
                         "or_hand_if": {"card_on_field": "NECROVALLEY"}}]),
     "{ EFFECT_SCRIPT_SK_DECK_TO_TOP, EFFECT_WHO_SELF, EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD, "),
    (_pg25_entry(cardId="A_CAT_OF_ILL_OMEN", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "TRAP"}}]),
     "{ EFFECT_SCRIPT_SK_DECK_TO_TOP, EFFECT_WHO_SELF, 0, 0, "),
    (_pg25_entry(cardId="MAGICAL_DIMENSION", steps=[{"op": "SK_REQUIRE", "own_monster": {"type": "SPELLCASTER"}}]),
     "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_OWN_MONSTER, 0, 0, "),
    (_pg25_entry(cardId="MAGICAL_DIMENSION",
                 steps=[{"op": "SK_TRIBUTE", "count": 1, "pick": True, "cancel_ends_row": True}]),
     "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 1, EFFECT_STEP_CANCEL_ENDS_ROW, "),
    (_pg25_entry(cardId="MAGICAL_DIMENSION",
                 steps=[{"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": 1, "pick": True,
                         "optional_step": True}]),
     "{ EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_BOTH, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, EFFECT_STEP_OPTIONAL, "),
    (_pg25_entry(cardId="WEAPON_CHANGE", trigger="ON_STANDBY", optional=True,
                 steps=[{"op": "SK_SWAP_ATK_DEF", "who": "SELF", "pick": True,
                         "filter": {"card_kind": "MONSTER", "types": ["WARRIOR", "MACHINE"]},
                         "until": "OPP_NEXT_TURN_END"}]),
     "{ EFFECT_SCRIPT_SK_SWAP_ATK_DEF, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 0, 0, "),
]

PG29_REJECTS = [
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "SPELL"}}]),
     "SK_DECK_TO_TOP is only for an ON_FLIP entry"),
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "MONSTER"}}]),
     "filter needs card_kind SPELL or TRAP"),
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "SPELL"},
                         "or_hand_if": {"card_on_field": "NECROVALLEY", "card_kind": "SPELL"}}]),
     "or_hand_if takes exactly one key"),
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "SPELL"},
                         "or_hand_if": {"card_on_field": "NOT_A_CARD"}}]),
     "is not a card id"),
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "SPELL", "spell_kind": "CONTINUOUS"}}]),
     "spell_kind must be FIELD"),
    (_pg25_entry(cardId="AN_OWL_OF_LUCK", kind=None, trigger="ON_FLIP",
                 steps=[{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "MONSTER", "spell_kind": "FIELD"}}]),
     "filter needs card_kind SPELL or TRAP"),
    (_pg25_entry(cardId="MAGICAL_DIMENSION", steps=[{"op": "SK_REQUIRE", "own_monster": {"card_kind": "SPELL"}}]),
     "own_monster needs card_kind MONSTER"),
    (_pg25_entry(cardId="MAGICAL_DIMENSION", steps=[{"op": "SK_TRIBUTE", "count": 1, "cancel_ends_row": True}]),
     "cancel_ends_row needs pick true"),
    (_pg25_entry(cardId="MAGICAL_DIMENSION", steps=[{"op": "SK_TRIBUTE", "count": 1, "pick": True, "optional_step": True}]),
     "unknown keys ['optional_step']"),
    (_pg25_entry(cardId="MAGICAL_DIMENSION", steps=[{"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": 1,
                                                     "optional_step": True}]),
     "optional_step needs pick true and count 1"),
    (_pg25_entry(cardId="MAGICAL_DIMENSION", steps=[{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 2,
                                                     "pick": True, "optional_step": True}]),
     "pick needs count 1"),
    (_pg25_entry(cardId="WEAPON_CHANGE", trigger="ACTIVATE", steps=[{"op": "SK_SWAP_ATK_DEF", "who": "SELF", "pick": True,
                                                                  "filter": {"card_kind": "MONSTER"},
                                                                  "until": "OPP_NEXT_TURN_END"}]),
     "SK_SWAP_ATK_DEF is only for an ON_STANDBY entry"),
    (_pg25_entry(cardId="WEAPON_CHANGE", trigger="ON_STANDBY", optional=True,
                 steps=[{"op": "SK_SWAP_ATK_DEF", "who": "SELF", "pick": True, "filter": {"card_kind": "MONSTER"},
                         "until": "END_OF_TURN"}]),
     "until must be OPP_NEXT_TURN_END"),
    (_pg25_entry(cardId="WEAPON_CHANGE", trigger="ON_STANDBY", optional=True,
                 steps=[{"op": "SK_SWAP_ATK_DEF", "who": "SELF", "filter": {"card_kind": "MONSTER"},
                         "until": "OPP_NEXT_TURN_END"}]),
     "pick must be true"),
    (_pg25_entry(cardId="WEAPON_CHANGE", trigger="ON_STANDBY", optional=True,
                 steps=[{"op": "SK_SWAP_ATK_DEF", "who": "OPP", "pick": True, "filter": {"card_kind": "MONSTER"},
                         "until": "OPP_NEXT_TURN_END"}]),
     "who must be SELF"),
]


# PG30 (Tornado Wall, Morale Boost, Charm of Shabti): the WHILE umi_on_field key (and its negation), the RULE
# NO_BATTLE_DAMAGE_TO_CONTROLLER on a Trap, the Spell equip triggers with EVENT_CONTROLLER, copy SET on
# TRAP_ON_OPP_TURN_START, and SK_TIMED_GRANT with HAND_IGNITION. Each render is checked for its fragment.
# to_opp_gy is checked in memory only: the block is built but unused (Coffin Seller is DEFERRED, its row is not in the manifest).
PG30_RENDER_SAMPLES = [
    (_pg25_entry(cardId="TORNADO_WALL", kind="TRAP", trigger="TRAP_ON_OPP_TURN_START", copy="SET", stays_on_field=True,
                 steps=[], **{"while": {"umi_on_field": True}}),
     "('UMI_ON_FIELD', '0')"),
    (_pg25_entry(cardId="TORNADO_WALL", kind=None, trigger="PERMANENT", steps=[{"op": "SK_DESTROY", "this_card": True}],
                 **{"while": {"umi_on_field": False}}),
     "('UMI_ON_FIELD', '1')"),
    ({"cardId": "TORNADO_WALL", "trigger": "RULE", "rules": ["NO_BATTLE_DAMAGE_TO_CONTROLLER"]},
     "EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER"),
    (_pg25_entry(cardId="MORALE_BOOST", kind="SPELL", trigger="ON_ANY_EQUIP", stays_on_field=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": 1000}]),
     "EFFECT_WHO_EVENT_CONTROLLER"),
    (_pg25_entry(cardId="MORALE_BOOST", kind="SPELL", trigger="ON_ANY_EQUIP_LEAVE", stays_on_field=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -1000}]),
     "EFFECT_WHO_EVENT_CONTROLLER"),
    (_pg25_entry(cardId="COFFIN_SELLER", kind="TRAP", trigger="TRAP_ON_CARD_SENT_TO_GY", stays_on_field=True,
                 to_opp_gy=True, event_filter={"card_kind": "MONSTER"},
                 steps=[{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -300}]),
     "EFFECT_WHO_OPP"),
    (_pg25_entry(cardId="CHARM_OF_SHABTI", kind=None, trigger="HAND_IGNITION", opt=False,
                 steps=[{"op": "SK_DISCARD_SELF"},
                        {"op": "SK_TIMED_GRANT", "rules": ["CANNOT_BE_DESTROYED_BY_BATTLE"], "who": "SELF",
                         "until": "END_PHASE", "filter": {"card_kind": "MONSTER", "name_contains": "Gravekeeper's"}}]),
     "{ EFFECT_SCRIPT_SK_TIMED_GRANT, EFFECT_WHO_SELF, 0, 0, "),
]

PG30_REJECTS = [
    (_pg25_entry(cardId="CHARM_OF_SHABTI", kind=None, trigger="ON_STANDBY",
                 steps=[{"op": "SK_TIMED_GRANT", "rules": ["CANNOT_BE_DESTROYED_BY_BATTLE"], "who": "SELF",
                         "until": "END_PHASE", "filter": {"card_kind": "MONSTER"}}]),
     "SK_TIMED_GRANT is for an ACTIVATE, IGNITION or HAND_IGNITION entry"),
    (_pg25_entry(cardId="CHARM_OF_SHABTI", kind=None, trigger="HAND_IGNITION", opt=False,
                 steps=[{"op": "SK_TIMED_GRANT", "rules": ["CANNOT_BE_DESTROYED_BY_BATTLE"], "who": "OPP",
                         "until": "END_PHASE", "filter": {"card_kind": "MONSTER"}}]),
     "who must be SELF"),
    (_pg25_entry(cardId="CHARM_OF_SHABTI", kind=None, trigger="HAND_IGNITION", opt=False,
                 steps=[{"op": "SK_TIMED_GRANT", "rules": ["NO_SPELLS"], "who": "SELF",
                         "until": "END_PHASE", "filter": {"card_kind": "MONSTER"}}]),
     "rules must be"),
    (_pg25_entry(cardId="CHARM_OF_SHABTI", kind=None, trigger="HAND_IGNITION", opt=False,
                 steps=[{"op": "SK_TIMED_GRANT", "rules": ["CANNOT_BE_DESTROYED_BY_BATTLE"], "who": "SELF",
                         "until": "END_PHASE", "filter": {"name_contains": "Gravekeeper's"}}]),
     "filter needs card_kind MONSTER"),
    ({"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_SUMMON", "to_opp_gy": True,
      "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
     "to_opp_gy takes true, on TRAP_ON_CARD_SENT_TO_GY only"),
    (_pg25_entry(cardId="TORNADO_WALL", kind=None, trigger="PERMANENT", steps=[{"op": "SK_DESTROY", "this_card": True}],
                 **{"while": {"umi_on_field": "yes"}}),
     "umi_on_field takes true or false"),
    (_pg25_entry(cardId="MORALE_BOOST", kind="TRAP", trigger="ON_ANY_EQUIP", stays_on_field=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": 1000}]),
     "is for a face-up Continuous Spell"),
    (_pg25_entry(cardId="COFFIN_SELLER", kind="TRAP", trigger="TRAP_ON_CARD_SENT_TO_GY", copy="SET", stays_on_field=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -300}]),
     "is a Normal Trap's Set copy (no stays_on_field)"),  # INF11: copy SET on a sent-to-GY trap is accepted only without stays_on_field
]


# PG31 (Jar Robber, Seven Tools of the Bandit, Exchange of the Spirit, Wave-Motion Cannon): the TRAP_ON_OPP_SPELL event_filter,
# TRAP_ON_TRAP with SK_NEGATE, the ACTIVATE once_per_duel row (EFFECT_FLAG_ONCE_PER_DUEL), SK_REQUIRE both_gy_min and the
# SK_SWAP_DECK_GRAVEYARD op. Each render is checked for its fragment; each rejected shape raises with its fragment.
PG31_RENDER_SAMPLES = [
    (_pg25_entry(cardId="EXCHANGE_OF_THE_SPIRIT", kind="TRAP", trigger="ACTIVATE", once_per_duel=True,
                 steps=[{"op": "SK_REQUIRE", "both_gy_min": 15}, {"op": "SK_REQUIRE", "lp_min": 1000},
                        {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000},
                        {"op": "SK_SWAP_DECK_GRAVEYARD", "who": "BOTH"}]),
     "{ EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD, EFFECT_WHO_BOTH, 0, 0, 0, "),
    (_pg25_entry(cardId="JAR_ROBBER", kind="TRAP", trigger="TRAP_ON_OPP_SPELL",
                 event_filter={"card_kind": "SPELL", "card_id": "POT_OF_GREED"},
                 steps=[{"op": "SK_NEGATE"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]),
     "{ EFFECT_SCRIPT_SK_DRAW, EFFECT_WHO_SELF, 0, 1, 0, 0 },"),
]
PG31_REJECTS = [
    (_pg25_entry(cardId="SOLEMN_JUDGMENT", kind="TRAP", trigger="TRAP_ON_OPP_SPELL", once_per_duel="yes",
                 steps=[{"op": "SK_NEGATE"}]), "once_per_duel must be true"),
    (_pg25_entry(cardId="EXCHANGE_OF_THE_SPIRIT", kind="TRAP", trigger="ACTIVATE", once_per_duel=True,
                 steps=[{"op": "SK_SWAP_DECK_GRAVEYARD", "who": "OPP"}]), "who must be BOTH"),
    (_pg25_entry(cardId="SOLEMN_JUDGMENT", kind="TRAP", trigger="TRAP_ON_OPP_SPELL",
                 steps=[{"op": "SK_SWAP_DECK_GRAVEYARD", "who": "BOTH"}]), "only for an ACTIVATE entry"),
    (_pg25_entry(cardId="SEVEN_TOOLS_OF_THE_BANDIT", kind="TRAP", trigger="TRAP_ON_TRAP",
                 event_filter={"card_kind": "TRAP"}, steps=[{"op": "SK_NEGATE"}]), "event_filter is only for"),
    (_pg25_entry(cardId="EXCHANGE_OF_THE_SPIRIT", kind="TRAP", trigger="ACTIVATE",
                 steps=[{"op": "SK_REQUIRE", "both_gy_min": 0}]), "both_gy_min"),
    (_pg25_entry(cardId="JAR_ROBBER", kind="TRAP", trigger="TRAP_ON_OPP_SPELL",
                 event_filter={"card_id": "POT_OF_GREED"}, steps=[{"op": "SK_NEGATE"}]),
     "event_filter must be a filter object with card_kind"),
    (_pg25_entry(cardId="WAVE_MOTION_CANNON", kind="SPELL", trigger="SPELL_IGNITION",
                 steps=[{"op": "SK_SEND_SELF_TO_GY"}]), "SPELL_IGNITION needs stays_on_field true"),
    (_pg25_entry(cardId="WAVE_MOTION_CANNON", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "THIS_COUNTER", "sign": -1, "mul": 1000}}]),
     "a THIS_COUNTER amount is only valid in a SPELL_IGNITION entry"),
]


# PG32 (Mask of Dispel, Ground Collapse, Kaiser Colosseum, Coffin Seller): SK_MARK_TARGET (who BOTH, pick, a SPELL filter with
# exclude_self), MARKED_CONTROLLER (SK_CHANGE_LP on ON_STANDBY), the marked_gone WHILE, SK_LOCK_ZONES (count 2, a pick), and the
# OPP_MONSTER_CAP_BY_MINE RULE. Each render is checked for its fragment; each rejected shape raises with its fragment.
PG32_RENDER_SAMPLES = [
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_MARK_TARGET", "who": "BOTH", "pick": True,
                         "filter": {"card_kind": "SPELL", "face_up_only": True, "exclude_self": True}}]),
     "EFFECT_SCRIPT_SK_MARK_TARGET, EFFECT_WHO_BOTH, EFFECT_STEP_PICK"),
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind="SPELL", trigger="ON_STANDBY",
                 steps=[{"op": "SK_CHANGE_LP", "who": "MARKED_CONTROLLER", "amount": -500}]),
     "EFFECT_WHO_MARKED_CONTROLLER"),
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind=None, trigger="PERMANENT", steps=[{"op": "SK_DESTROY", "this_card": True}],
                 **{"while": {"marked_gone": True}}),
     "('MARKED_GONE', '0')"),
    (_pg25_entry(cardId="GROUND_COLLAPSE", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_LOCK_ZONES", "count": 2}]),
     "EFFECT_SCRIPT_SK_LOCK_ZONES, EFFECT_WHO_BOTH, EFFECT_STEP_PICK, 2"),
    ({"cardId": "KAISER_COLOSSEUM", "trigger": "RULE", "rules": ["OPP_MONSTER_CAP_BY_MINE"]},
     "EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE"),
]
PG32_REJECTS = [
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind="SPELL", trigger="ON_STANDBY",
                 steps=[{"op": "SK_MARK_TARGET", "who": "BOTH", "pick": True,
                         "filter": {"card_kind": "SPELL", "face_up_only": True, "exclude_self": True}}]),
     "SK_MARK_TARGET is only for an ACTIVATE entry"),
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_MARK_TARGET", "who": "OPP", "pick": True,
                         "filter": {"card_kind": "SPELL", "face_up_only": True, "exclude_self": True}}]),
     "who must be BOTH"),
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_MARK_TARGET", "who": "BOTH", "pick": True,
                         "filter": {"card_kind": "SPELL", "face_up_only": True}}]),
     "filter needs card_kind SPELL, face_up_only true and exclude_self true"),
    (_pg25_entry(cardId="GROUND_COLLAPSE", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_LOCK_ZONES", "count": 3}]), "count must be 2"),
    (_pg25_entry(cardId="GROUND_COLLAPSE", kind="SPELL", trigger="ON_STANDBY",
                 steps=[{"op": "SK_LOCK_ZONES", "count": 2}]), "SK_LOCK_ZONES is only for an ACTIVATE entry"),
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "MARKED_CONTROLLER", "amount": -500}]),
     "who MARKED_CONTROLLER is only for SK_CHANGE_LP in an ON_STANDBY entry"),
    (_pg25_entry(cardId="MASK_OF_DISPEL", kind=None, trigger="PERMANENT", steps=[{"op": "SK_DESTROY", "this_card": True}],
                 **{"while": {"marked_gone": "yes"}}),
     "marked_gone takes true or false"),
    # OPP_MONSTER_CAP_BY_MINE is a RULE-row flag only: a rules key on a PERMANENT (or any non-RULE) row is refused, and a misspelled name is refused
    ({"cardId": "KAISER_COLOSSEUM", "kind": "SPELL", "trigger": "PERMANENT", "rules": ["OPP_MONSTER_CAP_BY_MINE"], "steps": []},
     "unknown keys ['rules']"),
    ({"cardId": "KAISER_COLOSSEUM", "trigger": "RULE", "rules": ["OPP_MONSTER_CAP_BY_MAINE"]},
     "unknown rule 'OPP_MONSTER_CAP_BY_MAINE'"),
]


def check_pg32_four_cards() -> None:
    """PG32: the Mask's mark, standby and marked_gone rows, the Ground Collapse lock, and the Kaiser cap render; every rejected
    shape raises with its fragment."""
    for entry, text in PG32_RENDER_SAMPLES:
        if entry["trigger"] == "RULE":
            rendered = "\n".join(render_rule_table([entry], {entry["cardId"]: 1}))
        else:
            rendered = render_scripts_table([entry], "in-memory PG32 render")
        if text not in rendered and text not in str(while_table([entry])[0]):
            raise SystemExit(f"PG32 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG32_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG32 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG32 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        try:
            render_scripts_table([entry], "in-memory PG32 rejection")
        except SystemExit:
            pass
        raise SystemExit(f"PG32 {entry['cardId']} {fragment!r} was accepted; it must be rejected")
    print(f"PG32 four cards ok ({len(PG32_RENDER_SAMPLES)} renders, {len(PG32_REJECTS)} rejections)")


# PG33 (Cat's Ear Tribe, Cost Down): the self RULE flag OPP_BATTLER_ORIGINAL_ATK_200 and SK_LEVEL_DELTA_HAND_TURN. Cost Down's
# steps are the approved row: SK_REQUIRE hand_min 2 (one other card), SK_DISCARD 1, then the hand Level reduction of 2.
PG33_RENDER_SAMPLES = [
    ({"cardId": "CATS_EAR_TRIBE", "trigger": "RULE", "rules": ["OPP_BATTLER_ORIGINAL_ATK_200"]},
     "EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200"),
    (_pg25_entry(cardId="COST_DOWN", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_REQUIRE", "who": "SELF", "hand_min": 2},
                        {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True},
                        {"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "SELF", "amount": -2}]),
     "EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN, EFFECT_WHO_SELF, 0, 2"),
]
PG33_REJECTS = [
    (_pg25_entry(cardId="COST_DOWN", kind="SPELL", trigger="ON_STANDBY",
                 steps=[{"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "SELF", "amount": -2}]),
     "only for a Spell Card's ACTIVATE entry"),
    (_pg25_entry(cardId="COST_DOWN", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "OPP", "amount": -2}]),
     "who must be SELF"),
    (_pg25_entry(cardId="COST_DOWN", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "SELF", "amount": -10}]),
     "amount must be an integer from -9 to -1"),
    (_pg25_entry(cardId="COST_DOWN", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "SELF", "amount": 2}]),
     "amount must be an integer from -9 to -1"),
    (_pg25_entry(cardId="COST_DOWN", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "SELF", "amount": -2, "count": 1}]),
     "unknown keys ['count']"),
    ({"cardId": "CATS_EAR_TRIBE", "trigger": "RULE", "rules": ["OPP_BATTLER_ORIGINAL_ATK_200"],
      "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}},
     "not ['OPP_BATTLER_ORIGINAL_ATK_200']"),
    ({"cardId": "COST_DOWN", "trigger": "RULE", "rules": ["OPP_BATTLER_ORIGINAL_ATK_200"]},
     "its RULE flags are global locks"),
    ({"cardId": "CATS_EAR_TRIBE", "trigger": "RULE", "rules": ["OPP_BATTLER_ORIGINAL_ATK_20"]},
     "unknown rule 'OPP_BATTLER_ORIGINAL_ATK_20'"),
]


def check_pg33_two_cards() -> None:
    """PG33: the Cat's Ear Tribe RULE row and the Cost Down hand Level reduction render; every rejected shape raises with its fragment."""
    for entry, text in PG33_RENDER_SAMPLES:
        if entry["trigger"] == "RULE":
            rendered = "\n".join(render_rule_table([entry], {entry["cardId"]: 1}))
        else:
            rendered = render_scripts_table([entry], "in-memory PG33 render")
        if text not in rendered:
            raise SystemExit(f"PG33 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG33_REJECTS:
        try:
            if entry["trigger"] == "RULE":
                render_rule_table([entry], {entry["cardId"]: 1})
            else:
                render_scripts_table([entry], "in-memory PG33 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG33 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG33 {entry['cardId']} {fragment!r} was accepted; it must be rejected")
    print(f"PG33 two cards ok ({len(PG33_RENDER_SAMPLES)} renders, {len(PG33_REJECTS)} rejections)")


# PG37 (Armed Dragon LV5, Horus LV4, Levia-Dragon - Daedalus, Maju Garzett): the picked SELF discard with a filter, the atk_le_last
# destroy, the battle-kill "while", the field-card cost and may_be_empty, the CANNOT_SWITCH_CONTROL rule and the tribute ATK sum.
PG37_RENDER_SAMPLES = [
    (_pg25_entry(cardId="LEVIA_DRAGON_DAEDALUS", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SEND_FIELD_CARD_TO_GY", "or_field": "UMI",
                         "filter": {"card_kind": "SPELL", "card_id": "UMI"}},
                        {"op": "SK_DESTROY", "who": "BOTH", "zone": "FIELD", "count": "ALL", "may_be_empty": True,
                         "filter": {"exclude_self": True}}]),
     "EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY, EFFECT_WHO_SELF, EFFECT_STEP_OR_FIELD, 1, FIELD_UMI"),
    (_pg25_entry(cardId="ARMED_DRAGON_LV5", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True, "filter": {"card_kind": "MONSTER"}},
                        {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER", "atk_le_last": True}}]),
     "EFFECT_FILTER2_ATK_LE_LAST"),
    (_pg25_entry(cardId="ARMED_DRAGON_LV5", kind=None, trigger="ON_END_PHASE", optional=True,
                 **{"while": {"self_battle_killed_this_turn": True}},
                 steps=[{"op": "SK_SEND_SELF_TO_GY"}]),
     "BATTLE_KILLED_THIS_TURN"),
    ({"cardId": "HORUS_THE_BLACK_FLAME_DRAGON_LV4", "trigger": "RULE", "rules": ["CANNOT_SWITCH_CONTROL"]},
     "EFFECT_RULE_CANNOT_SWITCH_CONTROL"),
    (_pg25_entry(cardId="MAJU_GARZETT", kind=None, trigger="ON_SUMMON", summon_mode="TRIBUTE", tributes=2,
                 steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "mode": "LASTING", "this_card": True,
                         "set_to": {"from": "TRIBUTED_ORIGINAL_ATK_SUM"}}]),
     "EFFECT_STAT_DELTA_TRIBUTE_SUM"),
]
PG37_REJECTS = [
    (_pg25_entry(cardId="LEVIA_DRAGON_DAEDALUS", kind=None, trigger="ON_STANDBY",
                 steps=[{"op": "SK_SEND_FIELD_CARD_TO_GY", "filter": {"card_kind": "SPELL", "card_id": "UMI"}}]),
     "only an IGNITION entry"),
    (_pg25_entry(cardId="LEVIA_DRAGON_DAEDALUS", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SEND_FIELD_CARD_TO_GY", "or_field": "OPP",
                         "filter": {"card_kind": "SPELL", "card_id": "UMI"}}]),
     "or_field must be UMI"),
    (_pg25_entry(cardId="LEVIA_DRAGON_DAEDALUS", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SEND_FIELD_CARD_TO_GY", "or_field": "UMI",
                         "filter": {"card_kind": "SPELL"}}]),
     "needs the filter card_id UMI"),
    (_pg25_entry(cardId="ARMED_DRAGON_LV5", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1,
                         "filter": {"card_kind": "MONSTER", "atk_le_last": True}}]),
     "atk_le_last is only for SK_DESTROY"),
    (_pg25_entry(cardId="ARMED_DRAGON_LV5", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER", "atk_le_last": True}}]),
     "needs an SK_DISCARD before it"),
    (_pg25_entry(cardId="ARMED_DRAGON_LV5", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_DISCARD", "who": "SELF", "count": 2, "pick": True, "filter": {"card_kind": "MONSTER"}}]),
     "filter needs"),
    (_pg25_entry(cardId="ARMED_DRAGON_LV5", kind=None, trigger="ON_END_PHASE", optional=True,
                 **{"while": {"self_battle_killed_this_turn": False}},
                 steps=[{"op": "SK_SEND_SELF_TO_GY"}]),
     "takes true only"),
    (_pg25_entry(cardId="LEVIA_DRAGON_DAEDALUS", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "may_be_empty": True,
                         "filter": {"card_kind": "MONSTER"}}]),
     "unknown keys ['may_be_empty']"),
    (_pg25_entry(cardId="MAJU_GARZETT", kind=None, trigger="ON_STANDBY",
                 steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "mode": "LASTING", "this_card": True,
                         "set_to": {"from": "TRIBUTED_ORIGINAL_ATK_SUM"}}]),
     "needs stat ATK, mode LASTING, this_card true, on an ON_SUMMON entry"),
    ({"cardId": "HORUS_THE_BLACK_FLAME_DRAGON_LV4", "trigger": "RULE", "rules": ["CANNOT_SWITCH_CONTROL"],
      "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}},
     "not ['CANNOT_SWITCH_CONTROL']"),
]


# PG38 (Gilasaurus, Chaos Emperor Dragon - Envoy of the End): the ON_SUMMON row with summon_from HAND and decider OPP, the
# SK_SEND_ALL_TO_GY IGNITION cost, the PRIOR_OPP LP amount and the who SELF NO_ACTIVATIONS timed lock. Every rejected shape raises.
PG38_RENDER_SAMPLES = [
    (_pg25_entry(cardId="GILASAURUS", kind=None, trigger="ON_SUMMON", optional=True, decider="OPP", summon_mode="SPECIAL",
                 summon_from="HAND", show_text=False,
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "OPP",
                         "position": "DEFENSE", "count": 1, "filter": {"card_kind": "MONSTER"}}]),
     "EFFECT_FLAG_OPTIONAL_OPP_DECIDER"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_SEND_ALL_TO_GY", "who": "BOTH", "zone": ["HAND", "FIELD"]},
                        {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "PRIOR_OPP", "sign": -1, "mul": 300}},
                        {"op": "SK_TIMED_LOCK", "who": "SELF", "rules": ["NO_ACTIVATIONS"], "until": "END_PHASE"}]),
     "{ EFFECT_SCRIPT_SK_SEND_ALL_TO_GY, EFFECT_WHO_BOTH, 0, 0, 0"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_SEND_ALL_TO_GY", "who": "BOTH", "zone": ["HAND", "FIELD"]},
                        {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "PRIOR_OPP", "sign": -1, "mul": 300}}]),
     "EFFECT_LP_PRIOR_OPP"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_TIMED_LOCK", "who": "SELF", "rules": ["NO_ACTIVATIONS"], "until": "END_PHASE"}]),
     "EFFECT_TIMED_LOCK_SELF"),
]
PG38_REJECTS = [
    (_pg25_entry(cardId="GILASAURUS", kind=None, trigger="ON_SUMMON", decider="OPP", summon_mode="SPECIAL", summon_from="HAND",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "OPP", "count": 1}]),
     "decider OPP needs trigger ON_SUMMON with optional true"),
    (_pg25_entry(cardId="GILASAURUS", kind=None, trigger="ON_SUMMON", optional=True, decider="OPP", summon_from="HAND", steps=[
        {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "OPP", "count": 1}]),
     "summon_from needs summon_mode SPECIAL"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_SEND_ALL_TO_GY", "who": "OPP", "zone": ["HAND", "FIELD"]}]),
     "who must be BOTH"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_SEND_ALL_TO_GY", "who": "BOTH", "zone": ["HAND"]}]),
     "zone must be HAND and FIELD"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "PRIOR_OPP", "sign": -1, "mul": 300}}]),
     "needs a card-acting step before it"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_SEND_ALL_TO_GY", "who": "BOTH", "zone": ["HAND", "FIELD"]},
                        {"op": "SK_CHANGE_LP", "who": "SELF", "amount": {"from": "PRIOR_OPP", "sign": -1, "mul": 300}}]),
     "amount PRIOR_OPP needs SK_CHANGE_LP with who OPP"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_TIMED_LOCK", "rules": ["NO_ACTIVATIONS"], "until": "END_PHASE"}]),
     "NO_ACTIVATIONS is a who SELF lock only"),
    (_pg25_entry(cardId="CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", kind=None, trigger="IGNITION", opt=True,
                 steps=[{"op": "SK_TIMED_LOCK", "who": "SELF", "rules": ["NO_SPELLS"], "until": "END_PHASE"}]),
     "a who SELF lock takes rules"),
]


def render_registry_for_entry(entry: dict) -> str:
    """The registry rows the manifest entry would emit (its effect flags), with the table's manifest context."""
    tmp = ROOT / "build" / "pg38_registry_probe.json"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text(json.dumps({"scripts": [entry], "effects": []}), encoding="utf-8")
    try:
        return render_registry(tmp)
    finally:
        tmp.unlink(missing_ok=True)


# PG39 (Dimension Fusion, Metamorphosis): the BANISHED source with who BOTH, the EXTRA_DECK source and the extra_level_rel tribute
# candidate. Scapegoat and Call of the Haunted stay legacy (see documentation/card_streamlining/pregx_triage.json). Every rejected
# shape raises with its fragment.
PG39_RENDER_SAMPLES = [
    (_pg25_entry(cardId="DIMENSION_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_REQUIRE", "lp_min": 2000, "cost": True},
                        {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -2000, "cost": True},
                        {"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "who": "BOTH", "count": "ALL",
                         "filter": {"card_kind": "MONSTER"}}]),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_BOTH, EFFECT_ZONE_BANISHED, EFFECT_COUNT_ALL, EFFECT_WHO_BOTH, "),
    (_pg25_entry(cardId="METAMORPHOSIS", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_TRIBUTE", "count": 1, "pick": True, "cancel_ends_row": True,
                         "filter": {"card_kind": "MONSTER",
                                    "extra_level_rel": {"card_kind": "MONSTER", "color": "FUSION", "level_rel_last": 0}}},
                        {"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1,
                         "filter": {"card_kind": "MONSTER", "color": "FUSION", "level_rel_last": 0}}]),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_EXTRA_DECK, 1, EFFECT_WHO_SELF, "),
    (_pg25_entry(cardId="METAMORPHOSIS", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_TRIBUTE", "count": 1, "pick": True, "cancel_ends_row": True,
                         "filter": {"card_kind": "MONSTER",
                                    "extra_level_rel": {"card_kind": "MONSTER", "color": "FUSION", "level_rel_last": 0}}},
                        {"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1,
                         "filter": {"card_kind": "MONSTER", "color": "FUSION", "level_rel_last": 0}}]),
     "EFFECT_STEP_CANCEL_ENDS_ROW"),
]

PG39_REJECTS = [
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "who": "SELF", "count": "ALL",
                         "filter": {"card_kind": "MONSTER"}}]), "who must be BOTH"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "DECK", "who": "BOTH", "count": 1,
                         "filter": {"card_kind": "MONSTER"}}]), "who is only for SK_SPECIAL_SUMMON from BANISHED"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "who": "BOTH", "from_who": "OPP", "count": 1,
                         "filter": {"card_kind": "MONSTER"}}]), "who BOTH takes no from_who or to_who"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER"}}]), "BANISHED takes no pick"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "count": "ALL",
                         "filter": {"card_kind": "MONSTER", "face_up_only": True}}]), "takes no zone filter keys"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "BANISHED"], "count": 1,
                         "filter": {"card_kind": "MONSTER"}}]), "from 'BANISHED' is not one of"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 2,
                         "filter": {"card_kind": "MONSTER"}}]), "EXTRA_DECK needs count 1"),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE"}, {"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1, "from_who": "OPP",
                         "filter": {"card_kind": "MONSTER", "level_rel_last": 0}}]), "EXTRA_DECK takes no from_who"),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE"}, {"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "count": 1,
                         "filter": {"card_kind": "MONSTER", "level_rel_last": 0}}]),
     "level_rel_last is only for SK_SPECIAL_SUMMON from DECK or EXTRA_DECK"),
    (_pg25_entry(steps=[{"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1,
                         "filter": {"card_kind": "MONSTER", "level_rel_last": 0}}]),
     "a level_rel_last summon needs the SK_TRIBUTE right before it"),
    (_pg25_entry(steps=[{"op": "SK_SEARCH", "count": 1,
                         "filter": {"card_kind": "MONSTER", "extra_level_rel": {"card_kind": "MONSTER", "level_rel_last": 0}}}]),
     "extra_level_rel is only for SK_TRIBUTE"),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER", "extra_level_rel": {"card_kind": "MONSTER"}}}]),
     "extra_level_rel must be a filter object with level_rel_last"),
    (_pg25_entry(steps=[{"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER",
                         "extra_level_rel": {"card_kind": "MONSTER", "level_rel_last": 0},
                         "deck_level_rel": {"card_kind": "MONSTER", "level_rel_last": 0}}}]),
     "extra_level_rel and deck_level_rel cannot be used together"),
]


def check_pg39_four_cards() -> None:
    """PG39: the BANISHED and EXTRA_DECK summon sources, who BOTH and the extra_level_rel tribute render; every rejected shape raises."""
    for entry, text in PG39_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG39 render")
        if text not in rendered:
            raise SystemExit(f"PG39 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG39_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG39 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG39 {entry.get('steps', [{}])[0]}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG39 {fragment!r} was accepted; it must be rejected")
    print(f"PG39 two cards ok ({len(PG39_RENDER_SAMPLES)} renders, {len(PG39_REJECTS)} rejections)")


# PG40 (De-Fusion, Magical Scientist): SK_RETURN_TO_EXTRA_DECK and SK_SPECIAL_SUMMON_MATERIALS (De-Fusion), and the EXTRA_DECK summon
# with position CHOICE and return_to_extra_at_end (Magical Scientist: back to the Extra Deck at the End Phase, and no direct attack).
_PG40_DF_STEPS = [{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "FUSION"}},
                  {"op": "SK_SPECIAL_SUMMON_MATERIALS", "optional_step": True}]
_PG40_MS_STEPS = [{"op": "SK_REQUIRE", "lp_min": 1000},
                  {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000},
                  {"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1, "position": "CHOICE",
                   "return_to_extra_at_end": True, "filter": {"card_kind": "MONSTER", "color": "FUSION", "level_max": 6}}]
PG40_RENDER_SAMPLES = [
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE", steps=_PG40_DF_STEPS),
     "{ EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK, EFFECT_WHO_BOTH, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, 0, "),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE", steps=_PG40_DF_STEPS),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS, EFFECT_WHO_SELF, 0, 0, EFFECT_STEP_OPTIONAL, 0 }"),
    (_pg25_entry(cardId="MAGICAL_SCIENTIST", kind=None, trigger="IGNITION", steps=_PG40_MS_STEPS),
     "(EFFECT_SUMMON_POS_CHOICE << EFFECT_SUMMON_POS_SHIFT)"),
    (_pg25_entry(cardId="MAGICAL_SCIENTIST", kind=None, trigger="IGNITION", steps=_PG40_MS_STEPS),
     "EFFECT_SUMMON_RETURN_EXTRA_AT_END"),
]

PG40_REJECTS = [
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "SELF", "filter": {"card_kind": "MONSTER", "color": "FUSION"}}]),
     "who must be BOTH"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER"}}]),
     "filter must be exactly card_kind MONSTER and color FUSION"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "FUSION",
                                                                                    "face_up_only": True}}]),
     "filter must be exactly card_kind MONSTER and color FUSION"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "count": 2,
                         "filter": {"card_kind": "MONSTER", "color": "FUSION"}}]),
     "unknown keys"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_SPECIAL_SUMMON_MATERIALS"}]),
     "needs an SK_RETURN_TO_EXTRA_DECK step before it"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE", stays_on_field=True,
                 steps=_PG40_DF_STEPS),
     "needs no stays_on_field"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="IGNITION", steps=_PG40_DF_STEPS),
     "needs trigger ACTIVATE and kind SPELL"),
    (_pg25_entry(cardId="DE_FUSION", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "FUSION"}},
                        {"op": "SK_SPECIAL_SUMMON_MATERIALS", "optional_step": 1}]),
     "optional_step must be true or false"),
    (_pg25_entry(cardId="MAGICAL_SCIENTIST", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "position": "CHOICE",
                         "filter": {"card_kind": "MONSTER"}}]),
     "position CHOICE is only for SK_SPECIAL_SUMMON from EXTRA_DECK"),
    (_pg25_entry(cardId="MAGICAL_SCIENTIST", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1, "position": "DEFENSE",
                         "filter": {"card_kind": "MONSTER", "color": "FUSION"}}]),
     "EXTRA_DECK position must be ATTACK or CHOICE"),
    (_pg25_entry(cardId="MAGICAL_SCIENTIST", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1, "return_to_extra_at_end": True,
                         "filter": {"card_kind": "MONSTER"}}]),
     "return_to_extra_at_end is only for SK_SPECIAL_SUMMON from EXTRA_DECK"),
    (_pg25_entry(cardId="MAGICAL_SCIENTIST", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1, "return_to_extra_at_end": False,
                         "filter": {"card_kind": "MONSTER", "color": "FUSION"}}]),
     "return_to_extra_at_end must be true"),
]


# DT8b (De-Synchro): SK_RETURN_TO_EXTRA_DECK with color SYNCHRO (either field, one pick), then SK_SPECIAL_SUMMON_MATERIALS with
# "source": "SYNCHRO_RECORD" (a1 EFFECT_MATERIALS_SYNCHRO_RECORD) and optional_step. The recipe source (De-Fusion) is unchanged.
_DT8B_DS_STEPS = [{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "SYNCHRO"}},
                  {"op": "SK_SPECIAL_SUMMON_MATERIALS", "optional_step": True, "source": "SYNCHRO_RECORD"}]
DT8B_RENDER_SAMPLES = [
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE", steps=_DT8B_DS_STEPS),
     "{ EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK, EFFECT_WHO_BOTH, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, 0, "),
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE", steps=_DT8B_DS_STEPS),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS, EFFECT_WHO_SELF, (EFFECT_MATERIALS_SYNCHRO_RECORD), 0, EFFECT_STEP_OPTIONAL, 0 }"),
]
DT8B_REJECTS = [
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "SELF", "filter": {"card_kind": "MONSTER", "color": "SYNCHRO"}}]),
     "who must be BOTH"),
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "LINK"}}]),
     "filter must be card_kind MONSTER and color FUSION or SYNCHRO"),
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "SYNCHRO"}},
                        {"op": "SK_SPECIAL_SUMMON_MATERIALS", "source": "RECIPE"}]),
     "source must be one of"),
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "FUSION"}},
                        {"op": "SK_SPECIAL_SUMMON_MATERIALS", "optional_step": True, "source": "SYNCHRO_RECORD"}]),
     "source SYNCHRO_RECORD needs an SK_RETURN_TO_EXTRA_DECK with color SYNCHRO before it"),
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_SPECIAL_SUMMON_MATERIALS", "optional_step": True, "source": "SYNCHRO_RECORD"}]),
     "needs an SK_RETURN_TO_EXTRA_DECK step before it"),
    (_pg25_entry(cardId="DE_SYNCHRO", kind="SPELL", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "SYNCHRO"}},
                        {"op": "SK_SPECIAL_SUMMON_MATERIALS", "source": "SYNCHRO_RECORD", "count": 2}]),
     "unknown keys"),
]


def check_dt8b_desynchro() -> None:
    """DT8b (De-Synchro): the SYNCHRO return and the recorded-materials summon render; every rejected shape raises with its fragment."""
    for entry, text in DT8B_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory DT8b render")
        if text not in rendered:
            raise SystemExit(f"DT8b {entry['cardId']} should render {text!r}")
    for entry, fragment in DT8B_REJECTS:
        try:
            render_scripts_table([entry], "in-memory DT8b rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"DT8b {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"DT8b {entry['cardId']} with {fragment!r} was accepted; it must be rejected")
    print(f"DT8b De-Synchro ok ({len(DT8B_RENDER_SAMPLES)} renders, {len(DT8B_REJECTS)} rejections)")


def check_pg40_defusion_magsci() -> None:
    """PG40: the De-Fusion ops, the Magical Scientist summon position and end-phase return, and the CANNOT_ATTACK_DIRECTLY bind
    on LAST_CARD render; every rejected shape raises with its fragment."""
    for entry, text in PG40_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG40 render")
        if text not in rendered:
            raise SystemExit(f"PG40 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG40_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG40 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG40 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG40 {entry['cardId']} with {fragment!r} was accepted; it must be rejected")
    print(f"PG40 De-Fusion and Magical Scientist ok ({len(PG40_RENDER_SAMPLES)} renders, {len(PG40_REJECTS)} rejections)")


def check_pg38_four_cards() -> None:
    """PG38: the Gilasaurus opponent-choice row, the Chaos Emperor Dragon send-all cost, the PRIOR_OPP amount and the self lock
    render; every rejected shape raises with its fragment."""
    for entry, text in PG38_RENDER_SAMPLES:
        if entry["trigger"] == "RULE":
            rendered = "\n".join(render_rule_table([entry], {entry["cardId"]: 1}))
        elif text.startswith("EFFECT_FLAG_"):
            rendered = render_registry_for_entry(entry)
        else:
            rendered = render_scripts_table([entry], "in-memory PG38 render")
        if text not in rendered and text not in str(while_table([entry])[0]):
            raise SystemExit(f"PG38 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG38_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG38 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG38 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG38 {entry['cardId']} {fragment!r} was accepted; it must be rejected")
    print(f"PG38 four cards ok ({len(PG38_RENDER_SAMPLES)} renders, {len(PG38_REJECTS)} rejections)")


def check_pg37_four_cards() -> None:
    """PG37: the Levia field-card cost, the Armed Dragon atk_le_last destroy and battle-kill row, the Horus rule and the Maju tribute
    ATK sum render; every rejected shape raises with its fragment."""
    for entry, text in PG37_RENDER_SAMPLES:
        if entry["trigger"] == "RULE":
            rendered = "\n".join(render_rule_table([entry], {entry["cardId"]: 1}))
        else:
            rendered = render_scripts_table([entry], "in-memory PG37 render")
        if text not in rendered and text not in str(while_table([entry])[0]):
            raise SystemExit(f"PG37 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG37_REJECTS:
        try:
            if entry["trigger"] == "RULE":
                render_rule_table([entry], {entry["cardId"]: 1})
            else:
                render_scripts_table([entry], "in-memory PG37 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG37 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG37 {entry['cardId']} {fragment!r} was accepted; it must be rejected")
    print(f"PG37 four cards ok ({len(PG37_RENDER_SAMPLES)} renders, {len(PG37_REJECTS)} rejections)")


# PG35 (Call of the Mummy): the Spell ACTIVATE gate and the SPELL_IGNITION row, and the no_own_monster rejections.
PG35_RENDER_SAMPLES = [
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "no_own_monster": True}]),
     "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_NO_OWN_MONSTER, 0, 0, "),
    (_pg25_entry(cardId="CALL_OF_THE_MUMMY", trigger="SPELL_IGNITION", stays_on_field=True,
                 steps=[{"op": "SK_REQUIRE", "no_own_monster": True},
                        {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER", "type": "ZOMBIE"}}]),
     "{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_HAND | EFFECT_STEP_PICK), 1, "),
]
PG35_REJECTS = [
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "no_own_monster": False}]), "no_own_monster must be true"),
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "who": "OPP", "no_own_monster": True}]), "who"),
    (_pg25_entry(steps=[{"op": "SK_REQUIRE", "who": "BOTH", "no_own_monster": True}]), "who is not used without"),
]


# PG36 (Blast Held by a Tribute, attack-window keys): "negates_attack" and "attacker_tribute_summoned" open the window (the
# steps run in it, the attack stops there); "prompt" is a non-negating row that the controller is asked about in the
# pass-through; "if_prior" is a plain SK_CHANGE_LP that runs only when the step before it returned OK.
def _pg36_trap(**over) -> dict:
    entry = {"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
             "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}]}
    entry.update(over)
    return entry


PG36_RENDER_FLAGS = [
    (_pg36_trap(negates_attack=True, attacker_tribute_summoned=True),
     ("EFFECT_FLAG_WINDOW_ATTACK | EFFECT_FLAG_NEGATES_ATTACK | EFFECT_FLAG_ATTACKER_TRIBUTE",)),
    (_pg36_trap(prompt=True), ("EFFECT_FLAG_WINDOW_ATTACK | EFFECT_FLAG_WINDOW_PROMPT",)),
]
PG36_RENDER_TEXT = [
    (_pg36_trap(steps=[{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000, "if_prior": True}]),
     "EFFECT_LP_IF_PRIOR_FLAG, -1000"),
]
PG36_REJECTS = [
    (_pg36_trap(prompt=True, negates_attack=True), "prompt is for a row that does not negate"),
    (_pg36_trap(prompt=True, steps=[{"op": "SK_NEGATE_ATTACK"}]), "prompt cannot be used with SK_NEGATE_ATTACK"),
    (_pg36_trap(negates_attack=True, steps=[{"op": "SK_NEGATE_ATTACK"}]), "redundant with SK_NEGATE_ATTACK"),
    (_pg36_trap(prompt=False), "prompt must be true"),
    (_pg36_trap(attacker_tribute_summoned="yes"), "attacker_tribute_summoned must be true"),
    (_pg36_trap(kind="SPELL", trigger="ACTIVATE", prompt=True), "prompt is only for TRAP_ON_ATTACK"),
    (_pg36_trap(trigger="ACTIVATE", kind="TRAP", attacker_tribute_summoned=True), "only for TRAP_ON_ATTACK"),
    (_pg36_trap(steps=[{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000, "if_prior": "yes"}]),
     "if_prior must be true"),
    (_pg36_trap(steps=[{"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000, "cost": True, "if_prior": True}]),
     "only a Spell Card"),
]


def check_pg36_attack_window() -> None:
    """PG36: the attack-window keys and if_prior render their flags and encodings; every rejected shape raises."""
    for entry, flags in PG36_RENDER_FLAGS:
        rows, _ = build_registry_rows({"scripts": [entry], "effects": []})
        if len(rows) != 1 or any(flag not in rows[0].flags for flag in flags[0].split(" | ")):
            raise SystemExit(f"PG36 {entry} should carry {flags[0]}, got {[r.flags for r in rows]}")
    for entry, text in PG36_RENDER_TEXT:
        rendered = render_scripts_table([entry], "in-memory PG36 render")
        if text not in rendered:
            raise SystemExit(f"PG36 {entry['steps']} should render {text}")
    for entry, fragment in PG36_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG36 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG36 {entry}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG36 {entry} was accepted; it must be rejected")
    print(f"PG36 attack window ok ({len(PG36_RENDER_FLAGS) + len(PG36_RENDER_TEXT)} renders, {len(PG36_REJECTS)} rejections)")


def check_pg35_call_of_the_mummy() -> None:
    """PG35: the no_own_monster gate and the SPELL_IGNITION shape of Call of the Mummy render; every rejected shape raises."""
    for entry, text in PG35_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG35 render")
        if text not in rendered:
            raise SystemExit(f"PG35 {entry['steps']} should render {text}")
    for entry, fragment in PG35_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG35 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG35 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG35 {entry['steps']} was accepted; it must be rejected")
    print(f"PG35 call of the mummy ok ({len(PG35_RENDER_SAMPLES)} renders, {len(PG35_REJECTS)} rejections)")


def check_pg31_four_cards() -> None:
    """PG31: the Spell event_filter, the Trap activation negate, once_per_duel, both_gy_min and SK_SWAP_DECK_GRAVEYARD render;
    every rejected shape raises with its fragment."""
    for entry, text in PG31_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG31 render")
        if text not in rendered:
            raise SystemExit(f"PG31 {entry['cardId']} should render {text!r}")
    once_rows, _ = build_registry_rows({"scripts": [PG31_RENDER_SAMPLES[0][0]], "effects": []})
    if not any("EFFECT_FLAG_ONCE_PER_DUEL" in r.flags for r in once_rows):
        raise SystemExit("once_per_duel did not set EFFECT_FLAG_ONCE_PER_DUEL on the ACTIVATE row")
    for entry, fragment in PG31_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG31 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG31 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG31 {entry['cardId']} {fragment!r} was accepted; it must be rejected")
    print(f"PG31 four cards ok ({len(PG31_RENDER_SAMPLES)} renders, {len(PG31_REJECTS)} rejections)")


def check_pg30_four_cards() -> None:
    """PG30: the umi_on_field while, NO_BATTLE_DAMAGE_TO_CONTROLLER, the Spell equip triggers, to_opp_gy, copy SET on the
    turn-start trap, and SK_TIMED_GRANT render; every rejected shape raises with its fragment."""
    for entry, text in PG30_RENDER_SAMPLES:
        if entry["trigger"] == "RULE":
            # A RULE entry has no step table: its flag is in the RULE row table (sEffectRuleRows).
            rendered = "\n".join(render_rule_table([entry], {entry["cardId"]: 1}))
        else:
            rendered = render_scripts_table([entry], "in-memory PG30 render")
        # A while condition is numbered in the while table (its (kind, param) pairs), not in the step table.
        if text not in rendered and text not in str(while_table([entry])[0]):
            raise SystemExit(f"PG30 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG30_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG30 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG30 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG30 {entry['cardId']} {fragment!r} was accepted; it must be rejected")
    print(f"PG30 four cards ok ({len(PG30_RENDER_SAMPLES)} renders, {len(PG30_REJECTS)} rejections)")


def check_pg29_five_cards() -> None:
    """PG29: the SK_DECK_TO_TOP / or_hand_if / spell_kind / own_monster / optional_step / cancel_ends_row / SK_SWAP_ATK_DEF shapes
    render; every rejected shape raises with its fragment."""
    for entry, text in PG29_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG29 render")
        if text not in rendered:
            raise SystemExit(f"PG29 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG29_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG29 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG29 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG29 {entry['steps']} was accepted; it must be rejected")
    print(f"PG29 five cards ok ({len(PG29_RENDER_SAMPLES)} renders, {len(PG29_REJECTS)} rejections)")


def check_pg21_dice_locks() -> None:
    """PG21: the dice, timed lock and End Phase turn-player shapes render; every rejected shape raises with its fragment."""
    for entry, text in PG21_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG21 render")
        if text not in rendered:
            raise SystemExit(f"PG21 {entry['cardId']} should render {text}")
    for entry, fragment in PG21_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG21 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG21 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG21 {entry['steps']} was accepted; it must be rejected")
    print(f"PG21 dice and locks ok ({len(PG21_RENDER_SAMPLES)} renders, {len(PG21_REJECTS)} rejections)")


# GB1 (Gladiator Beast tag-out): the new op SK_RETURN_SELF_TO_DECK, the summon tag "summon_tag": "GB" (SK_SPECIAL_SUMMON from DECK),
# and the while keys self_summoned_by_gb and self_battled_this_turn. Each sample renders the text that must appear; each rejection
# raises with its fragment. The rows are the five cards' manifest rows (tools/effect_scripts_manifest.json).
_GB1_TAG_STEPS = [{"op": "SK_RETURN_SELF_TO_DECK"},
                  {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                   "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast", "except_self_name": True},
                   "summon_tag": "GB"}]
GB1_RENDER_SAMPLES = [
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_battled_this_turn": True}}, steps=_GB1_TAG_STEPS),
     "EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_battled_this_turn": True}}, steps=_GB1_TAG_STEPS),
     "EFFECT_SUMMON_TAG_GB"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="PERMANENT",
                 **{"while": {"self_summoned_by_gb": True}},
                 steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 2100, "mode": "SCAN", "this_card": True}]),
     "SUMMONED_BY_GB"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_MURMILLO", kind=None, trigger="ON_SUMMON", summon_mode="SPECIAL",
                 **{"while": {"self_summoned_by_gb": True}},
                 steps=[{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                         "filter": {"face_up_only": True}}]),
     "SUMMONED_BY_GB"),
]
GB1_REJECTS = [
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"},
                        {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "summon_tag": "XX"}]),
     "summon_tag must be"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"},
                        {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "summon_tag": "GB"}]),
     "summon_tag GB needs from DECK and count 1"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="PERMANENT",
                 **{"while": {"self_summoned_by_gb": False}},
                 steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 2100, "mode": "SCAN", "this_card": True}]),
     "takes true only"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_battled_this_turn": False}}, steps=[{"op": "SK_RETURN_SELF_TO_DECK"}]),
     "takes true only"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_LAQUARI", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK", "who": "SELF"}]),
     "unknown keys"),
]


# GB2 (Gladiator Beast skeleton rows, second batch): the composite while key, the summon tag at count 2, and the new
# while key self_special_summoned. Renders and rejections as GB1.
GB2_RENDER_SAMPLES = [
    (_pg25_entry(cardId="GLADIATOR_BEAST_SECUTOR", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_summoned_by_gb_and_battled": True}},
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"},
                        {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 2, "summon_tag": "GB",
                         "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast", "except_self_name": True}}]),
     "EFFECT_SUMMON_TAG_GB"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_SECUTOR", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_summoned_by_gb_and_battled": True}},
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"},
                        {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 2, "summon_tag": "GB",
                         "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast", "except_self_name": True}}]),
     "SUMMONED_BY_GB_AND_BATTLED"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_ALEXANDER", kind=None, trigger="RULE", rules=["IMMUNE_TO_SPELLS"],
                 steps=None, **{"while": {"self_special_summoned": True}}),
     "SELF_SPECIAL_SUMMONED"),
]
GB2_REJECTS = [
    (_pg25_entry(cardId="GLADIATOR_BEAST_SECUTOR", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"},
                        {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 3, "summon_tag": "GB"}]),
     "summon_tag GB needs from DECK and count 1 or 2"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_TORAX", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_summoned_by_gb_and_battled": False}},
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"}]),
     "takes true only"),
    (_pg25_entry(cardId="GLADIATOR_BEAST_TORAX", kind=None, trigger="ON_END_OF_BATTLE_PHASE", optional=True,
                 **{"while": {"self_summoned_by_gb_and_battled": True, "self_battled_this_turn": True}},
                 steps=[{"op": "SK_RETURN_SELF_TO_DECK"}]),
     "takes exactly one key"),
]


def check_gb2_shapes() -> None:
    """GB2: the composite and self_special_summoned while keys and summon_tag count 2 render; the rejected shapes raise."""
    for entry, text in GB2_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory GB2 render")
        if text not in rendered and text not in str(while_table([entry])[0]):
            raise SystemExit(f"GB2 {entry['cardId']} should render {text!r}")
    for entry, fragment in GB2_REJECTS:
        try:
            render_scripts_table([entry], "in-memory GB2 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"GB2 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"GB2 {entry['cardId']} was accepted; it must be rejected: {entry['steps']}")
    print(f"GB2 Gladiator Beast skeleton rows ok ({len(GB2_RENDER_SAMPLES)} renders, {len(GB2_REJECTS)} rejections)")

# B3 (Flare / Air Neos, Thunder End Dragon, Snake Rain): SK_RETURN_TO_EXTRA_DECK "this_card" on an ON_END_PHASE "turn": "BOTH" monster row,
# SK_DETACH_MATERIAL (the IGNITION cost), SK_SEND_FROM_DECK (pick, exact count from the Deck), and SK_STAT_DELTA "amount": {"from": "LP_DIFF"}
# (a SCAN on the source, while lp_lower). Each rejected shape raises with its fragment.
B3_RENDER_SAMPLES = [
    (_pg25_entry(cardId="ELEMENTAL_HERO_FLARE_NEOS", kind=None, trigger="ON_END_PHASE",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "this_card": True}]),
     "EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK"),
    (_pg25_entry(cardId="ELEMENTAL_HERO_AIR_NEOS", kind=None, trigger="PERMANENT", **{"while": {"lp_lower": True}},
                 steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "LP_DIFF"}, "mode": "SCAN", "this_card": True}]),
     "EFFECT_STAT_DELTA_AMOUNT_LP_DIFF"),
    (_pg25_entry(cardId="THUNDER_END_DRAGON", kind=None, trigger="IGNITION",
                 steps=[{"op": "SK_DETACH_MATERIAL", "count": 1},
                        {"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
                         "filter": {"card_kind": "MONSTER", "exclude_self": True}, "may_be_empty": True}]),
     "EFFECT_SCRIPT_SK_DETACH_MATERIAL"),
    (_pg25_entry(cardId="SNAKE_RAIN", trigger="ACTIVATE",
                 steps=[{"op": "SK_SEND_FROM_DECK", "who": "SELF", "count": 4, "pick": True,
                         "filter": {"card_kind": "MONSTER", "type": "REPTILE"}}]),
     "EFFECT_SCRIPT_SK_SEND_FROM_DECK"),
]
B3_REJECTS = [
    (_pg25_entry(cardId="THUNDER_END_DRAGON", kind=None, trigger="IGNITION", steps=[{"op": "SK_DETACH_MATERIAL", "count": 2}]),
     "SK_DETACH_MATERIAL"),
    (_pg25_entry(cardId="THUNDER_END_DRAGON", kind=None, trigger="ACTIVATE", steps=[{"op": "SK_DETACH_MATERIAL", "count": 1}]),
     "needs kind SPELL or TRAP"),
    (_pg25_entry(cardId="SNAKE_RAIN", trigger="ACTIVATE",
                 steps=[{"op": "SK_SEND_FROM_DECK", "who": "SELF", "count": 4, "filter": {"card_kind": "MONSTER"}}]),
     "pick"),
    (_pg25_entry(cardId="ELEMENTAL_HERO_AIR_NEOS", kind=None, trigger="PERMANENT",
                 steps=[{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "LP_DIFF"}, "mode": "LASTING", "this_card": True}]),
     "LP_DIFF needs stat ATK, mode SCAN"),
    (_pg25_entry(cardId="ELEMENTAL_HERO_FLARE_NEOS", kind=None, trigger="ON_END_PHASE", turn="BOTH",
                 steps=[{"op": "SK_RETURN_TO_EXTRA_DECK", "this_card": True}]),
     "turn BOTH needs kind SPELL or TRAP"),
]


# INF5 (Set from the Deck, Pot of Avarice / Rinyan Graveyard return): SK_SET_FROM_DECK (a filter, the controller's Deck) and SK_RETURN_TO_DECK
# zone GRAVEYARD (a pick of an exact count, who SELF, a filter). Each rejected shape raises with its fragment.
INF5_RENDER_SAMPLES = [
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE",
                 steps=[{"op": "SK_SET_FROM_DECK", "filter": {"card_kind": "SPELL", "name_contains": "Dark Magic"}}]),
     "EFFECT_SCRIPT_SK_SET_FROM_DECK"),
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "GRAVEYARD", "count": 5, "pick": True,
                         "filter": {"card_kind": "MONSTER"}}]),
     "EFFECT_SCRIPT_SK_RETURN_TO_DECK"),
]
INF5_REJECTS = [
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE",
                 steps=[{"op": "SK_SET_FROM_DECK", "who": "OPP", "filter": {"card_kind": "SPELL"}}]),
     "unknown keys"),
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE", steps=[{"op": "SK_SET_FROM_DECK"}]),
     "missing keys ['filter']"),
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "GRAVEYARD", "count": 6, "pick": True,
                         "filter": {"card_kind": "MONSTER"}}]),
     "exact count 1..5"),
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "GRAVEYARD", "count": 1,
                         "filter": {"card_kind": "MONSTER"}}]),
     "zone GRAVEYARD needs pick true"),
    (_pg25_entry(cardId="SKELETON_SAMPLE", trigger="ACTIVATE",
                 steps=[{"op": "SK_RETURN_TO_DECK", "who": "OPP", "zone": "GRAVEYARD", "count": 1, "pick": True,
                         "filter": {"card_kind": "MONSTER"}}]),
     "needs who SELF"),
]


def check_inf5_shapes() -> None:
    """INF5: SK_SET_FROM_DECK and the Graveyard return render; each rejected shape raises with its fragment."""
    for entry, text in INF5_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory INF5 render")
        if text not in rendered:
            raise SystemExit(f"INF5 should render {text!r}")
    for entry, fragment in INF5_REJECTS:
        try:
            render_scripts_table([entry], "in-memory INF5 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"INF5 {entry['steps']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"INF5 was accepted; it must be rejected: {entry['steps']}")
    print(f"INF5 Set from Deck and Graveyard return ok ({len(INF5_RENDER_SAMPLES)} renders, {len(INF5_REJECTS)} rejections)")

def check_b3_shapes() -> None:
    """B3: the this_card Extra Deck return, the detach cost, the send from Deck and the LP_DIFF amount render; each rejected shape raises."""
    for entry, text in B3_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory B3 render")
        if text not in rendered:
            raise SystemExit(f"B3 {entry['cardId']} should render {text!r}")
    for entry, fragment in B3_REJECTS:
        try:
            render_scripts_table([entry], "in-memory B3 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"B3 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"B3 {entry['cardId']} was accepted; it must be rejected: {entry['steps']}")
    print(f"B3 Extra Deck return, detach, send from Deck and LP_DIFF ok ({len(B3_RENDER_SAMPLES)} renders, {len(B3_REJECTS)} rejections)")


def check_gb1_shapes() -> None:
    """GB1: the tag-out op, the summon tag and the two new while keys render; each rejected shape raises with its fragment."""
    for entry, text in GB1_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory GB1 render")
        if text not in rendered and text not in str(while_table([entry])[0]):
            raise SystemExit(f"GB1 {entry['cardId']} should render {text!r}")
    for entry, fragment in GB1_REJECTS:
        try:
            render_scripts_table([entry], "in-memory GB1 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"GB1 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"GB1 {entry['cardId']} was accepted; it must be rejected: {entry['steps']}")
    print(f"GB1 Gladiator Beast tag-out ok ({len(GB1_RENDER_SAMPLES)} renders, {len(GB1_REJECTS)} rejections)")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--manifest", type=Path, default=MANIFEST)
    ap.add_argument("--out", type=Path, default=OUT)
    ap.add_argument("--registry-out", type=Path, default=OUT_REGISTRY)
    ap.add_argument("--check-skeleton-sample", action="store_true",
                    help="render an in-memory SK_ sample and exit; writes no files")
    args = ap.parse_args()
    if args.check_skeleton_sample:
        return check_skeleton_sample()
    generate(args.manifest, args.out, args.registry_out)
    return 0



# PG42 (Forced Requisition, Guardian Eatos, Deck Destruction Virus): the new ops and shapes. Each sample renders the row text that
# must appear; each rejection raises with its fragment. Gravekeeper's Watcher is deferred (no entry).
PG42_RENDER_SAMPLES = [
    ({"cardId": "FORCED_REQUISITION", "kind": "TRAP", "trigger": "TRAP_ON_MY_DISCARD", "stays_on_field": True,
      "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": "EVENT", "pick": True, "picker": "OPP"}]},
     "EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_OPP, ((0 | EFFECT_STEP_PICK) | EFFECT_STEP_PICKER_OPP), EFFECT_COUNT_EVENT"),
    ({"cardId": "GUARDIAN_EATOS", "trigger": "IGNITION",
      "steps": [{"op": "SK_SEND_LINKED_EQUIP_TO_GY"},
                {"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 3, "pick": True,
                 "filter": {"card_kind": "MONSTER"}},
                {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "PRIOR", "mul": 500}, "mode": "UNTIL_EOT",
                 "this_card": True}]},
     "{ EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY, 0, 0, 0, 0, 0 }"),
    ({"cardId": "DECK_DESTRUCTION_VIRUS", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TRIBUTE", "count": 1, "pick": True,
                 "filter": {"card_kind": "MONSTER", "attribute": "SHADOW", "atk_min": 2000}},
                {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": "ALL", "may_be_empty": True,
                 "filter": {"card_kind": "MONSTER", "atk_max": 1500}},
                {"op": "SK_DESTROY", "who": "OPP", "zone": "HAND", "count": "ALL", "may_be_empty": True,
                 "filter": {"card_kind": "MONSTER", "atk_max": 1500}},
                {"op": "SK_TIMED_WATCH", "who": "OPP", "turns": 3, "atk_max": 1500}]},
     "{ EFFECT_SCRIPT_SK_TIMED_WATCH, EFFECT_WHO_OPP, 0, 3, 1500, 0 }"),
]

PG42_REJECTS = [
    ({"cardId": "FORCED_REQUISITION", "kind": "TRAP", "trigger": "TRAP_ON_MY_DISCARD", "stays_on_field": True,
      "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": "EVENT", "pick": True}]},
     "count EVENT needs who OPP, pick true and picker OPP"),
    ({"cardId": "FORCED_REQUISITION", "kind": "TRAP", "trigger": "TRAP_ON_MY_DISCARD",
      "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": "EVENT", "pick": True, "picker": "OPP"}]},
     "TRAP_ON_MY_DISCARD needs stays_on_field true"),
    ({"cardId": "FORCED_REQUISITION", "kind": "TRAP", "trigger": "ACTIVATE", "stays_on_field": True,
      "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": "EVENT", "pick": True, "picker": "OPP"}]},
     "count EVENT is only for TRAP_ON_MY_DISCARD"),
    ({"cardId": "FORCED_REQUISITION", "kind": "TRAP", "trigger": "TRAP_ON_MY_DISCARD", "stays_on_field": True,
      "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 252, "pick": True, "picker": "OPP"}]},
     "an SK_DISCARD count must be below 252"),
    ({"cardId": "GUARDIAN_EATOS", "trigger": "IGNITION",
      "steps": [{"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 6, "pick": True}]},
     "a Graveyard pick needs count 1..5"),
    ({"cardId": "GUARDIAN_EATOS", "trigger": "IGNITION",
      "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "PRIOR", "mul": 500}, "mode": "UNTIL_EOT",
                 "this_card": True}]},
     "amount PRIOR needs a card-acting step before it"),
    ({"cardId": "GUARDIAN_EATOS", "trigger": "IGNITION",
      "steps": [{"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 1},
                {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "PRIOR", "mul": 500}, "mode": "SCAN",
                 "this_card": True}]},
     "amount PRIOR is not for mode SCAN"),
    ({"cardId": "GUARDIAN_EATOS", "trigger": "IGNITION",
      "steps": [{"op": "SK_SEND_LINKED_EQUIP_TO_GY"}, {"op": "SK_SEND_LINKED_EQUIP_TO_GY"}]},
     "first step, at most one"),
    ({"cardId": "GUARDIAN_EATOS", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_SEND_LINKED_EQUIP_TO_GY"}]},
     "needs trigger IGNITION"),
    ({"cardId": "DECK_DESTRUCTION_VIRUS", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TIMED_WATCH", "who": "SELF", "turns": 3, "atk_max": 1500}]},
     "who must be OPP"),
    ({"cardId": "DECK_DESTRUCTION_VIRUS", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_TIMED_WATCH", "who": "OPP", "turns": 0, "atk_max": 1500}]},
     "turns must be an integer in 1..255"),
    ({"cardId": "DECK_DESTRUCTION_VIRUS", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "HAND", "count": 1}]},
     "zone HAND needs count ALL"),
    ({"cardId": "DECK_DESTRUCTION_VIRUS", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "HAND", "count": "ALL", "pick": True}]},
     "zone HAND needs count ALL"),
]


def check_pg42_four_cards() -> None:
    """PG42: the Forced Requisition, Guardian Eatos and Deck Destruction Virus shapes render their rows; each rejected shape raises
    with its fragment; the discard trigger's row carries the ON_DISCARD event with PER_COPY and STAYS_ON_FIELD."""
    for entry, text in PG42_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG42 render")
        if text not in rendered:
            raise SystemExit(f"PG42 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG42_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG42 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG42 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG42 {entry['cardId']} was accepted; it must be rejected: {entry['steps']}")
    rows, _ = build_registry_rows({"scripts": [PG42_RENDER_SAMPLES[0][0]], "effects": []})
    if len(rows) != 1 or rows[0].code != "EFFECT_EVENT_ON_DISCARD" or "EFFECT_FLAG_PER_COPY" not in rows[0].flags \
            or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags:
        raise SystemExit(f"PG42 discard trap row is wrong: {[(r.code, r.flags) for r in rows]}")
    print(f"PG42 four cards ok ({len(PG42_RENDER_SAMPLES)} renders, {len(PG42_REJECTS)} rejections)")


# PG43 (Imperial Order): the ON_STANDBY upkeep (SK_PAY_OR_DESTROY_SELF), the TRAP_ON_OPP_SPELL activation (stays_on_field, no steps)
# and the NEGATE_SPELL_EFFECTS RULE row. Skill Drain (deferred) and Soul Exchange have no shapes here.
PG43_RENDER_SAMPLES = [
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ON_STANDBY",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 700}]},
     "{ EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF, EFFECT_WHO_SELF, 0, 0, 700, 0 }"),
]

PG43_REJECTS = [
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 700}]},
     "needs trigger ON_STANDBY"),
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ON_STANDBY",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "OPP", "amount": 700}]},
     "who must be SELF"),
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ON_STANDBY",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 0}]},
     "amount must be an integer in 1..32767"),
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ON_STANDBY",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 40000}]},
     "amount must be an integer in 1..32767"),
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ON_STANDBY",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 700, "optional": True}]},
     "unknown keys"),
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "ON_STANDBY",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF"}]},
     "missing keys"),
    ({"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "TRAP_ON_OPP_SPELL",
      "steps": [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 700}]},
     "needs trigger ON_STANDBY"),
]


def check_pg43_shapes() -> None:
    """PG43: the Imperial Order shapes render their rows; each rejected shape raises with its fragment; the NEGATE_SPELL_EFFECTS
    flag is a global flag of a Trap (no grant) and is refused on a monster."""
    for entry, text in PG43_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG43 render")
        if text not in rendered:
            raise SystemExit(f"PG43 render lacks {text!r}")
    for entry, fragment in PG43_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG43 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG43 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG43 {entry['cardId']} was accepted; it must be rejected: {entry['steps']}")
    rows, _ = build_registry_rows({"scripts": [{"cardId": "IMPERIAL_ORDER", "kind": "TRAP", "trigger": "TRAP_ON_OPP_SPELL",
                                                "stays_on_field": True, "steps": []}], "effects": []})
    if len(rows) != 1 or rows[0].code != "EFFECT_EVENT_ON_CARD_ACTIVATE" or "EFFECT_FLAG_STAYS_ON_FIELD" not in rows[0].flags:
        raise SystemExit(f"PG43 Imperial Order activation row is wrong: {[(r.code, r.flags) for r in rows]}")
    rule = render_rule_table([{"cardId": "IMPERIAL_ORDER", "trigger": "RULE", "rules": ["NEGATE_SPELL_EFFECTS"]}],
                             {"IMPERIAL_ORDER": 1})
    if "EFFECT_RULE_NEGATE_SPELL_EFFECTS" not in "\n".join(rule):
        raise SystemExit(f"PG43 NEGATE_SPELL_EFFECTS row not rendered: {rule}")
    try:
        render_rule_table([{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["NEGATE_SPELL_EFFECTS"]}],
                          {"SUMMONED_SKULL": 2})
    except SystemExit as exc:
        if "NEGATE_SPELL_EFFECTS" not in str(exc) and "global" not in str(exc):
            raise SystemExit(f"PG43 monster NEGATE message lacks its reason: {exc}")
    else:
        raise SystemExit("PG43 NEGATE_SPELL_EFFECTS on a monster was accepted; it must be rejected")
    print(f"PG43 Imperial Order ok ({len(PG43_RENDER_SAMPLES)} renders, {len(PG43_REJECTS)} rejections)")


# PG44 (Pandemonium, Double Spell): the RULE row, the ON_ANY_SENT_TO_GY row (event_filter, from / cause, decider EVENT_OWNER, level_lt_last),
# the two ACTIVATE steps (SK_REVERT_FIELD, SK_COPY_SPELL_FROM_OPP_GY) and the SK_DISCARD before the copy.
PG44_RENDER_SAMPLES = [
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
      "steps": [{"op": "SK_DESTROY", "who": "BOTH", "zone": "SPELL_TRAP", "count": "ALL",
                 "filter": {"card_kind": "SPELL", "spell_kind": "FIELD", "exclude_self": True}}, {"op": "SK_REVERT_FIELD"}]},
     "{ EFFECT_SCRIPT_SK_REVERT_FIELD, 0, 0, 0, 0, 0 }"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY", "from": "FIELD", "cause": "EFFECT", "optional": True,
      "decider": "EVENT_OWNER", "event_filter": {"card_kind": "MONSTER", "name_contains": "Archfiend"},
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "name_contains": "Archfiend", "level_lt_last": True}}]},
     "EFFECT_SCRIPT_SK_SEARCH"),
    ({"cardId": "DOUBLE_SPELL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True, "filter": {"card_kind": "SPELL"}},
                {"op": "SK_COPY_SPELL_FROM_OPP_GY"}]},
     "{ EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY, 0, 0, 0, 0, 0 }"),
]

PG44_REJECTS = [
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_STANDBY", "steps": [{"op": "SK_REVERT_FIELD"}]},
     "SK_REVERT_FIELD needs an ACTIVATE SPELL entry"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [{"op": "SK_REVERT_FIELD", "who": "SELF"}]},
     "unknown keys"),
    ({"cardId": "DOUBLE_SPELL", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [{"op": "SK_COPY_SPELL_FROM_OPP_GY"}]},
     "needs a picked SK_DISCARD (count 1) before it"),
    ({"cardId": "DOUBLE_SPELL", "kind": "SPELL", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "filter": {"card_kind": "SPELL"}}, {"op": "SK_COPY_SPELL_FROM_OPP_GY"}]},
     "needs a picked SK_DISCARD (count 1) before it"),
    ({"cardId": "DOUBLE_SPELL", "kind": "TRAP", "trigger": "ACTIVATE",
      "steps": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True, "filter": {"card_kind": "SPELL"}},
                {"op": "SK_COPY_SPELL_FROM_OPP_GY"}]},
     "needs an ACTIVATE SPELL entry"),
    ({"cardId": "PANDEMONIUM", "kind": "TRAP", "trigger": "ON_ANY_SENT_TO_GY", "optional": True, "decider": "EVENT_OWNER",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "level_lt_last": True}}]},
     "ON_ANY_SENT_TO_GY needs kind SPELL"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY", "decider": "EVENT_OWNER",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "level_lt_last": True}}]},
     "decider EVENT_OWNER needs trigger ON_ANY_SENT_TO_GY with optional true"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_SENT_TO_GY", "optional": True, "decider": "EVENT_OWNER",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER"}}]},
     "decider EVENT_OWNER needs trigger ON_ANY_SENT_TO_GY"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY", "cause": "EFFECT", "optional": True,
      "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "filter": {"card_kind": "MONSTER", "level_lt_last": True}}]},
     "level_lt_last is only for SK_SEARCH"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "SPELL", "level_lt_last": True}}]},
     "level_lt_last needs card_kind MONSTER"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "level_lt_last": False}}]},
     "level_lt_last must be true"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "level_lt_last": True, "level_rel_last": 1}}]},
     "level_rel_last is only for SK_SPECIAL_SUMMON"),
    ({"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SPELL", "from": "FIELD",
      "steps": [{"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER"}}]},
     "from / cause are only for"),
]


def check_pg44_shapes() -> None:
    """PG44: the Pandemonium and Double Spell rows render (the RULE flag, the sent-to-GY row, the copy op); each rejected shape raises
    with its fragment; NO_ARCHFIEND_UPKEEP is a global flag of a Spell or Trap, refused on a monster."""
    for entry, text in PG44_RENDER_SAMPLES:
        rendered = render_scripts_table([entry], "in-memory PG44 render")
        if text not in rendered:
            raise SystemExit(f"PG44 {entry['cardId']} should render {text!r}")
    for entry, fragment in PG44_REJECTS:
        try:
            render_scripts_table([entry], "in-memory PG44 rejection")
        except SystemExit as exc:
            if fragment not in str(exc):
                raise SystemExit(f"PG44 {entry['cardId']}: message {exc} lacks {fragment!r}")
            continue
        raise SystemExit(f"PG44 {entry['cardId']} was accepted; it must be rejected: {entry['steps']}")
    rows, _ = build_registry_rows({"scripts": [{"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": "ON_ANY_SENT_TO_GY",
                                                "from": "FIELD", "cause": "EFFECT", "optional": True, "decider": "EVENT_OWNER",
                                                "steps": [{"op": "SK_SEARCH", "count": 1,
                                                           "filter": {"card_kind": "MONSTER", "level_lt_last": True}}]}],
                                   "effects": []})
    if len(rows) != 1 or rows[0].code != "EFFECT_EVENT_ON_SENT_TO_GY" or "EFFECT_FLAG_OPTIONAL_EVENT_DECIDER" not in rows[0].flags \
            or "EFFECT_FLAG_OPTIONAL" not in rows[0].flags:
        raise SystemExit(f"PG44 Pandemonium search row is wrong: {[(r.code, r.flags) for r in rows]}")
    rule = render_rule_table([{"cardId": "PANDEMONIUM", "trigger": "RULE", "rules": ["NO_ARCHFIEND_UPKEEP"]}], {"PANDEMONIUM": 1})
    if "EFFECT_RULE_NO_ARCHFIEND_UPKEEP" not in "\n".join(rule):
        raise SystemExit(f"PG44 NO_ARCHFIEND_UPKEEP row not rendered: {rule}")
    try:
        render_rule_table([{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["NO_ARCHFIEND_UPKEEP"]}], {"SUMMONED_SKULL": 2})
    except SystemExit as exc:
        if "global" not in str(exc) and "NO_ARCHFIEND_UPKEEP" not in str(exc):
            raise SystemExit(f"PG44 monster NO_ARCHFIEND_UPKEEP message lacks its reason: {exc}")
    else:
        raise SystemExit("PG44 NO_ARCHFIEND_UPKEEP on a monster was accepted; it must be rejected")
    print(f"PG44 Pandemonium and Double Spell ok ({len(PG44_RENDER_SAMPLES)} renders, {len(PG44_REJECTS)} rejections)")


if __name__ == "__main__":
    sys.exit(main())

