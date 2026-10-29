#include "global.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* PickZone glue for skeleton ops with "pick": true. The PickZone API speaks fixed coordinates
 * (gFixedZones rows 0-3), so this is the only skeleton file that uses them. Callers in
 * effect_skeleton_ops.c pass zone pointers and never see a fixed row.
 *
 * Pick state lives in EWRAM (asm/ram_map_ewram.s). A nested pick (a permanent effect triggered
 * after the outer resolver) saves and restores the outer chosen / cancelled values.
 */

extern struct DuelCard *gEffectSkelPickChosen;
extern struct DuelCard *gEffectSkelPickCandidates[EFFECT_SKEL_PICK_MAX];
extern u8 gEffectSkelPickCount;
extern u8 gEffectSkelPickCancelled;

#define FIXED_PICK_ROWS 4

static u8 FindFixedZone(const struct DuelCard *zone, u8 *outRow, u8 *outCol)
{
  u8 row;
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (row = 0; row < FIXED_PICK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone) {
        *outRow = row;
        *outCol = col;
        return TRUE;
      }
    }
  }
  return FALSE;
}

static u8 IsCandidate(const struct DuelCard *zone)
{
  u8 i;

  if (zone == NULL)
    return FALSE;

  for (i = 0; i < gEffectSkelPickCount; i++) {
    if (gEffectSkelPickCandidates[i] == zone)
      return TRUE;
  }
  return FALSE;
}

static u8 IsPickFieldTarget(u8 fixedRow, u8 fixedCol)
{
  if (fixedRow >= FIXED_PICK_ROWS || fixedCol >= MAX_ZONES_IN_ROW)
    return FALSE;

  return IsCandidate(gFixedZones[fixedRow][fixedCol]);
}

static void ResolvePickFieldTarget(u8 fixedRow, u8 fixedCol)
{
  if (!IsPickFieldTarget(fixedRow, fixedCol))
    return;

  gEffectSkelPickChosen = gFixedZones[fixedRow][fixedCol];
}

static void CancelPickFieldTarget(void)
{
  gEffectSkelPickCancelled = TRUE;
  PlayMusic(SFX_CANCEL);
}

static u8 AiPickFieldTarget(u8 *outRow, u8 *outCol)
{
  if (gEffectSkelPickCount == 0)
    return FALSE;

  return FindFixedZone(gEffectSkelPickCandidates[0], outRow, outCol);
}

struct DuelCard *EffectSkeleton_PlayerPickZone(struct DuelCard **candidates, u8 count,
                                               struct DuelCard *origin)
{
  struct DuelCard *savedChosen = gEffectSkelPickChosen;
  struct DuelCard *chosen;
  u8 savedCancelled = gEffectSkelPickCancelled;
  u8 startRow;
  u8 startCol;
  u8 i;

  if (candidates == NULL || count == 0 || count > EFFECT_SKEL_PICK_MAX)
    return NULL;

  for (i = 0; i < count; i++)
    gEffectSkelPickCandidates[i] = candidates[i];
  gEffectSkelPickCount = count;
  gEffectSkelPickChosen = NULL;
  gEffectSkelPickCancelled = FALSE;

  /* Cursor scroll origin: the owning card's zone when it is on the board, else the first candidate. */
  if (FindFixedZone(origin, &startRow, &startCol)
      || FindFixedZone(candidates[0], &startRow, &startCol)) {
    gDuelCursor.destY = startRow;
    gDuelCursor.destX = startCol;
  }

  Duel_SetupPickZone(IsPickFieldTarget, ResolvePickFieldTarget, CancelPickFieldTarget,
                     AiPickFieldTarget);
  Duel_RunPickZoneInputLoop();
  /* Callers that block on the loop must not leave their callbacks registered: an end-of-turn
   * pass would otherwise re-enter targeting with a stale validator. */
  Duel_ClearPickZone();

  chosen = gEffectSkelPickCancelled ? NULL : gEffectSkelPickChosen;

  gEffectSkelPickCount = 0;
  gEffectSkelPickChosen = savedChosen;
  gEffectSkelPickCancelled = savedCancelled;
  return chosen;
}
