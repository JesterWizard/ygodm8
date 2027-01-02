#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "debug_tools.h"

static unsigned GetLifePointsOutsideDuel (void);

void InitDuelLifePoints (void) {
#if MOD_DEBUG_MENU
  if (IsDuelistKingdom()) {
    gDuelLifePoints[DUEL_PLAYER] = DUELIST_KINGDOM_LP;
    gDuelLifePoints[DUEL_OPPONENT] = DUELIST_KINGDOM_LP;
    return;
  }
#endif
  if (gDuelType == DUEL_TYPE_INGAME) {
    gDuelLifePoints[DUEL_PLAYER] = GetLifePointsOutsideDuel();
    gDuelLifePoints[DUEL_OPPONENT] = gDuelData.duelist.lifePoints;
  }
  else {
    gDuelLifePoints[DUEL_PLAYER] = gDuelData.duelist.playerLp;
    gDuelLifePoints[DUEL_OPPONENT] = gDuelData.duelist.lifePoints;
  }
}

void SetDuelLifePoints (unsigned char i, unsigned short lifePoints) {
  gDuelLifePoints[i] = lifePoints;
}

void InitLifePoints (void) {
#if MOD_SET_LIFE_POINTS_AFTER_DUEL != 0
  if (MOD_SET_LIFE_POINTS_AFTER_DUEL != 0) {
    gLifePointsOutsideDuel = MOD_SET_LIFE_POINTS_AFTER_DUEL;
    return;
  }
#endif
  gLifePointsOutsideDuel = 8000;
}

//unused?
static void SetLifePointsOutsideDuel (unsigned lifePoints) {
  if (lifePoints > 65000)
    lifePoints = 65000;
  gLifePointsOutsideDuel = lifePoints;
}

static unsigned GetLifePointsOutsideDuel (void) {
  return gLifePointsOutsideDuel;
}

void CapLifePointsAfterDuel (void) {
#if MOD_SET_LIFE_POINTS_AFTER_DUEL != 0
  if (MOD_SET_LIFE_POINTS_AFTER_DUEL != 0) {
    gLifePointsOutsideDuel = MOD_SET_LIFE_POINTS_AFTER_DUEL;
    return;
  }
#endif
  gLifePointsOutsideDuel = gDuelLifePoints[DUEL_PLAYER];

#if MOD_KEEP_LP_ABOVE_8000
  if (MOD_ON(KEEP_LP_ABOVE_8000)) {
    if (gLifePointsOutsideDuel < 8000)
      gLifePointsOutsideDuel = 8000;
    return;
  }
#endif
#if MOD_CAP_LIFE_POINTS
  /* Old-mods semantics, inverted-looking: the cap is skipped when this
     is on (and Keep LP above 8000 is off), so over-8000 carries over. */
  if (MOD_ON(CAP_LIFE_POINTS))
    return;
#endif
  if (gLifePointsOutsideDuel > 8000)
    gLifePointsOutsideDuel = 8000;
}


void FullyRestoreLifePoints (void) {
  if (gLifePointsOutsideDuel < 8000)
    gLifePointsOutsideDuel = 8000;
}

//unused?
static void IncreaseDuelLifePoints (unsigned char i, unsigned short arg1) {
  if (gDuelLifePoints[i] + arg1 >= 65000)
    gDuelLifePoints[i] = 65000;
  else
    gDuelLifePoints[i] += arg1;
}

//unused?
static void DecreaseDuelLifePoints (unsigned char i, unsigned short arg1) {
  if (gDuelLifePoints[i] - arg1 <= 0)
    gDuelLifePoints[i] = 0;
  else
    gDuelLifePoints[i] -= arg1;
}
