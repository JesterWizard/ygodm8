#include "global.h"
#include "mods.h"
#include "ui_mods.h"


void SetMapIdAndState (u16, u16, u16);
unsigned GetConnectedMapId (u16);


struct MapState {
  u16 id;
  u16 state; // state selector?
  u16 flags[8]; // if all of these flags are set, we transition to map[id][alternativeState]
  u16 alternativeState;
};

extern const struct MapState gMapStates[];
void SetNextMapIdStateAndConnection (u16, u16, u16);
u16 GetCollisionTileAtPosition(u8 x, u8 y);
u32 IsImpassable (u16);
u32 GetCollisionConnectionType (u16);
extern u8 gMapWalkFlags[]; // only used in unused function?

static inline int GetConnectedMapIdInline (u16 arg0) {
  arg0 &= 0x700;
  return gMapData[gOverworld.map.id][gOverworld.map.state]->exitScripts[arg0 >> 8].connectedMapId;
}

static inline void TransitionToWorldMapInline (u16 arg0) {
  gOverworld.map.nextMapId = GetConnectedMapIdInline(arg0);
  gOverworld.map.connectionIndex = 4;
}

static void TransitionToOtherMap (u16 arg0) {
  u8 temp, temp2;
#if MOD_NEW_MAPS
  if (TryNewMapExit((arg0 & 0x700) >> 8))
    return;
#endif
  gOverworld.map.connectionIndex = (arg0 & 0x700) >> 8;
  temp = GetConnectedMapIdInline(arg0);
  temp2 = gMapData[gOverworld.map.id][gOverworld.map.state]->exitScripts[gOverworld.map.connectionIndex].connectedMapConnection;
  SetMapIdAndState(temp, 0, temp2);
}

void CheckMapTransition (void) {
  u16 temp = GetCollisionTileAtPosition(gOverworld.objects[0].x, gOverworld.objects[0].y);
  switch (GetCollisionConnectionType(temp)) {
    case 1: // transition to other map
      gOverworld.flags |= OVERWORLD_FLAG_MAP_TRANSITION;
      TransitionToOtherMap(temp);
      break;
    case 2: // transition to world map
      gOverworld.flags |= OVERWORLD_FLAG_MAP_TRANSITION;
      gOverworld.flags |= OVERWORLD_FLAG_WORLD_MAP_TRANSITION;
      TransitionToWorldMapInline(temp);
      break;
  }
}

// Set map id and state
void SetMapIdAndState (u16 id, u16 state, u16 connection) {
  int i = -1;
  while (gMapStates[++i].id != 0xFFFF) {
    if (gMapStates[i].id == id && gMapStates[i].state == state) {
      int j;
      bool32 keepState = 0;
      // all flags must be set for the current state to be assigned another value
      for (j = 0; j < 8; j++)
        if (gMapStates[i].flags[j] != 0xFFFF && !CheckFlag(gMapStates[i].flags[j]))
          keepState = 1;
      if (!keepState)
        state = gMapStates[i].alternativeState;
    }
  }
  // Final set map id and state
  SetNextMapIdStateAndConnection(id, state, connection);
}

unsigned GetConnectedMapId (u16 arg0) {
  arg0 &= 0x700;
  return gMapData[gOverworld.map.id][gOverworld.map.state]->exitScripts[arg0 >> 8].connectedMapId;
}

// only inline version is used
static void TransitionToWorldMap (u16 arg0) {
  gOverworld.map.nextMapId = GetConnectedMapIdInline(arg0);
  gOverworld.map.connectionIndex = 4;
}

// unused
static void UpdatePassableWalkingTile (void) {
  if (gOverworld.objects[0].motionState == MOTION_WALKING) {
    if (!IsImpassable(GetCollisionTileAtPosition(gOverworld.objects[0].x, gOverworld.objects[0].y))) {
      gMapWalkFlags[0] = 0;
      gMapWalkFlags[1] = 0;
      gMapWalkFlags[2] = 1;
    }
  }
}
