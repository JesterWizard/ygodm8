#include "global.h"
#include "debug_tools.h"
#include "packed_data.h"
#include "mods.h"
#include "mod_settings.h"
#include "debug_menu.h"

#if MOD_DEBUG_MENU
extern u8 gDebugWarp;
#endif
#include "ui_mods.h"
#include <limits.h>

extern const u16 gRomData_001[]; // reaction bubble tile num
extern const u16 gEntitySpriteTileOffsets[]; // gOverworldEntitySprite offsets?
extern const unsigned short gOverworldEntityPalettes[];
extern const u8 gSpritePaletteNums[];
extern const u8 gReactionBubblePaletteNums[]; // reaction bubble palette num






extern const u16 gFontColorPalette[]; // font palette
extern u16 gCableCarTilemap[]; //841D91C



static CONST_DATA unsigned short gWorldMapDestinations[][3] = {
  {0, 0, 4},
  {0xE, 0, 4},
  {0x15, 0, 4},
  {0x18, 0, 4},
  {0x1C, 0, 4},
  {0x1F, 0, 4},
  {0x22, 0, 4},
  {0x25, 0, 4},
  {0x28, 0, 4},
  {0x2B, 0, 4},
  {0x32, 0, 4},
  {0x38, 0, 4},
  {0x3B, 0, 4}
};
//which frame to display of overworld sprite when walking
static CONST_DATA unsigned char gRomData_003[] = {
  [0] = 0,
  [1] = 0,
  [2] = 0,
  [3] = 0,
  [4] = 1,
  [5] = 1,
  [6] = 1,
  [7] = 1,
  [8] = 1,
  [9] = 0,
  [10] = 0,
  [11] = 0,
  [12] = 0,
  [13] = 0,
  [14] = 2,
  [15] = 2,
  [16] = 2,
  [17] = 2,
  [18] = 2,
  [19] = 0
};

static CONST_DATA unsigned char gAnimFrameDirectionOffsets[] = {
  [0] = 0,
  [1] = 0,
  [2] = 0,
  [3] = 0,
  [4] = 1,
  [5] = 1,
  [6] = 1,
  [7] = 1,
  [8] = 1,
  [9] = 1,
  [10] = 1,
  [11] = 1,
  [12] = 0,
  [13] = 0,
  [14] = 0,
  [15] = 0,
  [16] = 0,
  [17] = 2,
  [18] = 2,
  [19] = 2,
  [20] = 2,
  [21] = 2,
  [22] = 2,
  [23] = 2,
  [24] = 2,
  [25] = 0
};

static CONST_DATA unsigned char gDirectionFrameOffsets[] = {
  [0] = 0,
  [1] = 0,
  [2] = 0,
  [3] = 0,
  [4] = 2,
  [5] = 2,
  [6] = 2,
  [7] = 2,
  [8] = 2,
  [9] = 1,
  [10] = 1,
  [11] = 1,
  [12] = 1,
  [13] = 1,
  [14] = 0
};

static CONST_DATA unsigned char gFieldIndexTable[] = {0, 1, 2, 3, 12, 13, 14};
static CONST_DATA unsigned char sDebug_LocationIds[] = {
  0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10,
  0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,
  0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C,
  0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A,
  0x3B, 0x3C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static CONST_DATA unsigned char sDebug_ObjectIds[] = {
  0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10,
  0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,
  0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C,
  0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A,
  0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
  0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56,
  0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64,
  0x65, 0x66, 0, 0
};

// [NUM_FOLLOWERS][NUM_DIRECTIONS]
static CONST_DATA signed char gObjectTouchOffsetX[][4] = {
  {
    [DIRECTION_DOWN] = -6,
    [DIRECTION_LEFT] = 10,
    [DIRECTION_UP] = 6,
    [DIRECTION_RIGHT] = -10
  },
  {
    [DIRECTION_DOWN] = 6,
    [DIRECTION_LEFT] = 10,
    [DIRECTION_UP] = -6,
    [DIRECTION_RIGHT] = -10
  }
};
static CONST_DATA signed char gObjectTouchOffsetY[][4] = {
  {
    [DIRECTION_DOWN] = -10,
    [DIRECTION_LEFT] = -6,
    [DIRECTION_UP] = 10,
    [DIRECTION_RIGHT] = 6
  },
  {
    [DIRECTION_DOWN] = -10,
    [DIRECTION_LEFT] = 6,
    [DIRECTION_UP] = 10,
    [DIRECTION_RIGHT] = -6
  }
};


static void OverworldProcessInput (void);
void SetBg3Regs (void);
void SetBg2Regs (void);
void SetBg1Regs (void);
void SetBg0Data (void);
void LoadSpriteGraphics (void);
void CopyOverworldBgGraphics (void);


void ComputeCardinalWalkDisplacement (u8, u8, s16*);
void UpdateFollowerObjects (void);
void ComputeFollowerStepDisplacement(u8, u8, s16*);

void TryWalking (u8);
void UpdateFollowersAndWanderingObjects (void);
void TryDueling (void);
void RefreshOverworldSpritesWithoutAnimation (void);
void TryTalking (void);
void RefreshOverworldOffsetsAndOamOnVBlank (void);
void ClearPaletteRange (u16*, u16, u16);
void OverworldSetRegDispcnt (void);
void TryRunning (u8);
unsigned IsXYInMapBounds (u8, s16, s16);
u32 IsCollisionPassable (u16);


//enum OverworldAction?
enum {
  UNK0,
  WALK_UP,
  WALK_DOWN,
  WALK_LEFT,
  WALK_RIGHT,
  TRY_DUELING,
  TALK,
  START_MENU,
  UNK8,
  UNK9,
  UNKA,
  RUN_UP,
  RUN_DOWN,
  RUN_LEFT,
  RUN_RIGHT
};

extern u16 gNewButtons;
extern u16 gPressedButtons;
extern u16 gRepeatedOrNewButtons;

extern struct OamData gOamBuffer[];

int GetFollowerPresenceFlags(void);
void SettleFollowersAfterSpawn(void);
void LoadCharblock5(void);
void ResetScreenShakeState (void);

extern u8 gFieldIndexTable[];
extern u32* gMapTilesets[]; //E119F4
extern u16* gLowLayerTilemaps[]; //E11AE8
extern u16* gHighLayerTilemaps[]; // E11BDC
extern u16* gMapPaletteTable[];



static void InitOverworld (void)
{
    u16 i;
    u16 j;

    gOverworld.map.id = gOverworld.map.nextMapId;
    gOverworld.map.state = gOverworld.map.nextMapState;
    gOverworld.map.entryConnection = gOverworld.map.nextConnection;
    gOverworld.background = OVERWORLD_BACKGROUND_NORMAL;
    gOverworld.collisionData = gMapCollisions[gOverworld.map.id];

    {
        // Scoped counter for this loop only. It must be a distinct local
        // from the outer i below (retail keeps it in r6 here, outer i in sb).
        u16 i;
        for (i = 0; i < 5; i++)
        {
            gOverworld.entryScripts[i] = gMapData[gOverworld.map.id][gOverworld.map.state]->entryScripts[i].script;
            gOverworld.exitScripts[i] = gMapData[gOverworld.map.id][gOverworld.map.state]->exitScripts[i].script;
        }
    }

    gOverworld.music = gMapData[gOverworld.map.id][gOverworld.map.state]->music;
    gOverworld.followerPresenceFlags = 0;

    if (!CheckFlag(0xF2))
        if (gMapData[gOverworld.map.id][gOverworld.map.state]->followerFlags & 1)
            gOverworld.followerPresenceFlags |= 1;

    if (!CheckFlag(0xF1))
        if (gMapData[gOverworld.map.id][gOverworld.map.state]->followerFlags & 2)
            gOverworld.followerPresenceFlags |= 2;

    for (i = 0; i < 15; i++)
    {
        gOverworld.objects[i].spriteId = -1;
        gOverworld.objects[i].direction = 0;
        gOverworld.objects[i].x = 192;
        gOverworld.objects[i].y = 192;
        gOverworld.objects[i].elevation = 0;
        gOverworld.objects[i].wander = 0;
        gOverworld.objects[i].isFollower = 0;
        gOverworld.objects[i].enableBlending = 0;
        gOverworld.objects[i].reactionBubbleType = 0;
        gOverworld.objects[i].scriptYOffset = 0;
    }

    gOverworld.objects[0].spriteId = gMapData[gOverworld.map.id][gOverworld.map.state]->playerInitialState[gOverworld.map.entryConnection].spriteId;
    gOverworld.objects[0].direction = gMapData[gOverworld.map.id][gOverworld.map.state]->playerInitialState[gOverworld.map.entryConnection].direction;
    gOverworld.objects[0].scriptA = gMapData[gOverworld.map.id][gOverworld.map.state]->playerInitialState[gOverworld.map.entryConnection].scriptA;
    gOverworld.objects[0].animFrame = 19;
    gOverworld.objects[0].motionState = MOTION_STATIONARY;
    gOverworld.objects[0].hasShadow = 1;
    gOverworld.objects[0].facePlayer = 1;
    gOverworld.objects[0].wander = 1;
    gOverworld.objects[0].x = gMapData[gOverworld.map.id][gOverworld.map.state]->playerInitialState[gOverworld.map.entryConnection].x;
    gOverworld.objects[0].y = gMapData[gOverworld.map.id][gOverworld.map.state]->playerInitialState[gOverworld.map.entryConnection].y;
#if MOD_NEW_MAPS
    SetUpNewMapEntry();
#endif
    ((void (*)(u16))UpdateObjectElevation)(0);

    j = 13;
    if (GetFollowerPresenceFlags() & 1)
    {
        gOverworld.objects[j].spriteId = 1;
        gOverworld.objects[j].direction = gOverworld.objects[0].direction;
        gOverworld.objects[j].x = gOverworld.objects[0].x;
        gOverworld.objects[j].y = gOverworld.objects[0].y;
        gOverworld.objects[j].scriptA = (struct Script *) &gNullScript;
        gOverworld.objects[j].scriptR = (struct Script *) &gNullScript;
        gOverworld.objects[j].wander = 0;
        gOverworld.objects[j].hasShadow = 1;
        gOverworld.objects[j].isFollower = 1;
        ((void (*)(u16))UpdateObjectElevation)(j);
        j = 14;
    }
    if (GetFollowerPresenceFlags() & 2)
    {
        gOverworld.objects[j].spriteId = 4;
        gOverworld.objects[j].direction = gOverworld.objects[0].direction;
        gOverworld.objects[j].x = gOverworld.objects[0].x;
        gOverworld.objects[j].y = gOverworld.objects[0].y;
        gOverworld.objects[j].scriptA = (struct Script *) &gNullScript;
        gOverworld.objects[j].scriptR = (struct Script *) &gNullScript;
        gOverworld.objects[j].wander = 0;
        gOverworld.objects[j].hasShadow = 1;
        gOverworld.objects[j].isFollower = 1;
        ((void (*)(u16))UpdateObjectElevation)(j);
    }
    SettleFollowersAfterSpawn();
    for (j = 0, i = 1; gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].spriteId != -1; j++, i++)
    {
        gOverworld.objects[i].spriteId = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].spriteId;
        gOverworld.objects[i].direction = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].direction;
        gOverworld.objects[i].x = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].x;
        gOverworld.objects[i].y = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].y;
        gOverworld.objects[i].elevation = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].elevation;
        ((void (*)(u16))UpdateObjectElevation)(i);
        gOverworld.objects[i].scriptA = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].scriptA;
        gOverworld.objects[i].scriptR = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].scriptR;
        gOverworld.objects[i].animFrame = 19;
        gOverworld.objects[i].hasShadow = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].hasShadow;
        gOverworld.objects[i].facePlayer = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].facePlayer;
        gOverworld.objects[i].wander = gMapData[gOverworld.map.id][gOverworld.map.state]->objects[j].wander;
        gOverworld.objects[i].wanderTimer = 0;
    }
