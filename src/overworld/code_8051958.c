#include "global.h"
#include "ui_mods.h"
#include "custom_decks.h"
#include "packed_data.h"
#include "mods.h"
#include "mod_settings.h"

//TODO: change 120 constants to 240 / 2? (SCREEN_WIDTH?)
//TODO: rename file to movement.c, interaction.c?

void ComputeCardinalWalkDisplacement (u8, u8, s16*);
void ComputeFollowerStepDisplacement (u8, u8, s16*);
void TryTalking (void);
void TryDueling (void);
void UpdateObjectElevation (u8);
unsigned IsImpassable (u16);

void TryWalking (u8);
void TryRunning (u8);


static s8 FindObjectBlockingPosition (u8, u8, u8);
static void UpdatePlayerOamFromMovement (u8*, u8*);


static CONST_DATA enum Direction sDirectionFacePlayer[] = {
  [DIRECTION_DOWN] = DIRECTION_UP,
  [DIRECTION_LEFT] = DIRECTION_RIGHT,
  [DIRECTION_UP] = DIRECTION_DOWN,
  [DIRECTION_RIGHT] = DIRECTION_LEFT
};

static CONST_DATA signed short gHorizontalDisplacements[] = {
  [DIRECTION_DOWN] = 0,
  [DIRECTION_LEFT] = -1,
  [DIRECTION_UP] = 0,
  [DIRECTION_RIGHT] = 1
};

static CONST_DATA signed short gMoveDeltaY8[] = {
  [DIRECTION_DOWN] = 1,
  [DIRECTION_LEFT] = 0,
  [DIRECTION_UP] = -1,
  [DIRECTION_RIGHT] = 0
};

static CONST_DATA signed short gMoveOffsetX4[3][4] = {
  {
    [DIRECTION_DOWN] = 0,
    [DIRECTION_LEFT] = 0,
    [DIRECTION_UP] = 0,
    [DIRECTION_RIGHT] = 0
  },
  {
    [DIRECTION_DOWN] = 1,
    [DIRECTION_LEFT] = 0,
    [DIRECTION_UP] = -1,
    [DIRECTION_RIGHT] = 0
  },
  {
    [DIRECTION_DOWN] = -1,
    [DIRECTION_LEFT] = 0,
    [DIRECTION_UP] = 1,
    [DIRECTION_RIGHT] = 0
  }
};

static CONST_DATA signed short gMoveOffsetY4[3][4] = {
  {
    [DIRECTION_DOWN] = 0,
    [DIRECTION_LEFT] = 0,
    [DIRECTION_UP] = 0,
    [DIRECTION_RIGHT] = 0
  },
  {
    [DIRECTION_DOWN] = 0,
    [DIRECTION_LEFT] = 1,
    [DIRECTION_UP] = 0,
    [DIRECTION_RIGHT] = -1
  },
  {
    [DIRECTION_DOWN] = 0,
    [DIRECTION_LEFT] = -1,
    [DIRECTION_UP] = 0,
    [DIRECTION_RIGHT] = 1
  }
};

static CONST_DATA signed short gDisplacementX[] = {
  [DIRECTION_DOWN] = -1,
  [DIRECTION_LEFT] = 0,
  [DIRECTION_UP] = 1,
  [DIRECTION_RIGHT] = -1,
  0, 1, -1, 0, 1 // diagonals
};

static CONST_DATA signed short gDisplacementY[] = {
  [DIRECTION_DOWN] = -1,
  [DIRECTION_LEFT] = -1,
  [DIRECTION_UP] = -1,
  [DIRECTION_RIGHT] = 0,
  0, 0, 1, 1, 1 // diagonals
};
extern s16 gMoveOffsetX9[3][9];
extern s16 gMoveOffsetY9[3][9];

extern struct {
  unsigned short directionsA[4];
  unsigned char filler8[0xA];
  unsigned short directionsB[4];
  unsigned char filler1A[0xA];
  unsigned short directionsC[4];
} gDirectionTable;

extern struct OamData gOamBuffer[];

void SetOamPriorityFromCollisionTile (struct OamData* arg0, u16 arg1);
void SetOamEntryPositionWithOffset (struct OamData* arg0, int arg1, int arg2);
void CheckMapTransition (void);

