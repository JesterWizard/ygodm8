#include "global.h"

//TODO: change 120 constants to 240 / 2? (SCREEN_WIDTH?)
//TODO: rename file to movement.c, interaction.c?

void sub_8051A44 (u8, u8, s16*);
void sub_8051C14 (u8, u8, s16*);
void TryTalking (void);
void TryDueling (void);
void sub_8052088 (u8);
unsigned IsImpassable (u16);

void TryWalking (u8);
void TryRunning (u8);


static s8 sub_8051DAC (u8, u8, u8);
static void sub_8052108 (u8*, u8*);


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

static CONST_DATA signed short g8E0E3CC[] = {
  [DIRECTION_DOWN] = 1,
  [DIRECTION_LEFT] = 0,
  [DIRECTION_UP] = -1,
  [DIRECTION_RIGHT] = 0
};

static CONST_DATA signed short g8E0E3D4[3][4] = {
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

static CONST_DATA signed short g8E0E3EC[3][4] = {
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

static CONST_DATA signed short g8E0E404[] = {
  [DIRECTION_DOWN] = -1,
  [DIRECTION_LEFT] = 0,
  [DIRECTION_UP] = 1,
  [DIRECTION_RIGHT] = -1
};

//unused?
static signed short sE0E40C[] = {
  0, 1, -1, 0, 1
};

static CONST_DATA signed short g8E0E416[] = {
  [DIRECTION_DOWN] = -1,
  [DIRECTION_LEFT] = -1,
  [DIRECTION_UP] = -1,
  [DIRECTION_RIGHT] = 0
};
/*
//unused?
static signed short sE0E41E[] = {
  0, 0, 1, 1, 1
};
*/
extern s16 g8E0E428[3][9];
extern s16 g8E0E45E[3][9];

extern struct {
  unsigned short unk0[4];
  unsigned char filler8[0xA];
  unsigned short unk12[4];
  unsigned char filler1A[0xA];
  unsigned short unk24[4];
} g8E0E494;

extern struct OamData gOamBuffer[];

void sub_804EEAC (struct OamData* arg0, u16 arg1);
void sub_804EE84 (struct OamData* arg0, int arg1, int arg2);
void sub_805236C (void);

// restrict object from going further than the specified coords
static inline u8 sub_8052244_inline (int unused, u8 x, u8 y) {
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

static s8 sub_8051958 (u8 newXPos, u8 newYPos, u8 direction, u8 obj) {
  int i;
  for (i = 0; i < 3; i++) {
    if (sub_8052244_inline(0, g8E0E3D4[i][direction] + newXPos, g8E0E3EC[i][direction] + newYPos)) {
      u8 temp = g8E0E3D4[i][direction] + newXPos;
      u8 temp2 = g8E0E3EC[i][direction] + newYPos;
      if (sub_8051DAC(temp, temp2, obj) == -1) {
        temp = g8E0E3D4[i][direction] + newXPos;
        temp2 = g8E0E3EC[i][direction] + newYPos;
        if ((unsigned char)IsImpassable(gOverworld.unk23C[temp2 * 120 + temp]) != 1)
          return i + 1;
      }
    }
  }
  return 0;
}

void sub_8051A44 (u8 obj, u8 direction, s16 *displacement) {
  u8 newXPos;
  u8 newYPos;
  displacement[0] = gHorizontalDisplacements[direction];
  displacement[1] = g8E0E3CC[direction];
  newXPos = gOverworld.objects[obj].x + gHorizontalDisplacements[direction];
  newYPos = gOverworld.objects[obj].y + g8E0E3CC[direction];
  switch (sub_8051958(newXPos, newYPos, direction, obj)) {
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
      displacement[0] += g8E0E3D4[1][direction];
      displacement[1] += g8E0E3EC[1][direction];
      break;
    case 3:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      displacement[0] += g8E0E3D4[2][direction];
      displacement[1] += g8E0E3EC[2][direction];
      break;
  }
}

// Load-bearing structure: collisionData is assigned from &gOverworld.unk23C
// inside the dacResult == -1 block, not at loop top. The resulting invariant
// is not desirable to move in loop pass 1 but moves in pass 2 (after the
// table giv inits), giving the retail preheader order. Storing the DAC
// result in an int also keeps the -1 pseudo at the compare site.
static s8 sub_8051B28 (u8 newXPos, u8 newYPos, u8 direction, u8 obj) {
  int i;
  u16 **collisionData;
  for (i = 0; i < 3; i++) {
    if (sub_8052244_inline(0, g8E0E428[i][direction] + newXPos, g8E0E45E[i][direction] + newYPos)) {
      u8 temp = g8E0E428[i][direction] + newXPos;
      u8 temp2 = g8E0E45E[i][direction] + newYPos;
      int dacResult = sub_8051DAC(temp, temp2, obj);
      if (dacResult == -1) {
        collisionData = &gOverworld.unk23C;
        temp = g8E0E428[i][direction] + newXPos;
        temp2 = g8E0E45E[i][direction] + newYPos;
        if ((unsigned char)IsImpassable((*collisionData)[temp2 * 120 + temp]) != 1)
          return i + 1;
      }
    }
  }
  return 0;
}

void sub_8051C14 (u8 obj, u8 direction, s16 *displacement) {
  u8 newXPos;
  u8 newYPos;
  displacement[0] = g8E0E404[direction];
  displacement[1] = g8E0E416[direction];
  newXPos = gOverworld.objects[obj].x + g8E0E404[direction];
  newYPos = gOverworld.objects[obj].y + g8E0E416[direction];
  switch (sub_8051B28(newXPos, newYPos, direction, obj)) {
    case 0:
      gOverworld.objects[obj].motionState = MOTION_STATIONARY;
      displacement[0] = 0;
      displacement[1] = 0;
      break;
    case 1:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      gOverworld.objects[obj].direction = g8E0E494.unk0[direction];
      break;
    case 2:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      gOverworld.objects[obj].direction = g8E0E494.unk12[direction];
      displacement[0] += g8E0E428[1][direction];
      displacement[1] += g8E0E45E[1][direction];
      break;
    case 3:
      gOverworld.objects[obj].motionState = MOTION_WALKING;
      gOverworld.objects[obj].direction = g8E0E494.unk24[direction];
      displacement[0] += g8E0E428[2][direction];
      displacement[1] += g8E0E45E[2][direction];
      break;
  }
}

static void sub_8051D20 (u8 obj, u8 direction) {
  u8 x, y;
  u8 pos[2];
  u16 displacement[4];
  pos[0] = gOverworld.objects[obj].x;
  pos[1] = gOverworld.objects[obj].y;
  gOverworld.objects[obj].direction = direction;
  sub_8051A44(obj, direction, displacement);
  gOverworld.objects[obj].x += displacement[0];
  gOverworld.objects[obj].y += displacement[1];
  x = gOverworld.objects[obj].x;
  y = gOverworld.objects[obj].y;
  gOverworld.objects[obj].unkC = gOverworld.unk23C[y * 120 + x];
  sub_8052088(obj); // set y modifier based on collision data (elevation stuff)
  // TODO: hmmm... second arg only accesses the lower and upper bytes of updated x
  sub_8052108(pos, (u8*)&gOverworld.objects[obj].x);
}

static s8 sub_8051DAC (u8 x, u8 y, u8 objId) {
  u8 i;
  u8 temp;
  if (gOverworld.objects[objId].unk1Dl)
    return -1;
  for (i = 0; i < 15; i++) {
    if (i == objId || gOverworld.objects[i].unk1Dl)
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

static inline u8 sub_8052268_inline (int y, int x) {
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

static inline u8 sub_8052298_inline (int y, int x) {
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

static inline u8 sub_80522C0_inline (int y, int x) {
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

static inline u8 sub_80522E8_inline (int y, int x) {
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

static s8 GetObjectIdInFrontOfPlayer (u8 x, u8 y, u8 playerDirection) {
  u8 i, objExists;
  for (i = 1; i < 15; i++) {
    switch (playerDirection) {
      case 0:
        if (sub_8052268_inline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
      case 1:
        if (sub_8052298_inline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
      case 2:
        if (sub_80522C0_inline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
          objExists = 1;
        else
          objExists = 0;
        break;
      case 3:
        if (sub_80522E8_inline(y - gOverworld.objects[i].y, x - gOverworld.objects[i].x))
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
  u8 temp2 = gOverworld.objects[0].y + g8E0E3CC[gOverworld.objects[0].direction];
  objId = GetObjectIdInFrontOfPlayer(temp, temp2, gOverworld.objects[0].direction);
  if (objId == -1)
    return;
  PlayMusic(SFX_DIALOGUE);
  if (gOverworld.objects[objId].facePlayer)
    gOverworld.objects[objId].direction = sDirectionFacePlayer[gOverworld.objects[0].direction];
  sub_804F19C(objId);
  sub_804DF5C(objId);
  sub_804EF10();
  LoadObjVRAM();
  InitiateScript(gOverworld.objects[objId].scriptA);
}

void TryDueling (void) {
  int objId;
  u8 temp = gOverworld.objects[0].x + gHorizontalDisplacements[gOverworld.objects[0].direction];
  u8 temp2 = gOverworld.objects[0].y + g8E0E3CC[gOverworld.objects[0].direction];
  objId = GetObjectIdInFrontOfPlayer(temp, temp2, gOverworld.objects[0].direction);
  if (objId == -1)
    return;
  PlayMusic(SFX_DIALOGUE);
  if (gOverworld.objects[objId].facePlayer)
    gOverworld.objects[objId].direction = sDirectionFacePlayer[gOverworld.objects[0].direction];
  sub_804F19C(objId);
  sub_804DF5C(objId);
  sub_804EF10();
  LoadObjVRAM();
  InitiateScript(gOverworld.objects[objId].scriptR);
}

static inline u8 sub_805222C_inline (int unused, u8 x, u8 y) {
  if (x >= 120 || y >= 80)
    return 0;
  return 1;
}

void sub_8052088 (u8 obj) {
  if (sub_805222C_inline(0, gOverworld.objects[obj].x, gOverworld.objects[obj].y)) {
    u8 y = gOverworld.objects[obj].y;
    u8 x = gOverworld.objects[obj].x;
    u16 temp = gOverworld.unk23C[y * 120 + x];
    gOverworld.objects[obj].unk8 = (temp & 254) >> 1; //y modifier (7 bits)
  }
}

u16 sub_80520E0 (u8 x, u8 y) {
  return gOverworld.unk23C[y * 120 + x];
}

static void sub_8052108 (u8* arg0, u8* arg1) {
  s8 sp[2];
  int yModifier;
  sub_804EEAC(gOamBuffer + 0, gOverworld.objects[0].unkC);
  sp[0] = (arg1[0] - arg0[0]) * 2;
  // arg1[1] is the top byte of new x coord (which is always 0); did they intend to use new y coord instead?
  sp[1] = (arg1[1] - arg0[1]) * 2;
  // Load-bearing chained assignment: keeps the sp[1] address live across the
  // ldrsh of unk8, so agbcc does not narrow it to an ldrb of the low byte.
  sp[1] -= (yModifier = gOverworld.objects[0].unk8);
  sub_804EE84(gOamBuffer + 0, arg0[0] * 2 + sp[0], arg0[1] * 2 + sp[1]);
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

unsigned sub_8052194 (u16 arg0) {
  if (!(arg0 & 0x1000))
    return 0;
  return 1;
}

unsigned sub_80521AC (u16 arg0) {
  if (arg0 & 0x2000)
    return 1;
  if (arg0 & 0x4000)
    return 2;
  return 0;
}

//PlayerTryWalk
void TryWalking (u8 direction) {
  sub_8051D20(0, direction);
  sub_805236C(); // check transitioning to a new map/the world map
}

void TryRunning (u8 direction) {
  sub_8051D20(0, direction);
  sub_805236C();
  
  // TODO:
  // did they forget to check OVERWORLD_FLAG_WORLD_MAP_TRANSITION?
  // (it's probably inconsequential anyway)
  if (gOverworld.flags != OVERWORLD_FLAG_MAP_TRANSITION) {
    sub_8051D20(0, direction);
    sub_805236C();
  }
  if (gOverworld.objects[0].motionState == MOTION_WALKING)
    gOverworld.objects[0].motionState = MOTION_RUNNING;
}

unsigned sub_805222C (int unused, u8 x, u8 y) {
  if (x > 119)
    return 0;
  if (y > 79)
    return 0;
  return 1;
}

//only the inline version is used
static u8 sub_8052244 (int unused, u8 x, u8 y) {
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
static u8 sub_8052268 (int y, int x) {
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
static u8 sub_8052298 (int y, int x) {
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
static u8 sub_80522C0 (int y, int x) {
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
static u8 sub_80522E8 (int y, int x) {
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