#if MOD_DEBUG_MENU
    SpawnMatchDuelist();
#endif
}

static void TryInitiatingWorldMap (void) {
  if (gOverworld.flags & OVERWORLD_FLAG_WORLD_MAP_TRANSITION) {
    gWorldMapUnlockStage = 0;
    if (CheckFlag(0xEE))
      gWorldMapUnlockStage = 1;
    if (CheckFlag(0xFF))
      gWorldMapUnlockStage = 2;
    if (CheckFlag(0xFE))
      gWorldMapUnlockStage = 3;
    if (CheckFlag(0xFD))
      gWorldMapUnlockStage = 4;
    if (CheckFlag(0xFC))
      gWorldMapUnlockStage = 5;
    if (CheckFlag(0xFB))
      gWorldMapUnlockStage = 6;
    if (CheckFlag(0xE4))
      gWorldMapUnlockStage = 11;
    if (CheckFlag(0xFA))
      gWorldMapUnlockStage = 7;
    if (CheckFlag(0xF9))
      gWorldMapUnlockStage = 8;
    if (CheckFlag(0xF8))
      gWorldMapUnlockStage = 9;
    if (CheckFlag(0xED))
      gWorldMapUnlockStage = 10;

    gWorldMapPrevLocation = gOverworld.map.nextMapId;
    gOverworld.flags &= ~OVERWORLD_FLAG_WORLD_MAP_TRANSITION;
    FadeOutMusicAndScreen(4);
    WorldMapMain();
    SetMapIdAndState(gWorldMapDestinations[gWorldMapDestLocation][0], gWorldMapDestinations[gWorldMapDestLocation][1], gWorldMapDestinations[gWorldMapDestLocation][2]);
  }
  else
    EmptyFunc_804F76C();
  InitOverworld();
}

void OverworldMain (void) {
#if MOD_DEBUG_MENU
  bool8 resumed;
#endif
  if (!CheckFlag(0x2b)) {
    NamingScreenMain();
    StartCutscene(8); // CUTSCENE_INTRO
    SetFlag(0x2b);
    SaveGame();
  }
  SetMapIdAndState(9, 1, 0);
#if MOD_DEBUG_MENU
  resumed = GoToSavedMap();
#endif
  InitOverworld();
  gOverworld.flags &= ~OVERWORLD_FLAG_EXIT_OVERWORLD;
  do {
    TryInitiatingWorldMap();
    ResetScreenShakeState(); // reset screen shake data/vars?
#if MOD_DEBUG_MENU
    if (resumed)
      StandOnSavedSpot();
#endif
    OverworldLoadGraphics();
    gOverworld.flags &= ~OVERWORLD_FLAG_MAP_TRANSITION;
#if MOD_DEBUG_MENU
    /* The map's scene was over when the game was saved. */
    if (resumed)
      resumed = FALSE;
    else
#endif
    InitiateScript(gOverworld.entryScripts[gOverworld.map.entryConnection]);
    if (!(gOverworld.flags & OVERWORLD_FLAG_MAP_TRANSITION)) {
      PlayOverworldMusic();
      OverworldProcessInput();
#if MOD_DEBUG_MENU
      if (gDebugWarp) {
        gDebugWarp = FALSE;
        continue;
      }
#endif
      InitiateScript(gOverworld.exitScripts[gOverworld.map.connectionIndex]);
    }
  } while (!(gOverworld.flags & OVERWORLD_FLAG_EXIT_OVERWORLD));
  // gOverworld.flags LSB is never set to 1
  // so this function never returns
  // mark it as noreturn? (as well as AgbMain?)
}