// restrict object from going further than the specified coords
static inline u8 CheckXYInMapBoundsInline (int unused, u8 x, u8 y) {
  if (x > 223)
    return 0;
  if (x > 119)
    return 0;
  if (y > 223)
    return 0;
  if (y > 79)
    return 0;
  return 1;
}

static s8 ProbeCardinalWalkCollisionStep (u8 newXPos, u8 newYPos, u8 direction, u8 obj) {
  int i;
  for (i = 0; i < 3; i++) {
    if (CheckXYInMapBoundsInline(0, gMoveOffsetX4[i][direction] + newXPos, gMoveOffsetY4[i][direction] + newYPos)) {
      u8 temp = gMoveOffsetX4[i][direction] + newXPos;
      u8 temp2 = gMoveOffsetY4[i][direction] + newYPos;
      if (FindObjectBlockingPosition(temp, temp2, obj) == -1) {
        temp = gMoveOffsetX4[i][direction] + newXPos;
        temp2 = gMoveOffsetY4[i][direction] + newYPos;
        if ((unsigned char)IsImpassable(COLLISION_AT(gOverworld.collisionData, temp, temp2)) != 1)
          return i + 1;
      }
    }
  }
  return 0;
}

void ComputeCardinalWalkDisplacement (u8 obj, u8 direction, s16 *displacement) {
  u8 newXPos;
  u8 newYPos;
  displacement[0] = gHorizontalDisplacements[direction];
  displacement[1] = gMoveDeltaY8[direction];
  newXPos = gOverworld.objects[obj].x + gHorizontalDisplacements[direction];
  newYPos = gOverworld.objects[obj].y + gMoveDeltaY8[direction];
  switch (ProbeCardinalWalkCollisionStep(newXPos, newYPos, direction, obj)) {
    case 0:
      gOverworld.objects[obj].motionState = MOTION_STATIONARY;
      displacement[0] = 0;
      displacement[1] = 0;
      break;
    case 1:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      break;
    case 2:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      displacement[0] += gMoveOffsetX4[1][direction];
      displacement[1] += gMoveOffsetY4[1][direction];
      break;
    case 3:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      displacement[0] += gMoveOffsetX4[2][direction];
      displacement[1] += gMoveOffsetY4[2][direction];
      break;
  }
}

// Load-bearing structure: collisionData is assigned from &gOverworld.collisionData
// inside the dacResult == -1 block, not at loop top. The resulting invariant
// is not desirable to move in loop pass 1 but moves in pass 2 (after the
// table giv inits), giving the retail preheader order. Storing the DAC
// result in an int also keeps the -1 pseudo at the compare site.
static s8 ProbeFollowerCollisionStep (u8 newXPos, u8 newYPos, u8 direction, u8 obj) {
  int i;
  u16 **collisionData;
  for (i = 0; i < 3; i++) {
    if (CheckXYInMapBoundsInline(0, gMoveOffsetX9[i][direction] + newXPos, gMoveOffsetY9[i][direction] + newYPos)) {
      u8 temp = gMoveOffsetX9[i][direction] + newXPos;
      u8 temp2 = gMoveOffsetY9[i][direction] + newYPos;
      int dacResult = FindObjectBlockingPosition(temp, temp2, obj);
      if (dacResult == -1) {
        collisionData = &gOverworld.collisionData;
        temp = gMoveOffsetX9[i][direction] + newXPos;
        temp2 = gMoveOffsetY9[i][direction] + newYPos;
        if ((unsigned char)IsImpassable(COLLISION_AT(*collisionData, temp, temp2)) != 1)
          return i + 1;
      }
    }
  }
  return 0;
}

void ComputeFollowerStepDisplacement (u8 obj, u8 direction, s16 *displacement) {
  u8 newXPos;
  u8 newYPos;
  displacement[0] = gDisplacementX[direction];
  displacement[1] = gDisplacementY[direction];
  newXPos = gOverworld.objects[obj].x + gDisplacementX[direction];
  newYPos = gOverworld.objects[obj].y + gDisplacementY[direction];
  switch (ProbeFollowerCollisionStep(newXPos, newYPos, direction, obj)) {
    case 0:
      gOverworld.objects[obj].motionState = MOTION_STATIONARY;
      displacement[0] = 0;
      displacement[1] = 0;
      break;
    case 1:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      gOverworld.objects[obj].direction = gDirectionTable.directionsA[direction];
      break;
    case 2:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      gOverworld.objects[obj].direction = gDirectionTable.directionsB[direction];
      displacement[0] += gMoveOffsetX9[1][direction];
      displacement[1] += gMoveOffsetY9[1][direction];
      break;
    case 3:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      gOverworld.objects[obj].direction = gDirectionTable.directionsC[direction];
      displacement[0] += gMoveOffsetX9[2][direction];
      displacement[1] += gMoveOffsetY9[2][direction];
      break;
  }
}

