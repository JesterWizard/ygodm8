#include "global.h"
#include "common-chax.h"
#include "arcana_reading.h"
#include "arcana_spread.h"
#include "contact_gate.h"
#include "constants/card_ids.h"
#include "en_shuffle.h"
#include "evil_assault.h"
#include "ai_sim.h"
#include "effect.h"
#include "effect_system.h"
#include "expanded_graveyard.h"
#include "gy_ignition.h"
#include "soul_servant.h"

u8 CanActivateTheWhiteStoneOfAncientsGy(u8 fixedDuelist, u8 gyIndex);
void ActivateTheWhiteStoneOfAncientsGy(u8 fixedDuelist, u8 gyIndex);
u8 CanActivateLevelEaterGy(u8 fixedDuelist, u8 gyIndex);
void ActivateLevelEaterGy(u8 fixedDuelist, u8 gyIndex);
u8 CanActivatePoseidraTheAtlanteanDragonGy(u8 fixedDuelist, u8 gyIndex);
void ActivatePoseidraTheAtlanteanDragonGy(u8 fixedDuelist, u8 gyIndex);
u8 CanActivateYamorimoriGy(u8 fixedDuelist, u8 gyIndex);
void ActivateYamorimoriGy(u8 fixedDuelist, u8 gyIndex);
u8 CanActivateDestinyHeroDynatagGy(u8 fixedDuelist, u8 gyIndex);
void ActivateDestinyHeroDynatagGy(u8 fixedDuelist, u8 gyIndex);

struct GyIgnitionEntry {
  u16 cardId;
  u8 (*can)(u8 fixedDuelist, u8 gyIndex);
  void (*activate)(u8 fixedDuelist, u8 gyIndex);
};

static const struct GyIgnitionEntry sGyIgnitionTable[] APPEND_RODATA = {
  { THE_WHITE_STONE_OF_ANCIENTS,
    CanActivateTheWhiteStoneOfAncientsGy,
    ActivateTheWhiteStoneOfAncientsGy },
  { ARCANA_READING,
    CanActivateArcanaReadingGy,
    ActivateArcanaReadingGy },
  { ARCANA_SPREAD,
    CanActivateArcanaSpreadGy,
    ActivateArcanaSpreadGy },
  { CONTACT_GATE,
    CanActivateContactGateGy,
    ActivateContactGateGy },
  { EN_SHUFFLE,
    CanActivateEnShuffleGy,
    ActivateEnShuffleGy },
  { EVIL_ASSAULT,
    CanActivateEvilAssaultGy,
    ActivateEvilAssaultGy },
  { SOUL_SERVANT,
    CanActivateSoulServantGy,
    ActivateSoulServantGy },
  { LEVEL_EATER,
    CanActivateLevelEaterGy,
    ActivateLevelEaterGy },
  { POSEIDRA_THE_ATLANTEAN_DRAGON,
    CanActivatePoseidraTheAtlanteanDragonGy,
    ActivatePoseidraTheAtlanteanDragonGy },
  { YAMORIMORI,
    CanActivateYamorimoriGy,
    ActivateYamorimoriGy },
  { DESTINY_HERO_DYNATAG,
    CanActivateDestinyHeroDynatagGy,
    ActivateDestinyHeroDynatagGy },
};

/* A card with a GY_IGNITION entry (the effect data system, effect.c): the first Graveyard copy, bottom to top, whose
 * activation runs. Returns TRUE only when the operation ran (the viewer then closes). */
static u8 TryGyIgnitionRowAt(u8 fixedDuelist, u16 cardId)
{
  u8 gyCount;
  u8 i;

  if (!Effect_HasGyIgnition(cardId))
    return FALSE;

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < gyCount; i++) {
    if (GraveyardExpand_GetCardAt(fixedDuelist, i) != cardId)
      continue;
    if (Effect_QueryGyIgnition(cardId, fixedDuelist, i) != EFFECT_SHOULD_YES)
      continue;

    return Effect_TryActivateGyIgnition(cardId, fixedDuelist, i) == EFFECT_DISPATCH_HANDLED;
  }

  return FALSE;
}

u8 GyIgnition_TryAt(u8 fixedDuelist, u16 cardId)
{
  const struct GyIgnitionEntry *entry = NULL;
  u8 i;
  u8 gyCount;

  if (cardId == CARD_NONE || !GraveyardExpand_IsEnabled())
    return FALSE;

  for (i = 0; i < ARRAY_COUNT(sGyIgnitionTable); i++) {
    if (sGyIgnitionTable[i].cardId == cardId) {
      entry = &sGyIgnitionTable[i];
      break;
    }
  }

  if (entry == NULL)
    return TryGyIgnitionRowAt(fixedDuelist, cardId);

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < gyCount; i++) {
    if (GraveyardExpand_GetCardAt(fixedDuelist, i) != cardId)
      continue;

    if (!entry->can(fixedDuelist, i))
      continue;

    entry->activate(fixedDuelist, i);
    return TRUE;
  }

  return FALSE;
}

/* The AI's Graveyard ignition (AI_Main, ai_main_hooks.c): the duelist whose turn it is activates one GY_IGNITION copy from its
 * own Graveyard, bottom to top, the first whose gate passes. At most one activation per call; TRUE if one ran. Never in the AI
 * batch simulation (the sim does not move Graveyard cards). The Graveyard loses a card per activation, so a caller's loop ends. */
u8 GyIgnition_AiTryOne(void)
{
  u8 fixedDuelist = WhoseTurn();
  u8 gyCount;
  u8 i;

  if (gAiSimInBatch || !GraveyardExpand_IsEnabled())
    return FALSE;

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < gyCount; i++) {
    u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, i);

    if (!Effect_HasGyIgnition(cardId))
      continue;
    if (Effect_QueryGyIgnition(cardId, fixedDuelist, i) != EFFECT_SHOULD_YES)
      continue;
    if (Effect_TryActivateGyIgnition(cardId, fixedDuelist, i) == EFFECT_DISPATCH_HANDLED)
      return TRUE;
  }
  return FALSE;
}

