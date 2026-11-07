#ifndef GUARD_EFFECT_SYNCHRO_RECORD_H
#define GUARD_EFFECT_SYNCHRO_RECORD_H

#include "global.h"

struct DuelCard;
struct EffectLastCard;

/* DT8b (De-Synchro): the materials of the Synchro Monster in each fixed monster cell, written by SynchroDuel_Execute right after the
 * summon. gSynchroMaterialRecord[row][col] (asm/ram_map_ewram.s, 2 x 5 x 12 bytes, row 0 = player monster row, AI-backed):
 * cardIds[] the material card ids (the cards sent from the field), count (0..SYNCHRO_MAX_SOURCES), owner the fixed duelist that
 * summoned it (DUEL_PLAYER / DUEL_OPPONENT, 0xFF with no record). A cell is cleared with the monster (ClearZone), at duel start,
 * and when a control change moves the monster (Duel_TakeControlZone, Duel_SwapControlZones): a record never follows a monster. */
#define SYNCHRO_RECORD_MAX_MATERIALS 5

struct SynchroMaterialRecord {
  u16 cardIds[SYNCHRO_RECORD_MAX_MATERIALS];
  u8 count;
  u8 owner;
};

extern struct SynchroMaterialRecord gSynchroMaterialRecord[2][MAX_ZONES_IN_ROW];

/* The Synchro Summon wrote the materials of the monster now in zone (count 0..5, fixedOwner the summoner). Zones that are not a
 * fixed monster cell are ignored. */
void EffectSynchroRecord_Write(const struct DuelCard *zone, const u16 *cardIds, u8 count, u8 fixedOwner);
/* The cell is cleared, or its monster moved: its record goes. */
void EffectSynchroRecord_Clear(const struct DuelCard *zone);
/* Duel start (InitBoard): every record goes. */
void EffectSynchroRecord_ResetAll(void);
/* The record of zone, or NULL when the cell has none. */
const struct SynchroMaterialRecord *EffectSynchroRecord_Of(const struct DuelCard *zone);
/* Copies the record of zone (if any) into the LAST CARD storage: last->materials, materialCount, materialOwner. Called while the
 * zone still holds the card (before it is returned or sent). */
void EffectSynchroRecord_NoteInLastCard(const struct DuelCard *zone, struct EffectLastCard *last);

#endif /* GUARD_EFFECT_SYNCHRO_RECORD_H */