static void ApplyCardinalStepToObject (u8 obj, u8 direction) {
  u8 x, y;
  u8 pos[2];
  u16 displacement[4];
  pos[0] = gOverworld.objects[obj].x;
  pos[1] = gOverworld.objects[obj].y;
  gOverworld.objects[obj].direction = direction;
  ComputeCardinalWalkDisplacement(obj, direction, displacement);
  gOverworld.objects[obj].x += displacement[0];
  gOverworld.objects[obj].y += displacement[1];
  x = gOverworld.objects[obj].x;
  y = gOverworld.objects[obj].y;
  gOverworld.objects[obj].collisionTile = COLLISION_AT(gOverworld.collisionData, x, y);
  UpdateObjectElevation(obj); // set y modifier based on collision data (elevation stuff)
  // TODO: hmmm... second arg only accesses the lower and upper bytes of updated x
  UpdatePlayerOamFromMovement(pos, (u8*)&gOverworld.objects[obj].x);
}

static s8 FindObjectBlockingPosition (u8 x, u8 y, u8 objId) {
  u8 i;
  u8 temp;
  if (gOverworld.objects[objId].isFollower)
    return -1;
  for (i = 0; i < 15; i++) {
    if (i == objId || gOverworld.objects[i].isFollower)
      continue;
    temp = 0;
    if (y - gOverworld.objects[i].y <= 4)
      if (y - gOverworld.objects[i].y >= -4)
        temp = 1;
    if (x - gOverworld.objects[i].x <= 6)
      if (x - gOverworld.objects[i].x >= -6)
        temp |= 2;
    if (temp == 3)
      return i;
  }
  return -1;
}

static inline u8 IsObjectBelowFrontTileInline (int y, int x) {
  u8 temp = 0;
  if (y <= 0)
    if (y >= -8)
      temp |= 1;
  if (x <= 4)
    if (x >= -4)
      temp |= 2;
  if (temp == (1 | 2))
    return 1;
  return 0;
}

static inline u8 IsObjectLeftOfFrontTileInline (int y, int x) {
  u8 temp = 0;
  if (x <= 8)
    if (x >= 0)
      temp = 1;
  if (y <= 4)
    if (y >= -4)
      temp |= 2;
  if (temp == 3)
    return 1;
  return 0;
}

static inline u8 IsObjectAboveFrontTileInline (int y, int x) {
  u8 temp = 0;
  if (y <= 8)
    if (y >= 0)
      temp = 1;
  if (x <= 4)
    if (x >= -4)
      temp |= 2;
  if (temp == 3)
    return 1;
  return 0;
}

static inline u8 IsObjectRightOfFrontTileInline (int y, int x) {
  u8 temp = 0;
  if (x <= 0)
    if (x >= -8)
      temp = 1;
  if (y <= 4)
    if (y >= -4)
      temp |= 2;
  if (temp == 3)
    return 1;
  return 0;
}

