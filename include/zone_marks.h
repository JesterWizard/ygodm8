#ifndef GUARD_ZONE_MARKS_H
#define GUARD_ZONE_MARKS_H

#include "global.h"
#include "duel.h"

/*
 * Per-board-cell marker bits. See documentation/ram-map.md ("Per-zone marker bits") for the owner table.
 *
 * struct DuelCard.unk4 is a value field: the base game writes 2 for a face-up Special Summon, and custom cards keep
 * values in it (Arcana Force coin, Venom Counters, Spell Counters, linked columns on spells and traps, ...). Marker bits
 * do not belong there, because one card's bit reads as another card's value or bit. The one bit still kept in unk4 is
 * DUEL_UNK4_EFFECTS_NEGATED on a monster cell. Many on-summon gates test `unk4 != 0`, and a negated monster must fail
 * them. Write it only through ZoneMarks_NegateUntilTurnEnd / ZoneMarks_NegatePermanently.
 *
 * Every other marker is one bit of gZoneMarks[fixed row][column] (EWRAM, asm/ram_map_ewram.s), one u32 per fixed board
 * cell (rows OPPONENT_BACKROW..PLAYER_BACKROW). Each bit has a single meaning. The owners are listed beside it.
 * A mark is cleared when its cell is cleared (ClearZone) and when a monster is placed in the cell (InitMonsterZone).
 * All marks are cleared at duel start (InitBoard). A hand placement that moves a monster between cells carries its marks.
 * The AI simulation saves and restores them with gDuel.
 */
#define DUEL_UNK4_EFFECTS_NEGATED 0x80

/* Battle position / attack restrictions. */
#define ZONE_MARK_CANNOT_CHANGE_POSITION     (1u << 0)  /* Amazoness Willpower, Reptilianne Medusa (Duel_ZoneCannotChangeBattlePosition) */
#define ZONE_MARK_MUST_ATTACK                (1u << 1)  /* Gladiator Naumachia, Amazoness Willpower (no reader yet) */
#define ZONE_MARK_CANNOT_ATTACK_THIS_TURN    (1u << 2)  /* BEAUD, Venom Snake, Venom Boa (cannot_attack_this_turn.c) */
#define ZONE_MARK_DOOM_LORD_CANNOT_ATTACK    (1u << 3)  /* Destiny HERO - Doom Lord */
#define ZONE_MARK_GLOW_NEOS_CANNOT_ATTACK    (1u << 4)  /* Elemental HERO Glow Neos */
#define ZONE_MARK_GLOW_NEOS_DIRECT_ATTACK    (1u << 5)  /* Elemental HERO Glow Neos */
#define ZONE_MARK_MAGNEN_BAR_NO_ATTACK       (1u << 6)  /* Morphtronic Magnen Bar */
#define ZONE_MARK_ANDRO_SPHINX_NO_ATTACK     (1u << 7)  /* Andro Sphinx: cannot attack the turn it is Summoned (no reader yet) */
#define ZONE_MARK_LIGER_KING_NO_ATTACK       (1u << 8)  /* Amazoness Pet Liger King (isLocked enforces it) */
#define ZONE_MARK_MALICIOUS_BANE_ATTACK_LOCK (1u << 9)  /* Evil HERO Malicious Bane attack restriction (no reader yet) */
#define ZONE_MARK_NO_BATTLE_PHASE            (1u << 10) /* Destiny End Dragoon, Ancient Fairy Dragon (no reader yet) */
#define ZONE_MARK_SCHISM_NO_DIRECT_ATTACK    (1u << 11) /* Shaddoll Schism Fusion: cannot attack directly (no reader yet) */
#define ZONE_MARK_AG_PIERCE                  (1u << 12) /* Ancient Gear Tanker */

/* Protection. */
#define ZONE_MARK_AEGIS_PROTECT              (1u << 13) /* Aegis of the Ocean Dragon Lord: until End Phase (no reader yet) */
#define ZONE_MARK_DUSKTOPIA_PROTECT          (1u << 14) /* Destiny HERO - Dusktopia */
#define ZONE_MARK_WENDIGO_BATTLE_PROTECT     (1u << 15) /* El Shaddoll Wendigo */
#define ZONE_MARK_AZURE_EYES_PROTECT         (1u << 16) /* Azure-Eyes Silver Dragon (cleared at End Phase) */
#define ZONE_MARK_AG_DUEL_PROTECT            (1u << 17) /* Ancient Gear Duel: Golem protection (no reader yet) */
#define ZONE_MARK_MEDUSA_SHIELD_PROTECT      (1u << 18) /* Gladiator Beast's Medusa Shield */