/* Exported for OverworldLoadGraphics__Replacement (avoid CallThumb on MyBoy). */
void CopyOverworldBgGraphics (void) {
  switch (gOverworld.background) {
    case OVERWORLD_BACKGROUND_NORMAL:
      LZ77UnCompWram(gMapTilesets[gOverworld.map.id], gBgVram.cbb0); //copy tileset
      CopyAllOverworldPalettesToBuffer(); // copy font palette, bg palette, and entity (object) palettes
#ifdef PACK_DATA
      LZ77UnCompVram(gLowLayerTilemaps[gOverworld.map.id], gBgVram.sbb1F); //unpack bg2 tilemap
      LZ77UnCompVram(gHighLayerTilemaps[gOverworld.map.id], gBgVram.sbb1E); //unpack bg1 tilemap
#else
      CpuCopy16(gLowLayerTilemaps[gOverworld.map.id], gBgVram.sbb1F, 0x800); //copy bg2 tilemap
      CpuCopy16(gHighLayerTilemaps[gOverworld.map.id], gBgVram.sbb1E, 0x800); //copy bg1 tilemap
#endif
      if (gOverworld.map.id == 0x29) //pegasus island cable car bg
        CpuCopy16(gCableCarTilemap, ((struct Sbb*)&gBgVram)->sbb17, 0x800); //bg3 tilemap
      break;
    case OVERWORLD_BACKGROUND_RESHEF:
      LZ77UnCompWram(gBgTilesB, gBgVram.cbb0);
      CpuCopy16(gOverworldEntityPalettes, gPaletteBuffer + 256, 0x180);
      CpuCopy16(gFontColorPalette, gPaletteBuffer, 0x20);
      CpuCopy16(gBgPaletteB, &gPaletteBuffer[16], 0x1E0);
      CpuCopy16(gBgTilemapD, gBgVram.sbb1F, 0x800);
      CpuCopy16(gBgTilemapC, gBgVram.sbb1E, 0x800);
      break;
    case OVERWORLD_BACKGROUND_GOEMON_IMPACT:
      LZ77UnCompWram(gBgTilesA, gBgVram.cbb0);
      CpuCopy16(gOverworldEntityPalettes, gPaletteBuffer + 256, 0x180);
      CpuCopy16(gFontColorPalette, gPaletteBuffer, 0x20);
      CpuCopy16(gBgPaletteA, &gPaletteBuffer[16], 0x1E0);
      CpuCopy16(gBgTilemapB, gBgVram.sbb1F, 0x800);
      CpuCopy16(gBgTilemapA, gBgVram.sbb1E, 0x800);
      break;
  }
}

static inline void CopyReactionBubbleTilesToObjectVramInline (u8 objId) {
  u32 i, j;
  u8* dest = &gBgVram.cbb4[TILE_OFFSET_4BPP(gEntityTileOffsets[objId])];
  const u8* src = &ReactionBubbleTiles[gReactionBubbleOffsets[gOverworld.objects[objId].reactionBubbleType] * 32];
  for (i = 0; i < 2; dest += 0x3C0, src += 0x1C0, i++)
    for (j = 0; j < 64; j++)
      *dest++ = *src++;
}

static void LoadAllObjectFrameTilesAndReactions (void) {
  u32 i, j;
  u8 *dest;
  const u8 * src;
  for (i = 0; i < 15; i++)
    LoadObjectCurrentSpriteFrame((u8)gOverworld.objectSortOrder[i]);
  dest = &gBgVram.cbb4[TILE_OFFSET_4BPP(gBgTileOffsetTable[15])];
  src = ShadowTiles;
  for (i = 0; i < 2; dest += 0x3C0, src += 0x1C0, i++)
    for (j = 0; j < 64; j++)
      *dest++ = *src++;
  for (i = 0; i < 15; i++) {
    CopyReactionBubbleTilesToObjectVramInline(gOverworld.objectSortOrder[i]);
  }
}

static inline void CopyOverworldSpriteFrameTilesInline (unsigned spriteId, u8 arg1, u8* dest) {
#ifdef PACK_DATA
  CopyPackedSpriteFrame(spriteId, arg1, dest);
#else
  u32 i, j;
  u8* src = gOverworldEntitySprites[spriteId] + gEntitySpriteTileOffsets[arg1] * 32;

  for (i = 0; i < 4; dest += 0x380, src += 0x180, i++)
    for (j = 0; j < 128; j++)
      *dest++ = *src++;
#endif
}

void LoadObjectCurrentSpriteFrame (int objectId) {
  u8 objectId_u8 = objectId;
  if (gOverworld.objects[objectId_u8].direction < 4) {
    u16 spriteId = gOverworld.objects[objectId_u8].spriteId;
    u8 temp = gOverworld.objects[objectId_u8].direction * 3 + gRomData_003[gOverworld.objects[objectId_u8].animFrame];
    CopyOverworldSpriteFrameTilesInline(spriteId, temp, &gBgVram.cbb4[gBgTileOffsetTable[objectId_u8] * 32]);
  }
  else {
    u16 spriteId = gOverworld.objects[objectId_u8].spriteId;
    u8 temp = gFieldIndexTable[gOverworld.objects[objectId_u8].direction];
    CopyOverworldSpriteFrameTilesInline(spriteId, temp, &gBgVram.cbb4[gBgTileOffsetTable[objectId_u8] * 32]);
  }
}


static void LoadRunningObjectSpriteFrame (u8 objectId) {
    u8 temp;
    u8 *dest;
    if (gOverworld.objects[objectId].spriteId == 25) {
        temp = gOverworld.objects[objectId].direction * 3 + gAnimFrameDirectionOffsets[gOverworld.objects[objectId].animFrame];
        dest = &gBgVram.cbb4[gBgTileOffsetTable[objectId] * 32];
        CopyOverworldSpriteFrameTilesInline(89, temp, dest);
    }
    else if (gOverworld.objects[objectId].spriteId == 1) {
        temp = gOverworld.objects[objectId].direction * 3 + gAnimFrameDirectionOffsets[gOverworld.objects[objectId].animFrame];
        dest = &gBgVram.cbb4[gBgTileOffsetTable[objectId] * 32];
        CopyOverworldSpriteFrameTilesInline(90, temp, dest);
    }
    else if (gOverworld.objects[objectId].spriteId == 4) {
        temp = gOverworld.objects[objectId].direction * 3 + gAnimFrameDirectionOffsets[gOverworld.objects[objectId].animFrame];
        dest = &gBgVram.cbb4[gBgTileOffsetTable[objectId] * 32];
        CopyOverworldSpriteFrameTilesInline(9, temp, dest);
    }
}

