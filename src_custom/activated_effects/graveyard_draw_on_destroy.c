#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel_helpers.h"
#include "elemental_hero_core.h"
#include "the_supremacy_sun.h"
#include "yubel.h"
#include "graveyard_effects.h"

extern void UpdateDuelGfxExceptField(void);

static u8 ZoneIsHandSlot(struct DuelCard *zone)
{
  u8 i;
  u8 j;

  if (zone == NULL)
    return FALSE;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gFixedZones[PLAYER_HAND][i] == zone)
      return TRUE;
  }

  for (i = 0; i < 2; i++) {
    for (j = 0; j < MAX_ZONES_IN_ROW; j++) {
      if (gTurnHands[i][j] == zone)
        return TRUE;
    }
  }

  return FALSE;
}

void NoteGraveyardMonsterSend(struct DuelCard *zone)
{
  gGraveyardSendWasFromField = ZoneIsHandSlot(zone) ? FALSE : TRUE;
  ClearElementalHeroCoreReviveIfHandSend(zone);
  MarkTheSupremacySunDestroyedFromField(zone);
  Yubel_NoteMonsterLeftField(zone);
}

void MarkGraveyardSendFromField(void)
{
  gGraveyardSendWasFromField = TRUE;
}

u8 CardDefersGraveyardEffectUntilBattleFinish(u16 cardId)
{
  return cardId == ELEMENTAL_HERO_FLASH || cardId == PETEN_THE_DARK_CLOWN
      || cardId == GIANT_RAT
      || cardId == ELEMENTAL_HERO_CORE || cardId == YUBEL;
}

void FinishGraveyardDrawBattleResolve(void)
{
  gDeferGraveyardDrawBattleResolve = FALSE;
  /* Core revive (popup_2) — must run here on both player and AI battle paths. */
  ElementalHeroCore_TryResolveRevive();
}