/* Summon / battle history and owner links. */
#define ZONE_MARK_AG_DUEL_MENTIONER          (1u << 19) /* Ancient Gear Duel: mentioner stand-in (no reader yet) */
#define ZONE_MARK_GB_BATTLED                 (1u << 20) /* Gladiator Beast battled this Battle Phase */
#define ZONE_MARK_GB_TAG_SUMMONED            (1u << 21) /* Gladiator Beast Special Summoned by a tag-out */
#define ZONE_MARK_WICKED_AVATAR_LOCK_ARMED   (1u << 22) /* The Wicked Avatar */
#define ZONE_MARK_TUNER_STAND_IN             (1u << 23) /* Morphtronic Earfon, Aromage Laurel: Tuner this turn (no reader yet) */
#define ZONE_MARK_DREAMER_LEAVE_BANISH       (1u << 24) /* Destiny HERO - Dreamer: banish when it leaves the field */
#define ZONE_MARK_RESCUE_END_PHASE           (1u << 25) /* Rescue-style summons destroyed in the End Phase (rescue_end_phase.c) */
#define ZONE_MARK_NORDEN_COMPANION           (1u << 26) /* Elder Entity Norden: banish when Norden leaves */
#define ZONE_MARK_DARIUS_COMPANION           (1u << 27) /* Gladiator Beast Darius: shuffle into the Deck when Darius leaves */
#define ZONE_MARK_MUCUS_YOLK_PENDING         (1u << 28) /* Mucus Yolk: dealt battle damage, gain a stack next Standby */

/* Negation lifetime (with DUEL_UNK4_EFFECTS_NEGATED on monster cells). */
#define ZONE_MARK_NEGATED_UNTIL_TURN_END     (1u << 29) /* negations cleared at the turn boundary */
#define ZONE_MARK_NEGATED_PERMANENT          (1u << 30) /* negations that last while the monster stays in its cell */
/* Bit 31 is free. */

#define ZONE_MARK_ROWS 4

extern u32 gZoneMarks[ZONE_MARK_ROWS][MAX_ZONES_IN_ROW];
/* Ojama King: the opponent's columns it locked (bits 0-4), kept on the King's own cell. */
extern u8 gZoneMarkCols[ZONE_MARK_ROWS][MAX_ZONES_IN_ROW];

/* Readers return 0/FALSE for NULL, an empty cell and any zone outside the four fixed board rows. */
u32 ZoneMarks_Get(const struct DuelCard *zone);
u8 ZoneMarks_Has(const struct DuelCard *zone, u32 mask);
/* Writers are no-ops for NULL and zones outside the board. */
void ZoneMarks_Set(const struct DuelCard *zone, u32 mask);
void ZoneMarks_Clear(const struct DuelCard *zone, u32 mask);
/* Clears mask on every board cell. */
void ZoneMarks_ClearEverywhere(u32 mask);
/* Clears every mark and the column payload of one cell / of the whole board. */
void ZoneMarks_ResetZone(const struct DuelCard *zone);
void ZoneMarks_ResetAll(void);
/* Carry marks when a monster moves between cells (read before the source cell is cleared). */
u32 ZoneMarks_GetRaw(const struct DuelCard *zone);
u8 ZoneMarks_GetColsRaw(const struct DuelCard *zone);
void ZoneMarks_Put(const struct DuelCard *zone, u32 marks, u8 cols);

u8 ZoneMarks_GetCols(const struct DuelCard *zone);
void ZoneMarks_AddCols(const struct DuelCard *zone, u8 cols);

/* Negation stand-ins. Monster cells get DUEL_UNK4_EFFECTS_NEGATED as well. Other cells only get the lifetime mark. */
void ZoneMarks_NegateUntilTurnEnd(struct DuelCard *zone);
void ZoneMarks_NegatePermanently(struct DuelCard *zone);
u8 ZoneMarks_IsNegated(const struct DuelCard *zone);
/* Turn boundary: ends every until-turn-end negation that no permanent negation also covers. */
void ZoneMarks_ClearTurnNegations(void);

/* AI simulation snapshot (ai_simulation_hooks.c). */
void ZoneMarks_SaveForAiSim(void);
void ZoneMarks_RestoreForAiSim(void);

#endif /* GUARD_ZONE_MARKS_H */
