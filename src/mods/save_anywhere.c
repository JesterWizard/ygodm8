/* The debug menu's Save Anywhere: Continue starts from the spot it was used on. */
#include "global.h"
#include "mods.h"
#include "debug_menu.h"
#include "overworld.h"
#include "ui_mods.h"

#if MOD_DEBUG_MENU

#define SPOT_MARK 0x5A

void SettleFollowersAfterSpawn(void);
void SetNextMapIdStateAndConnection(u16 id, u16 state, u16 connection);

void ForgetSavedSpot(void) {
  gSavedSpot.mark = 0;
}

void SaveAnywhere(void) {
  const struct Object *player = &gOverworld.objects[0];

  SaveGame(); /* forgets the last spot */
  gSavedSpot.mark = SPOT_MARK;
  gSavedSpot.direction = player->direction;
  gSavedSpot.map = gOverworld.map.id;
  gSavedSpot.state = gOverworld.map.state;
  gSavedSpot.connection = gOverworld.map.entryConnection;
  gSavedSpot.x = player->x;
  gSavedSpot.y = player->y;
  SaveModData(0);
  SaveModData(1);
}

bool8 GoToSavedMap(void) {
  if (gSavedSpot.mark != SPOT_MARK)
    return FALSE;
  SetNextMapIdStateAndConnection(gSavedSpot.map, gSavedSpot.state, gSavedSpot.connection);
  return TRUE;
}

void StandOnSavedSpot(void) {
  u32 i;

  /* The followers come along. */
  for (i = 0; i < 15; i++) {
    struct Object *object = &gOverworld.objects[i];

    if (i != 0 && !object->isFollower)
      continue;
    object->x = gSavedSpot.x;
    object->y = gSavedSpot.y;
    object->direction = gSavedSpot.direction;
    UpdateObjectElevation(i);
  }
  SettleFollowersAfterSpawn();
}

#endif