static u8 ProcessInput (void) {
#if MOD_THOUGHT_BUBBLES
  if (ThoughtBubbleInput())
    return UNK0;
#endif
  if (gNewButtons & A_BUTTON)
    return TALK;
  if (gNewButtons & R_BUTTON)
    return TRY_DUELING;
  if (gPressedButtons & B_BUTTON) {
    if (gPressedButtons & DPAD_UP)
      return RUN_UP;
    if (gPressedButtons & DPAD_DOWN)
      return RUN_DOWN;
    if (gPressedButtons & DPAD_LEFT)
      return RUN_LEFT;
    if (gPressedButtons & DPAD_RIGHT)
      return RUN_RIGHT;
  }
  if (gPressedButtons & DPAD_UP)
    return WALK_UP;
  if (gPressedButtons & DPAD_DOWN)
      return WALK_DOWN;
  if (gPressedButtons & DPAD_LEFT)
    return WALK_LEFT;
  if (gPressedButtons & DPAD_RIGHT)
    return WALK_RIGHT;
  if (gRepeatedOrNewButtons & SELECT_BUTTON) {
#if MOD_ANTE_VIEWER
    if (MOD_ON(ANTE_VIEWER) && TryAnteViewer()) {
      OverworldLoadGraphics();
      PlayOverworldMusic();
      return UNK0;
    }
#endif
    return START_MENU;
  }
  if (gRepeatedOrNewButtons & START_BUTTON) {
#if MOD_DECK_VIEWER
    if (MOD_ON(DECK_VIEWER) && TryDeckViewer()) {
      OverworldLoadGraphics();
      PlayOverworldMusic();
      return UNK0;
    }
#endif
    return START_MENU;
  }
  if (gRepeatedOrNewButtons & L_BUTTON)
    return START_MENU;
  return UNK0;
}

// inlining fixes argument passing order to ConvertPaletteRangeToTintedGrayscale, and DarkenPaletteRange
static inline void OverworldLoadGraphics_inline (void) {
  REG_DISPCNT = 0;
  REG_BLDCNT = 0;
  CopyOverworldBgGraphics();
  SetBg3Regs();
  SetBg2Regs();
  SetBg1Regs();
  SetBg0Data();
  LoadSpriteGraphics();
  if (CheckFlag(0xF3)) // tint effects
    ConvertPaletteRangeToTintedGrayscale(gPaletteBuffer, 0x10, 0x1FF);
  if (CheckFlag(0xF0))
    DarkenPaletteRange(gPaletteBuffer, 0x10, 0x1FF, 6);
  if (CheckFlag(0xEF)) // completely black
    ClearPaletteRange(gPaletteBuffer, 0x10, 0xFF);
  REG_BLDY = 7;
  WaitForVBlank();
  UploadOverworldGraphicsBuffers();
  REG_WINOUT = 0x3D3F;
  OverworldSetRegDispcnt();
}

// this function is repeated later in the file
static inline void ReloadOverworldGraphicsWithoutTintInline (void) {
  REG_DISPCNT = 0;
  REG_BLDCNT = 0;
  CopyOverworldBgGraphics();
  SetBg3Regs();
  SetBg2Regs();
  SetBg1Regs();
  SetBg0Data();
  LoadSpriteGraphics();
  REG_BLDY = 7;
  WaitForVBlank();
  UploadOverworldGraphicsBuffers();
  OverworldSetRegDispcnt();
}

static void OverworldProcessInput (void) {
  u8 r5 = 102; // TODO UB: out of bounds index
  while (!(gOverworld.flags & (OVERWORLD_FLAG_EXIT_OVERWORLD | OVERWORLD_FLAG_MAP_TRANSITION))) {
    gOverworld.objects[0].motionState = MOTION_STATIONARY;
    switch (ProcessInput()) {
      case WALK_UP:
        TryWalking(DIRECTION_UP);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case WALK_DOWN:
        TryWalking(DIRECTION_DOWN);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case WALK_LEFT:
        TryWalking(DIRECTION_LEFT);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case WALK_RIGHT:
        TryWalking(DIRECTION_RIGHT);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case TRY_DUELING:
#if MOD_DEBUG_MENU
        if (TryDebugMenu())
          break;
#endif
        TryDueling();
        RefreshOverworldSpritesWithoutAnimation();
        break;
      case TALK:
        TryTalking();
        RefreshOverworldSpritesWithoutAnimation();
        break;
      case START_MENU:
        PlayMusic(SFX_SELECT);
        InitStartMenu();
        OverworldLoadGraphics_inline();
        PlayOverworldMusic();
        break;
      case UNK8:
        gOverworld.objects[0].spriteId = sDebug_ObjectIds[gOverworld.objects[0].spriteId];
        OverworldLoadGraphics_inline();
        break;
      case UNKA:
        r5 = sDebug_LocationIds[r5];
        gOverworld.map.nextMapId = r5;
        gOverworld.map.nextMapState = 0;
        gOverworld.map.nextConnection = 0;
        InitOverworld();
        ReloadOverworldGraphicsWithoutTintInline();
        RefreshOverworldSpritesWithoutAnimation();
        break;
      case RUN_UP:
        TryRunning(DIRECTION_UP);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case RUN_DOWN:
        TryRunning(DIRECTION_DOWN);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case RUN_LEFT:
        TryRunning(DIRECTION_LEFT);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      case RUN_RIGHT:
        TryRunning(DIRECTION_RIGHT);
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
      default:
        UpdateFollowersAndWanderingObjects();
        RefreshOverworldSpritesAfterMovement();
        break;
    }
  }
}

void UpdateObjectSpriteAnimationFrame (u8 arg0) {
  if (gOverworld.objects[arg0].motionState == MOTION_WALKING) {
    if ((u16)(gOverworld.objects[arg0].spriteId - 0x7A) <= 1) {
      u16 spriteId = gOverworld.objects[arg0].spriteId;
      u8 temp = gOverworld.objects[arg0].direction * 3 + gDirectionFrameOffsets[gOverworld.objects[arg0].animFrame];
      u8* dest = &gBgVram.cbb4[gDirectionFrameOffsets[arg0] * 32];
      CopyOverworldSpriteFrameTilesInline(spriteId, temp, dest);
      if (gOverworld.objects[arg0].animFrame > 15)
        gOverworld.objects[arg0].animFrame = 15;
      if (gOverworld.objects[arg0].animFrame - 1 < 0)
        gOverworld.objects[arg0].animFrame = 15;
      gOverworld.objects[arg0].animFrame--;
    } else {
      LoadObjectCurrentSpriteFrame(arg0);
      if (gOverworld.objects[arg0].animFrame > 20)
        gOverworld.objects[arg0].animFrame = 20;
      if (gOverworld.objects[arg0].animFrame - 1 < 0)
        gOverworld.objects[arg0].animFrame = 20;
      gOverworld.objects[arg0].animFrame--;
    }
  } else if (gOverworld.objects[arg0].motionState == MOTION_RUNNING) {
    LoadRunningObjectSpriteFrame(arg0);
    if (gOverworld.objects[arg0].animFrame - 1 < 0)
      gOverworld.objects[arg0].animFrame = 26;
    gOverworld.objects[arg0].animFrame--;
  } else {
    gOverworld.objects[arg0].animFrame = 19;
    LoadObjectCurrentSpriteFrame(arg0);
  }
}
void SortOverworldObjectsByY (void) {
  signed short arr[15];
  u8 i;
  for (i = 0; i < 15; i++)
    arr[i] = -SHRT_MAX; //TODO
  for (i = 0; i < 15; i++) {
    s16 r4;
    u16 r3;
    u8 r5 = 0;
    while (arr[r5] >= gOverworld.objects[i].y)
      r5++;
    r4 = gOverworld.objects[i].y;
    r3 = i;
    for (; r5 < 15; r5++) {
      s16 temp = arr[r5];
      arr[r5] = r4;
      r4 = temp;

      temp = gOverworld.objectSortOrder[r5];
      gOverworld.objectSortOrder[r5] = r3;
      r3 = temp;
    }
  }
  gOverworld.playerDrawOrderIndex = 0;
  for (i = 0; i < 15; i++) {
    if (!gOverworld.objectSortOrder[i])
      gOverworld.playerDrawOrderIndex = i;
  }
}

