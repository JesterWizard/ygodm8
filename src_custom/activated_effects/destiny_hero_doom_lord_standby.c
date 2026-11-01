#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "destiny_hero_doom_lord.h"
#include "duel_helpers.h"
#include "removed_from_play.h"

void UpdateDuelGfxExceptField(void);

#define DOOM_LORD_RETURN_STANDBYS 2

extern u16 gDoomLordReturnCardId;
extern u8 gDoomLordReturnOppFixed;
extern u8 gDoomLordReturnOwnerFixed;
extern u8 gDoomLordReturnStandbys;

void DestinyHeroDoomLord_OnBanishOpponentMonster(u16 cardId, u8 oppFixedDuelist)
{
  u8 ownerFixed = WhoseTurn() == DUEL_PLAYER ? DUEL_PLAYER : DUEL_OPPONENT;

  gDoomLordReturnCardId = cardId;
  gDoomLordReturnOppFixed = oppFixedDuelist;
  gDoomLordReturnOwnerFixed = ownerFixed;
  gDoomLordReturnStandbys = DOOM_LORD_RETURN_STANDBYS;
}

void TryApplyDestinyHeroDoomLordStandbyReturn(void)
{
  u8 ownerFixed;
  u8 monsterRow;
  u8 col;
  struct DuelSummonOpts opts;

  if (gDoomLordReturnCardId == CARD_NONE || gDoomLordReturnStandbys == 0
      || gDoomLordReturnOwnerFixed > DUEL_OPPONENT)
    return;

  ownerFixed = WhoseTurn() == DUEL_PLAYER ? DUEL_PLAYER : DUEL_OPPONENT;
  if (ownerFixed != gDoomLordReturnOwnerFixed)
    return;

  monsterRow = ACTIVE_DUELIST_MONSTER_ROW;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[monsterRow][col];

    if (zone != NULL && zone->id == DESTINY_HERO_DOOM_LORD && !zone->isDefending
        && (IsCardFaceUp(zone) || zone->isFaceUp))
      break;
  }

  if (col >= MAX_ZONES_IN_ROW)
    return;

  gDoomLordReturnStandbys--;
  if (gDoomLordReturnStandbys != 0)
    return;

  if (!RemovedFromPlay_IsEnabled())
    return;

  if (!RemovedFromPlay_RemoveMatching(gDoomLordReturnOppFixed, gDoomLordReturnCardId))
    return;

  if (FirstEmptyZoneInRow(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return;

  Duel_ShowEffectTextTyped(DESTINY_HERO_DOOM_LORD, 9);

  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  if (Duel_SpecialSummonMonsterId(INACTIVE_DUELIST, gDoomLordReturnCardId, opts) != DUEL_ACTION_OK)
    return;

  gDoomLordReturnCardId = CARD_NONE;
  gDoomLordReturnOwnerFixed = 0xFF;
  UpdateDuelGfxExceptField();
}

/* Per-duel reset of the batch B EWRAM state (asm/ram_map_ewram.s). Called from InitBoard__Replacement. */
void DestinyHeroDoomLordStandby_ResetDuelState(void)
{
  gDoomLordReturnCardId = CARD_NONE;
  gDoomLordReturnOppFixed = 0;
  gDoomLordReturnOwnerFixed = 0xFF;
  gDoomLordReturnStandbys = 0;
}