#if !(MOD_DECK_VIEWER || MOD_ANTE_VIEWER)
static
#endif
s8 GetObjectIdInFrontOfPlayer (u8 x, u8 y, u8 playerDirection) {
  u8 i, objExists;
  for (i = 1; i < 15; i++) {
    switch (playerDirection) {
      case 0:
        if (IsObjectBelowFrontTileInline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
      case 1:
        if (IsObjectLeftOfFrontTileInline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
      case 2:
        if (IsObjectAboveFrontTileInline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
      case 3:
        if (IsObjectRightOfFrontTileInline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
    }
    if (objExists)
      return i;
  }
  return -1;
}

void TryTalking (void) {
  int objId;
  u8 temp = gOverworld.objects[0].x + gHorizontalDisplacements[gOverworld.objects[0].direction];
  u8 temp2 = gOverworld.objects[0].y + gMoveDeltaY8[gOverworld.objects[0].direction];
  objId = GetObjectIdInFrontOfPlayer(temp, temp2, gOverworld.objects[0].direction);
#if MOD_SHINY_ZONES
  if (MOD_ON(SHINY_ZONES) && objId == -1 && TryShinyZone(temp, temp2))
    return;
#endif
  if (objId == -1)
    return;
  PlayMusic(SFX_DIALOGUE);
  if (gOverworld.objects[objId].facePlayer)
    gOverworld.objects[objId].direction = sDirectionFacePlayer[gOverworld.objects[0].direction];
  ResetObjectAnimationToIdleFrame(objId);
  LoadObjectCurrentSpriteFrame(objId);
  RefreshOverworldSpritesAfterMovement();
  LoadObjVRAM();
  InitiateScript(gOverworld.objects[objId].scriptA);
}

void TryDueling (void) {
  int objId;
  u8 temp = gOverworld.objects[0].x + gHorizontalDisplacements[gOverworld.objects[0].direction];
  u8 temp2 = gOverworld.objects[0].y + gMoveDeltaY8[gOverworld.objects[0].direction];
  objId = GetObjectIdInFrontOfPlayer(temp, temp2, gOverworld.objects[0].direction);
  if (objId == -1)
    return;
  PlayMusic(SFX_DIALOGUE);
  if (gOverworld.objects[objId].facePlayer)
    gOverworld.objects[objId].direction = sDirectionFacePlayer[gOverworld.objects[0].direction];
  ResetObjectAnimationToIdleFrame(objId);
  LoadObjectCurrentSpriteFrame(objId);
  RefreshOverworldSpritesAfterMovement();
  LoadObjVRAM();
#if MOD_CUSTOM_DECKS
  if (MOD_ON(CUSTOM_DECKS)
      && CustomDecks_ShouldUseCardShopDuel(gOverworld.objects[objId].spriteId, gOverworld.map.id)) {
    u8 cardShopDuelText[128];
    struct Script cardShopDuelScript;

    CustomDecks_SetPendingCardShopDuel(gOverworld.objects[objId].spriteId, gOverworld.map.id);
    cardShopDuelScript = CustomDecks_BuildCardShopDuelScript(
      cardShopDuelText,
      sizeof(cardShopDuelText),
      gOverworld.objects[objId].spriteId,
      gOverworld.map.id,
      gOverworld.objects[objId].scriptR);
    InitiateScript(&cardShopDuelScript);
    return;
  }
  CustomDecks_ClearPendingCardShopDuel();
#endif
#if MOD_RETURN_HOME
  if (MOD_ON(RETURN_HOME)) {
    StartDuelScriptReturningHome(gOverworld.objects[objId].scriptR);
    return;
  }
#endif
  InitiateScript(gOverworld.objects[objId].scriptR);
}

static inline u8 IsXYInMapBoundsInline (int unused, u8 x, u8 y) {
  if (x >= 120 || y >= 80)
    return 0;
  return 1;
}

void UpdateObjectElevation (u8 obj) {
  if (IsXYInMapBoundsInline(0, gOverworld.objects[obj].x, gOverworld.objects[obj].y)) {
    u8 y = gOverworld.objects[obj].y;
    u8 x = gOverworld.objects[obj].x;
    u16 temp = COLLISION_AT(gOverworld.collisionData, x, y);
    gOverworld.objects[obj].elevation = (temp & 254) >> 1; //y modifier (7 bits)
  }
}

u16 GetCollisionTileAtPosition (u8 x, u8 y) {
  return COLLISION_AT(gOverworld.collisionData, x, y);
}

static void UpdatePlayerOamFromMovement (u8* arg0, u8* arg1) {
  s8 sp[2];
  int yModifier;
  SetOamPriorityFromCollisionTile(gOamBuffer + 0, gOverworld.objects[0].collisionTile);
  sp[0] = (arg1[0] - arg0[0]) * 2;
  // arg1[1] is the top byte of new x coord (which is always 0); did they intend to use new y coord instead?
  sp[1] = (arg1[1] - arg0[1]) * 2;
  // Load-bearing chained assignment: keeps the sp[1] address live across the
  // ldrsh of elevation, so agbcc does not narrow it to an ldrb of the low byte.
  sp[1] -= (yModifier = gOverworld.objects[0].elevation);
  SetOamEntryPositionWithOffset(gOamBuffer + 0, arg0[0] * 2 + sp[0], arg0[1] * 2 + sp[1]);
}

#define COLLISION_IMPASSABLE 1
#define COLLISION_CONNECTION 0x700
//PASSABLE_NORMAL?
#define COLLISION_PASSABLE 0x1000
#define COLLISION_CONNECTED_MAP 0x2000
#define COLLISION_WORLD_MAP 0x4000
#define COLLISION_UNUSED 0x8000

unsigned IsImpassable (u16 arg0) {
  if (arg0 & (0x2000 | 0x4000 | 0x8000))
    return 0;
  if (arg0 & COLLISION_IMPASSABLE)
    return 1;
  return 0;
}

unsigned IsCollisionPassable (u16 arg0) {
  if (!(arg0 & 0x1000))
    return 0;
  return 1;
}

unsigned GetCollisionConnectionType (u16 arg0) {
  if (arg0 & 0x2000)
    return 1;
  if (arg0 & 0x4000)
    return 2;
  return 0;
}

//PlayerTryWalk
void TryWalking (u8 direction) {
  ApplyCardinalStepToObject(0, direction);
  CheckMapTransition(); // check transitioning to a new map/the world map
#if MOD_FASTER_WALKING
  if (MOD_ON(FASTER_WALKING)) {
    u8 i;

    for (i = 1; i < MOD_WALK_STEPS && gOverworld.flags != OVERWORLD_FLAG_MAP_TRANSITION; i++) {
      if (gOverworld.objects[0].motionState != MOTION_WALKING)
        break;
      ApplyCardinalStepToObject(0, direction);
      CheckMapTransition();
    }
    if (gOverworld.objects[0].motionState == MOTION_WALKING)
      gOverworld.objects[0].motionState = MOTION_RUNNING;
  }
#endif
}

void TryRunning (u8 direction) {
  ApplyCardinalStepToObject(0, direction);
  CheckMapTransition();
  
  // TODO:
  // did they forget to check OVERWORLD_FLAG_WORLD_MAP_TRANSITION?
  // (it's probably inconsequential anyway)
  if (gOverworld.flags != OVERWORLD_FLAG_MAP_TRANSITION) {
    ApplyCardinalStepToObject(0, direction);
    CheckMapTransition();
  }
  if (gOverworld.objects[0].motionState == MOTION_WALKING)
    gOverworld.objects[0].motionState = MOTION_RUNNING;
}

unsigned IsXYInMapBounds (int unused, u8 x, u8 y) {
  if (x > 119)
    return 0;
  if (y > 79)
    return 0;
  return 1;
}

//only the inline version is used
static u8 CheckXYInMapBounds (int unused, u8 x, u8 y) {
  if (x > 223)
    return 0;
  if (x > 119)
    return 0;
  if (y > 223)
    return 0;
  if (y > 79)
    return 0;
  return 1;
}

//only the inline version is used
static u8 IsObjectBelowFrontTile (int y, int x) {
  u8 temp = 0;
  if (y <= 0)
    if (y >= -8)
      temp |= 1;
  if (x <= 4)
    if (x >= -4)
      temp |= 2;
  if (temp == (1 | 2))
    return 1;
  return 0;
}

//only the inline version is used
static u8 IsObjectLeftOfFrontTile (int y, int x) {
  u8 temp = 0;
  if (x <= 8)
    if (x >= 0)
      temp = 1;
  if (y <= 4)
    if (y >= -4)
      temp |= 2;
  if (temp == 3)
    return 1;
  return 0;
}

//only the inline version is used
static u8 IsObjectAboveFrontTile (int y, int x) {
  u8 temp = 0;
  if (y <= 8)
    if (y >= 0)
      temp = 1;
  if (x <= 4)
    if (x >= -4)
      temp |= 2;
  if (temp == 3)
    return 1;
  return 0;
}

//only the inline version is used
static u8 IsObjectRightOfFrontTile (int y, int x) {
  u8 temp = 0;
  if (x <= 0)
    if (x >= -8)
      temp = 1;
  if (y <= 4)
    if (y >= -4)
      temp |= 2;
  if (temp == 3)
    return 1;
  return 0;
}