static void SetObjectSpriteOamAndOverlayCopy (u32* arg0, u32* unused, u32* arg2, unsigned char entityId) {
  u32 r1two;
  u32 r0;
  u32 r4;
  u32 r1;
  u8 id = entityId;

  arg0[0] = 0x01C000C0;
  arg2[0] = 0x01C008C0;
  if (gOverworld.objects[id].spriteId == -1)
    return;
  if (!IsXYInMapBounds(entityId, gOverworld.objects[id].x, gOverworld.objects[id].y))
    return;
  arg0[0] |= 0x80000000;
  if (gOverworld.objects[id].enableBlending)
    *arg0 |= 0x400;
  /* The do-while(0) nesting around the gBgTileOffsetTable load is load-bearing:
     it raises id's allocation priority so id takes r4 ahead of the
     gOverworld.objects[id] address pseudo (r5), as in retail. */
  do { do { do { do { do { do { r1two = gBgTileOffsetTable[id]; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  r1two |= gSpritePaletteNums[gOverworld.objects[id].spriteId] << 12;
  r1two |= 0x800;
  arg0[1] = r1two;
  arg2[1] = r1two;
  gOverworld.objects[id].collisionTile = GetCollisionTileAtPosition(gOverworld.objects[id].x, gOverworld.objects[id].y);

  r1 = gOverworld.objects[id].y;
  r1 <<= 1;
  r1 -= gOverworld.objects[id].elevation;
  r0 = gOverworld.shakeOffsetY - 24;
  r1 += r0;
  r4 = r1 - gOverworld.objects[id].scriptYOffset;
  r4 &= 0xFF;

  r1 = gOverworld.objects[id].x;
  r1 <<= 1;
  r0 = gOverworld.shakeOffsetX - 16;
  r1 += r0;
  r1 <<= 16;
  r1 &= 0x01FF0000;
  r4 |= r1;

  arg0[0] = arg0[0] & 0xFE00FF00 | r4;
  if (!IsCollisionPassable(gOverworld.objects[id].collisionTile)) {
    r0 = arg2[0] | 0x80000000;
    r0 &= 0xFE00FF00;
    r0 |= r4;
    arg2[0] = r0;
  }
}

static void SetObjectShadowOam (struct OamData* arg0, unsigned char entityId) {
  int tempY;
  int tempX;
  int temp;

  arg0->objMode = 0; // has to come first to match (decomp_note)
  arg0->size = 0;
  arg0->affineMode = 0;
  arg0->mosaic = 0;
  arg0->bpp = 0;
  arg0->shape = 0;
  arg0->paletteNum = 0;
  arg0->y = 192;
  arg0->x = 448;

  if (gOverworld.objects[entityId].spriteId == -1 || !gOverworld.objects[entityId].hasShadow)
    return;
  if (!IsXYInMapBounds(entityId, gOverworld.objects[entityId].x, gOverworld.objects[entityId].y))
    return;

  arg0->size = 0;
  arg0->shape = 1;
  if (gOverworld.objects[entityId].enableBlending)
    arg0->objMode = 1;
  arg0->tileNum = gBgTileOffsetTable[15];
  arg0->priority = 2;
  tempY = gOverworld.objects[entityId].y * 2 - gOverworld.objects[entityId].elevation;
  arg0->y = tempY + gOverworld.shakeOffsetY;
  tempX = gOverworld.objects[entityId].x * 2;
  temp = gOverworld.shakeOffsetX - 8;
  arg0->x = tempX + temp;
}

// SetReactionBubbleOam (oam buffer)
static void SetReactionBubbleOam (struct OamData* arg0, u8 arg1) {
  int tempY;
  int tempX;
  int temp;

  arg0->objMode = 0;
  arg0->size = 0;
  arg0->affineMode = 0;
  arg0->mosaic = 0;
  arg0->bpp = 0;
  arg0->shape = 0;
  arg0->paletteNum = gReactionBubblePaletteNums[gOverworld.objects[arg1].reactionBubbleType];
  arg0->y = 192;
  arg0->x = 448;
  if (gOverworld.objects[arg1].spriteId == -1)
    return;
  if (!IsXYInMapBounds(arg1, gOverworld.objects[arg1].x, gOverworld.objects[arg1].y))
    return;

  arg0->size = 1;
  arg0->shape = 0;
  if (gOverworld.objects[arg1].enableBlending)
    arg0->objMode = 1;
  tempY = gOverworld.objects[arg1].y * 2 - gOverworld.objects[arg1].elevation;
  arg0->y = tempY - 28 + gOverworld.shakeOffsetY; // 28 = how many pixels above the entity is the reaction bubble
  tempX = gOverworld.objects[arg1].x * 2;
  temp = gOverworld.shakeOffsetX - 2;
  arg0->x = tempX + temp;
  arg0->tileNum = gRomData_001[arg1];
  arg0->priority = 1;
}

//unused?
static void SetObjectSpriteOamForImpassableTile (u32* arg0, u8 arg1) {
  u32 r2, r0, r00, r1;
  arg0[0] = 0x01C008C0;
  if (gOverworld.objects[arg1].spriteId == -1)
    return;
  if (!IsXYInMapBounds(arg1, gOverworld.objects[arg1].x, gOverworld.objects[arg1].y))
    return;
  if (IsCollisionPassable(gOverworld.objects[arg1].collisionTile))
    return;
  arg0[0] |= 0x80000000;
  arg0[1] = gBgTileOffsetTable[arg1] | 0x400;
  gOverworld.objects[arg1].collisionTile = GetCollisionTileAtPosition(gOverworld.objects[arg1].x, gOverworld.objects[arg1].y);
  arg0[0] &= 0xFE00FF00;

  r2 = gOverworld.objects[arg1].y * 2 - gOverworld.objects[arg1].elevation;
  r0 = gOverworld.shakeOffsetY - 24;
  r2 += r0;
  r2 -= gOverworld.objects[arg1].scriptYOffset;

  r1 = gOverworld.objects[arg1].x * 2;
  r00 = gOverworld.shakeOffsetX - 16;
  r1 += r00;
  r1 <<= 16;
  r2 |= r1;

  arg0[0] |= r2;
}

// Set portrait OAM (oam buffer)
void SetPortraitOam (struct OamData* arg0, enum PortraitPosition position) {
  if (position == PORTRAIT_POSITION_AUTO) {
    position = PORTRAIT_POSITION_LEFT;
    // display portrait to the right if player's x coord < 60
    if (gOverworld.objects[0].x < 60)
      position = PORTRAIT_POSITION_RIGHT;
  }
  switch (position) {
    case PORTRAIT_POSITION_LEFT:
      arg0->objMode = 0;
      arg0->mosaic = 0;
      arg0->bpp = 1;
      arg0->size = 3;
      arg0->shape = 0;
      arg0->priority = 0;
      arg0->tileNum = 256;
      arg0->y = 48;
      arg0->x = 8;
      break;
    case PORTRAIT_POSITION_RIGHT:
      arg0->objMode = 0;
      arg0->mosaic = 0;
      arg0->bpp = 1;
      arg0->size = 3;
      arg0->shape = 0;
      arg0->priority = 0;
      arg0->tileNum = 256;
      arg0->y = 48;
      arg0->x = 168;
      break;
    case PORTRAIT_POSITION_OFF_SCREEN:
      HideOamSprite(arg0); // move sprite(oam) off screen (clears a bunch of stuff like setting tileNum to 0 etc)
      break;
  }
}

/*
static void WriteAllObjectSpriteAndShadowOam (void) {
  u8 i;
  for (i = 0; i < 15; i++)
    SetObjectSpriteOamAndOverlayCopy(&gOamBuffer/*struct of u32s?*[(i + 97) * 2], &gOamBuffer[(i + 67) * 2],
                &gOamBuffer[(i + 82) * 2], gOverworld.objectSortOrder[i]);
  for (i = 0; i < 15; i++) {
    SetObjectShadowOam(&gOamBuffer[], gOverworld.objectSortOrder[i]);
  }
}*/

void WriteAllObjectSpriteAndShadowOam (void) {
  u8 i;
  struct OamData* oam = gOamBuffer;
  for (i = 0; i < 15; i++)
    SetObjectSpriteOamAndOverlayCopy(&((u32 *)gOamBuffer)[(i + 97) * 2], &((u32 *)gOamBuffer)[(i + 67) * 2],
                &((u32 *)gOamBuffer)[(i + 82) * 2], gOverworld.objectSortOrder[i]);
  for (i = 0; i < 15; i++)
    SetObjectShadowOam(&oam[i + 112], gOverworld.objectSortOrder[i]);
}
void UploadOverworldGraphicsBuffers (void) {
  LoadBgOffsets();
  LoadOam();
  LoadVRAM();
  LoadPalettes();
#if MOD_SHOW_PIXEL_COORDS
  UpdatePixelCoordsOverlay();
#endif
}

void UploadPortraitAndTextboxGraphics (void) {
  // todo: replace vram pointers
  CpuCopy32(gBgVram.sbb1B, (void*)0x600D800, 0xE20);
  CpuCopy32(gBgVram.sbb1D, (void*)0x600E800, 0x100);
  LoadObjVRAM();
  LoadPalettes();
  LoadOam();
}

void UploadScriptTextboxGraphicsOnVBlank (void) {
  // todo: replace vram pointers
  CpuCopy32(gBgVram.sbb1B, (void*)0x600D800, 0xE20);
  CpuCopy32(gBgVram.sbb1D, (void*)0x600E800, 0x100);
  LoadOam();
}

static void ClearAllOamBufferEntries (void) {
  u8 i;
  for (i = 0; i < 128; i++)
    HideOamSprite(gOamBuffer + i);
}

// inline
void OverworldLoadGraphics (void) {
  REG_DISPCNT = 0;
  REG_BLDCNT = 0;
  CopyOverworldBgGraphics();
  SetBg3Regs();
  SetBg2Regs();
  SetBg1Regs();
  SetBg0Data();
  LoadSpriteGraphics();
  if (CheckFlag(0xF3)) // tint effects
    ConvertPaletteRangeToTintedGrayscale(gPaletteBuffer, 0x10, 0x1FF);
  if (CheckFlag(0xF0))
    DarkenPaletteRange(gPaletteBuffer, 0x10, 0x1FF, 6);
  if (CheckFlag(0xEF)) // completely black
    ClearPaletteRange(gPaletteBuffer, 0x10, 0xFF);
  REG_BLDY = 7;
  WaitForVBlank();
  UploadOverworldGraphicsBuffers();
  REG_WINOUT = 0x3D3F;
  OverworldSetRegDispcnt();
}

void SetBg3Regs (void) {
  REG_BG3CNT = 0x1783;
  gBG3VOFS = 0;
  gBG3HOFS = 8;
}

void SetBg2Regs (void) {
  REG_BG2CNT = 0x1F82;
  gBG2VOFS = 0;
  gBG2HOFS = 8;
}

void SetBg1Regs (void) {
  REG_BG1CNT = 0x1E81;
  gBG1VOFS = 0;
  gBG1HOFS = 8;
}

void SetBg0Data (void) {
  REG_BG0CNT = 0x1D0C;
  gBG0VOFS = 0;
  gBG0HOFS = 8;
  LZ77UnCompWram(gEmptyTextboxTiles, gVramBuffer + 0xD800);   // copy textbox tiles (empty)
  CpuCopy16(gTextboxTilemap, gVramBuffer + 0xE800, 0x500); // copy tilemap (240x160p = 32x20t)
}

// load object gfx? (objects being interactable entities in the overworld (16 of them can be present at a time))
void LoadSpriteGraphics (void) {
  ClearAllOamBufferEntries();
  SortOverworldObjectsByY();
  LoadAllObjectFrameTilesAndReactions();
  WriteAllObjectSpriteAndShadowOam();
#if MOD_DUEL_ICON
  if (MOD_ON(DUEL_ICON))
    DrawDuelIcons();
#endif
#if MOD_SHINY_ZONES
  if (MOD_ON(SHINY_ZONES))
    DrawShinySparkles();
#endif
#if MOD_THOUGHT_BUBBLES
  DrawThoughtBubble();
#endif
}

void SetOamEntryPositionWithOffset (struct OamData* arg0, u8 arg1, u8 arg2) {
  arg0->y = arg2 + 232; //-24??
  arg0->x = arg1 - 16;
}

void SetOamPriorityFromCollisionTile (struct OamData* arg0, u16 arg1) {
  arg0->priority = 2;
  if (!IsCollisionPassable(arg1))
    arg0->priority = 1;
}

void RefreshOverworldSpritesWithoutAnimation (void) {
  SortOverworldObjectsByY();
  WriteAllObjectSpriteAndShadowOam();
#if MOD_DUEL_ICON
  if (MOD_ON(DUEL_ICON))
    DrawDuelIcons();
#endif
#if MOD_SHINY_ZONES
  if (MOD_ON(SHINY_ZONES))
    DrawShinySparkles();
#endif
#if MOD_THOUGHT_BUBBLES
  DrawThoughtBubble();
#endif
#if MOD_SHOW_PIXEL_COORDS
  UpdatePixelCoordsOverlay();
#endif
  SetVBlankCallback(RefreshOverworldOffsetsAndOamOnVBlank);
  WaitForVBlank();
  CpuFastCopy(gBgVram.cbb4, (void*)0x6010000, 0x4000);
}

void UpdateScreenShakeBackgroundOffsets (void);

void RefreshOverworldSpritesAfterMovement (void) {
  UpdateObjectSpriteAnimationFrame(0);
  if (gOverworld.objects[13].isFollower)
    UpdateObjectSpriteAnimationFrame(13);
  if (gOverworld.objects[14].isFollower)
    UpdateObjectSpriteAnimationFrame(14);
  UpdateScreenShakeBackgroundOffsets();
  SortOverworldObjectsByY();
  WriteAllObjectSpriteAndShadowOam();
#if MOD_DUEL_ICON
  if (MOD_ON(DUEL_ICON))
    DrawDuelIcons();
#endif
#if MOD_SHINY_ZONES
  if (MOD_ON(SHINY_ZONES))
    DrawShinySparkles();
#endif
#if MOD_THOUGHT_BUBBLES
  DrawThoughtBubble();
#endif
#if MOD_SHOW_PIXEL_COORDS
  UpdatePixelCoordsOverlay();
#endif
  SetVBlankCallback(RefreshOverworldOffsetsAndOamOnVBlank);
  WaitForVBlank();
  CpuFastCopy(gBgVram.cbb4, (void*)0x6010000, 0x4000);
}

void SetNextMapIdStateAndConnection (u16 id, u16 state, u16 connection) {
  gOverworld.map.nextMapId = id;
  gOverworld.map.nextMapState = state;
  gOverworld.map.nextConnection = connection;
}

// inline
void LoadInitialPlayerHouseMap (void) {
  SetMapIdAndState(9, 1, 0);
  InitOverworld();
}

// inline
void ReloadOverworldGraphicsWithoutTint (void) {
  REG_DISPCNT = 0;
  REG_BLDCNT = 0;
  CopyOverworldBgGraphics();
  SetBg3Regs();
  SetBg2Regs();
  SetBg1Regs();
  SetBg0Data();
  LoadSpriteGraphics();
  REG_BLDY = 7;
  WaitForVBlank();
  UploadOverworldGraphicsBuffers();
  OverworldSetRegDispcnt();
}

// inline
void CopyReactionBubbleTilesToObjectVram (u8 arg0) {
  u32 i, j;
  u8* dest = &gBgVram.cbb4[gEntityTileOffsets[arg0] * 32];
  const u8* src = &ReactionBubbleTiles[gReactionBubbleOffsets[gOverworld.objects[arg0].reactionBubbleType] * 32];
  for (i = 0; i < 2; dest += 0x3C0, src += 0x1C0, i++)
    for (j = 0; j < 64; j++)
      *dest++ = *src++;
}

// inline
void CopyOverworldSpriteFrameTiles (int spriteId, int arg1, u8* dest) {
  u16 spriteId_u16 = spriteId;
  u8 arg1_u8 = arg1;
#ifdef PACK_DATA
  CopyPackedSpriteFrame(spriteId_u16, arg1_u8, dest);
#else
  u32 i, j;
  u8* src = gOverworldEntitySprites[spriteId_u16] + gEntitySpriteTileOffsets[arg1_u8] * 32;

  for (i = 0; i < 4; dest += 0x380, src += 0x180, i++)
    for (j = 0; j < 128; j++)
      *dest++ = *src++;
#endif
}

// inline?
void CopyFlippingObjectSpriteFrame (u8 objectId) {
  u16 spriteId = gOverworld.objects[objectId].spriteId;
  u8 temp = gOverworld.objects[objectId].direction * 3 + gDirectionFrameOffsets[gOverworld.objects[objectId].animFrame];
  u8* dest = &gBgVram.cbb4[gDirectionFrameOffsets[objectId] * 32];
  CopyOverworldSpriteFrameTilesInline(spriteId, temp, dest);
}

void DecrementObjectWalkAnimationCounter (u8 objectId) {
  if (gOverworld.objects[objectId].animFrame > 20)
    gOverworld.objects[objectId].animFrame = 20;
  if (gOverworld.objects[objectId].animFrame - 1 < 0)
    gOverworld.objects[objectId].animFrame = 20;
  gOverworld.objects[objectId].animFrame--;
}

void DecrementObjectRunAnimationCounter (u8 objectId) {
  if (gOverworld.objects[objectId].animFrame - 1 < 0)
    gOverworld.objects[objectId].animFrame = 26;
  gOverworld.objects[objectId].animFrame--;
}

//unused?
static void DecrementFlippingObjectAnimationCounter (u8 objectId) {
  if (gOverworld.objects[objectId].animFrame > 15)
    gOverworld.objects[objectId].animFrame = 15;
  if (gOverworld.objects[objectId].animFrame - 1 < 0)
    gOverworld.objects[objectId].animFrame = 15;
  gOverworld.objects[objectId].animFrame--;
}

void ResetObjectAnimationToIdleFrame (int objectId) {
  u8 objectId_u8 = objectId;
  gOverworld.objects[objectId_u8].animFrame = 19;
}

void WriteAllReactionBubbleOam (void) {
  u8 i;
  struct OamData* oam = gOamBuffer;
  for (i = 0; i < 15; i++)
    SetReactionBubbleOam(&oam[67 + i], gOverworld.objectSortOrder[i]);
}

void RefreshOverworldOffsetsAndOamOnVBlank (void) {
  LoadBgOffsets();
  LoadOam();
}

void UploadChangedObjectSpriteTiles (void) {
  WaitForVBlank();
  CpuFastCopy(gBgVram.cbb4, (void*)0x06010000, 0x2000);
  LoadPalettes();
}

void RefreshOverworldObjectsAndTextboxForScript (void) {
  SortOverworldObjectsByY();
  WriteAllObjectSpriteAndShadowOam();
  UpdateScreenShakeBackgroundOffsets();
  SetVBlankCallback(LoadBgOffsets);
  WaitForVBlank();
  LoadOam();
  CpuCopy32(gBgVram.sbb1B, (void*)0x0600D800, 0xE20);
#if MOD_SHOW_PIXEL_COORDS
  UpdatePixelCoordsOverlay();
#endif
}

void RefreshOverworldObjectsAfterScriptMove (void) {
  SortOverworldObjectsByY();
  WriteAllObjectSpriteAndShadowOam();
  UpdateScreenShakeBackgroundOffsets();
  SetVBlankCallback(LoadBgOffsets);
  WaitForVBlank();
  LoadOam();
  CpuFastCopy(gBgVram.cbb4, (void*)0x06010000, 0x2000);
#if MOD_SHOW_PIXEL_COORDS
  UpdatePixelCoordsOverlay();
#endif
}

void RefreshReactionBubbleOamForScript (void) {
  u8 i;
  struct OamData* oam = gOamBuffer;
  for (i = 0; i < 15; i++)
    SetReactionBubbleOam(&oam[67 + i], gOverworld.objectSortOrder[i]);
  UpdateScreenShakeBackgroundOffsets();
  SetVBlankCallback(LoadBgOffsets);
  WaitForVBlank();
  LoadCharblock5();
  LoadOam();
}

void LoadEffectCharblock5PalettesAndBlending (void) {
  LoadCharblock5();
  LoadPalettes();
  LoadBlendingRegs();
}

static inline void MoveObjectInDirectionAndUpdateSpriteInline (u8 objId, u8 direction) {
  s16 arr[4];
  gOverworld.objects[objId].direction = direction;
  ComputeCardinalWalkDisplacement(objId, direction, arr);
  gOverworld.objects[objId].x += arr[0];
  gOverworld.objects[objId].y += arr[1];
  UpdateObjectElevation(objId);
  UpdateObjectSpriteAnimationFrame(objId);
}

void UpdateFollowersAndWanderingObjects (void) {
  int i;
  UpdateFollowerObjects();
  for (i = 1; i < 15; i++) {
    if (gOverworld.objects[i].wander != 1)
      continue;
    if (gOverworld.objects[i].wanderTimer > 1) {
      if (gOverworld.objects[i].wanderTimer % 2 == 0)
        MoveObjectInDirectionAndUpdateSpriteInline(i, gOverworld.objects[i].direction);
      gOverworld.objects[i].wanderTimer--;
    }
    else if (gOverworld.objects[i].wanderTimer == 1) {
      ResetObjectAnimationToIdleFrame(i);
      MoveObjectInDirectionAndUpdateSpriteInline(i, gOverworld.objects[i].direction);
      gOverworld.objects[i].wanderTimer--;
    }
    else if (!RandRangeU8(0, 20)) {
      gOverworld.objects[i].direction = RandRangeU8(0, 3);
      gOverworld.objects[i].wanderTimer = RandRangeU8(5, 20) * 4;
    }
  }
}

static inline void MoveObjectByDirectionCodeInline (u8 objId, u8 arg1) {
  s16 arr[4];
  ComputeFollowerStepDisplacement(objId, arg1, arr);
  gOverworld.objects[objId].x += arr[0];
  gOverworld.objects[objId].y += arr[1];
  UpdateObjectElevation(objId);
  UpdateObjectSpriteAnimationFrame(objId);
}

static inline void ComputeFollowerTargetPositionInline (s16* arr, u8 i) {
  arr[0] = gOverworld.objects[0].x + gObjectTouchOffsetX[i][gOverworld.objects[0].direction];
  arr[1] = gOverworld.objects[0].y + gObjectTouchOffsetY[i][gOverworld.objects[0].direction];
}

void UpdateFollowerObjects (void) {
  u8 i;
  //TODO: replace 2 with NUM_FOLLOWERS?
  s16 arr[2];
  for (i = 0; i < 2; i++) {
    s8 r3;
    ComputeFollowerTargetPositionInline(arr, i);
    r3 = 0;
    if (arr[0] == gOverworld.objects[i + 13].x)
      r3 = 1;
    if (arr[0] > gOverworld.objects[i + 13].x)
      r3 = 2;
    if (arr[1] == gOverworld.objects[i + 13].y)
      r3 += 3;
    if (arr[1] > gOverworld.objects[i + 13].y)
      r3 += 6;
    if (!gOverworld.objects[i + 13].isFollower)
      continue;
    gOverworld.objects[i + 13].motionState = MOTION_STATIONARY;
    if (r3 == 4)
      gOverworld.objects[i + 13].direction = gOverworld.objects[0].direction;
    else {
      MoveObjectByDirectionCodeInline(i + 13, r3);
    }
  }
}

u8 IsOverworldBackground1Enabled (void) {
  if (gOverworld.map.id == LOCATION_EGYPT_MARIK_ROOM && !CheckFlag(0xE2))
    return 0;
  return 1;
}

static inline u8 IsOverworldBackground1EnabledInline (void) {
  if (gOverworld.map.id == LOCATION_EGYPT_MARIK_ROOM && !CheckFlag(0xE2))
    return 0;
  return 1;
}


//TODO: rename these 2 funcs
void OverworldSetRegDispcnt (void) {
  if (!IsOverworldBackground1EnabledInline())
    REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_OBJWIN_ON;
  else
    REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_OBJWIN_ON;
}

void OverworldSetRegDispcnt2 (void) {
  if (!IsOverworldBackground1EnabledInline())
    REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN1_ON | DISPCNT_OBJWIN_ON;
  else
    REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN1_ON | DISPCNT_OBJWIN_ON;
}
// inline?
void CopyOverworldEntityPalettesToBuffer (void) {
  CpuCopy16(gOverworldEntityPalettes, gPaletteBuffer + 256, 0x180);
}
// inline?
void CopyTextboxFontPaletteToBuffer (void) {
  CpuCopy16(gFontColorPalette, gPaletteBuffer, 0x20);
}

void CopyMapPalettesToBuffer (void) {
  CpuCopy16(gMapPaletteTable[gOverworld.map.id], gPaletteBuffer + 0x10, 0x1E0);
}

void CopyAllOverworldPalettesToBuffer (void) {
  CpuCopy16(gOverworldEntityPalettes, gPaletteBuffer + 256, 0x180);
  CpuCopy16(gFontColorPalette, gPaletteBuffer, 0x20); // font palette?
  CpuCopy16(gMapPaletteTable[gOverworld.map.id], gPaletteBuffer + 0x10, 0x1E0);
}

// inline
void MoveObjectInDirectionAndUpdateSprite (u8 objId, u8 direction) {
  s16 arr[4];
  gOverworld.objects[objId].direction = direction;
  ComputeCardinalWalkDisplacement(objId, direction, arr);
  gOverworld.objects[objId].x += arr[0];
  gOverworld.objects[objId].y += arr[1];
  UpdateObjectElevation(objId);
  UpdateObjectSpriteAnimationFrame(objId);
}

// inline
void MoveObjectByDirectionCode (u8 objId, u8 arg1) {
  s16 arr[4];
  ComputeFollowerStepDisplacement(objId, arg1, arr);
  gOverworld.objects[objId].x += arr[0];
  gOverworld.objects[objId].y += arr[1];
  UpdateObjectElevation(objId);
  UpdateObjectSpriteAnimationFrame(objId);
}

int GetFollowerPresenceFlags (void) {
  // Load-bearing int return: InitOverworld's bit tests need the call
  // result as an SI register (see there); the (s8) cast keeps this
  // callee's retail sign-extension of the flags byte.
  return (s8)gOverworld.followerPresenceFlags;
}

void ComputeFollowerTargetPosition (s16* arr, u8 i) {
  arr[0] = gOverworld.objects[0].x + gObjectTouchOffsetX[i][gOverworld.objects[0].direction];
  arr[1] = gOverworld.objects[0].y + gObjectTouchOffsetY[i][gOverworld.objects[0].direction];
}

void SettleFollowersAfterSpawn (void) {
  int i;
  for (i = 0; i < 10; i++)
    UpdateFollowerObjects();
  for (i = 0; i < 2; i++)
    if (gOverworld.objects[i + 13].isFollower) {
      gOverworld.objects[i + 13].direction = gOverworld.objects[0].direction;
      gOverworld.objects[i + 13].animFrame = 19;
    }
}

void FadeOutMusicAndScreen (u8 arg0) {
  FadeOutAllMusic(arg0);
  CmdFadeScreen(arg0);
}

void EmptyFunc_804F76C (void) {
}

void PlayOverworldMusic (void) {
  PlayMusic(gOverworld.music);
}

//0xE2FB95 text data..
//byte 0 and 1  (?)
//halfword 2-3 (portrait)
//byte 4 (position of portrait?)

//40 33 22 01 7C 38 00 00
//E2AF41
//40 33 54 01 7C 38 15 5E 36
//       ^          ^
// sound effect  gfx effect?
//effects:
//0 = obtaining slifer
//1 = obtaining slifer scene 2?
//2 = obtaining obelisk
//3 = obtaining obelisk scene 2?
//4 = obtaining ra
//5 = obtaining ra scene 2?
//6 = mokuba helicopter
//7 = red eyes slide
//8 = dark magician slide
//9 = blue eyes slide
//A = joey-yugi-kaiba
//B = red eyes, dark magician, blue eyes attack
//C = Harpie Lady Sisters slide
//D = Harpie Lady Sisters attack
//E = Jinzo slide
//F = Jinzo attack
//10 = Dragon Master Knight slide
//11 = Dragon Master Knight Attack
//12 = Blue eyes attack (from below)
//13 = Blue eyes attack (from above)
//14 = Blue eyes ultimate fusion with black luster
//15 = Exodia attack
//16 = ra phoneix mode (unused?)
//17 = explosion
//18 = bandid keith revival
//19 = Jinzo attack from below
//1A = gathering all millennium items
//1B = Slifer attacking ra sphere mode
//1C = Slifer attacking
//1D = Slifer slide
//1E = Obelisk slide
//1F = Ra slide
//20 = Slifer Ra(battle mode) Obelisk attack
//21 = ?
//22 = reshef chamber (beam?) effect
//23 = ?
//24 = reshef defeat sparks
//25 = mako with robo monkeys and espa roba with brothers
//26 = dark magician attack from below (vs Para/Dox in dungeon?)
//27 = red eyes black dragon attack 
//28 = 
