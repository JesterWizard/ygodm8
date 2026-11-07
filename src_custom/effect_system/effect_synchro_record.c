#include "global.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"
#include "effect_synchro_record.h"

/* DT8b (De-Synchro): the Synchro material record per fixed monster cell (include/effect_synchro_record.h). A cell is found through
 * the fixed monster rows, so a zone pointer from gTurnZones and from gFixedZones is the same object (as effect_cell_gb.c does). A
 * zone that is not a fixed monster cell (a Spell & Trap zone, a hand slot, NULL) has no record. */

static u8 RecordCellOf(const struct DuelCard *zone, u8 *outRow, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outRow = 0;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outRow = 1;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

static void ClearRecord(struct SynchroMaterialRecord *rec)
{
  u8 i;

  for (i = 0; i < SYNCHRO_RECORD_MAX_MATERIALS; i++)
    rec->cardIds[i] = CARD_NONE;
  rec->count = 0;
  rec->owner = 0xFF;
}

void EffectSynchroRecord_Write(const struct DuelCard *zone, const u16 *cardIds, u8 count, u8 fixedOwner)
{
  struct SynchroMaterialRecord *rec;
  u8 row;
  u8 col;
  u8 i;

  if (cardIds == NULL || count > SYNCHRO_RECORD_MAX_MATERIALS || !RecordCellOf(zone, &row, &col))
    return;

  rec = &gSynchroMaterialRecord[row][col];
  ClearRecord(rec);
  for (i = 0; i < count; i++)
    rec->cardIds[i] = cardIds[i];
  rec->count = count;
  rec->owner = fixedOwner;
}

void EffectSynchroRecord_Clear(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (!RecordCellOf(zone, &row, &col))
    return;
  ClearRecord(&gSynchroMaterialRecord[row][col]);
}

void EffectSynchroRecord_ResetAll(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < 2; row++)
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      ClearRecord(&gSynchroMaterialRecord[row][col]);
}

const struct SynchroMaterialRecord *EffectSynchroRecord_Of(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !RecordCellOf(zone, &row, &col))
    return NULL;
  if (gSynchroMaterialRecord[row][col].count == 0)
    return NULL;
  return &gSynchroMaterialRecord[row][col];
}

void EffectSynchroRecord_NoteInLastCard(const struct DuelCard *zone, struct EffectLastCard *last)
{
  const struct SynchroMaterialRecord *rec;
  u8 i;

  if (last == NULL)
    return;
  rec = EffectSynchroRecord_Of(zone);
  if (rec == NULL)
    return;

  for (i = 0; i < rec->count; i++)
    last->materials[i] = rec->cardIds[i];
  last->materialCount = rec->count;
  last->materialOwner = rec->owner;
}
