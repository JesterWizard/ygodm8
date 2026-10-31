#include "global.h"
#include "zone_marks.h"
#include "arcana_force_coin.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel_helpers.h"

void UpdateDuelGfxExceptField(void);

static const char sArcanaForceName[] APPEND_RODATA = "Arcana Force";

static u8 IsArcanaForceMonster(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  return Duel_CardNameContains(cardId, sArcanaForceName);
}

static u8 ActiveMonsterFixedRow(void)
{
  /* Trap controller is INACTIVE during typical response. */
  return WhoseTurn() == DUEL_PLAYER ? OPPONENT_MONSTER_ROW : PLAYER_MONSTER_ROW;
}

APPEND_TEXT void EffectREVERSAL_OF_FATE(void)
{
  u8 col;
  u8 row = ActiveMonsterFixedRow();
  struct DuelCard *target = NULL;

  Duel_ShowTrapResponseText(REVERSAL_OF_FATE, gTrapEffectData.originCardId);

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gFixedZones[row][col];

    if (zone != NULL && IsArcanaForceMonster(zone->id)) {
      target = zone;
      break;
    }
  }

  if (target != NULL) {
    /* Swap the Arcana Force coin value (HEADS=1, TAILS=3). XOR 1 used to turn heads into 0 (coin pending) and tails
     * into 2 (the Special Summon value). The negation bit is kept. */
    u8 negated = target->unk4 & DUEL_UNK4_EFFECTS_NEGATED;
    u8 coin = target->unk4 & (u8)~DUEL_UNK4_EFFECTS_NEGATED;

    if (coin == ARCANA_FORCE_COIN_HEADS)
      target->unk4 = (u8)(negated | ARCANA_FORCE_COIN_TAILS);
    else if (coin == ARCANA_FORCE_COIN_TAILS)
      target->unk4 = (u8)(negated | ARCANA_FORCE_COIN_HEADS);
  }

  Duel_DestroyZone(gTurnZones[INACTIVE_DUELIST_BACKROW][gTrapEffectData.trapZoneCol],
                   INACTIVE_DUELIST, FALSE);
  UpdateDuelGfxExceptField();
}
