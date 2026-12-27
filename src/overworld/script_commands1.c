#include "global.h"

// displacement of 1px based on direction
extern s8 gDirectionDeltaX[]; //x
extern s8 gDirectionDeltaY[]; //y

extern s16 gBlendListF[];
extern s8 gFrameWaitList[]; // how many frames to wait?
extern s8 gBlendListE[];

extern const struct {int a, b;} gReactionPathTable[][27];

int CheckSpecialPasswordFlag2 (u16);
void RefreshReactionBubbleOamForScript (void);
void CopyReactionBubbleTilesToObjectVram (int);

void CmdMoveObject (u8 obj, u8 direction, u8 distance, u8 arg3, struct ScriptCtx *script) {
  int i;
  script->portraitShown = 0;
  HidePortraitWindow(script);
  gOverworld.objects[obj].direction = direction;
  for (i = 0; i < distance; i++) {
    gOverworld.objects[obj].x += gDirectionDeltaX[direction];
    gOverworld.objects[obj].y += gDirectionDeltaY[direction];
    UpdateObjectElevation(obj);
    DecrementObjectWalkAnimationCounter(obj);
    LoadObjectCurrentSpriteFrame(obj);
    RefreshOverworldObjectsAfterScriptMove();
    RefreshOverworldObjectsAfterScriptMove();
  }
  gOverworld.objects[obj].wander = 0;
  if (arg3 == 1)
    gOverworld.objects[obj].wander = 1;
  ResetObjectAnimationToIdleFrame(obj);
  LoadObjectCurrentSpriteFrame(obj);
  RefreshOverworldObjectsAfterScriptMove();
}



void CmdShowObject (u8 obj, s16 x, s16 y, u16 arg3, u8 arg4, u8 arg5_unused, struct ScriptCtx *script) {
  int i;
  switch (arg4) {
    case 0:
      gOverworld.objects[obj].x = x;
      gOverworld.objects[obj].y = y;
      gOverworld.objects[obj].wander = 0;
      UpdateObjectElevation(obj);
      CopyOverworldSpriteFrameTiles(gOverworld.objects[obj].spriteId,
                  gOverworld.objects[obj].direction * 3 + arg3,
                  gBgVram.cbb4 + gBgTileOffsetTable[obj] * 32);
      RefreshOverworldObjectsAndTextboxForScript();
      break;
    case 1:
      gOverworld.objects[obj].enableBlending = 1;
      REG_BLDCNT = 0xE40;
      gOverworld.objects[obj].x = x;
      gOverworld.objects[obj].y = y;
      gOverworld.objects[obj].wander = 0;
      UpdateObjectElevation(obj);
      CopyOverworldSpriteFrameTiles(gOverworld.objects[obj].spriteId,
                  gOverworld.objects[obj].direction * 3 + arg3,
                  gBgVram.cbb4 + gBgTileOffsetTable[obj] * 32);
      for (i = 16; i >= 0; i--) {
        REG_BLDALPHA = ((i & 31) << 8) | ((16 - i) & 31);
        RefreshOverworldObjectsAndTextboxForScript();
        RefreshOverworldObjectsAndTextboxForScript();
        RefreshOverworldObjectsAndTextboxForScript();
        RefreshOverworldObjectsAndTextboxForScript();
      }
      break;
    case 2:
      gOverworld.objects[obj].x = x;
      gOverworld.objects[obj].y = y;
      gOverworld.objects[obj].wander = 0;
      UpdateObjectElevation(obj);
      CopyOverworldSpriteFrameTiles(gOverworld.objects[obj].spriteId,
                  gOverworld.objects[obj].direction * 3 + arg3,
                  gBgVram.cbb4 + gBgTileOffsetTable[obj] * 32);
      for (i = 0; gBlendListF[i] != -1; i++) {
        gOverworld.objects[obj].scriptYOffset = gBlendListF[i];
        RefreshOverworldObjectsAndTextboxForScript();
      }
      break;
    case 3:
      gOverworld.objects[obj].x = x;
      gOverworld.objects[obj].y = y;
      gOverworld.objects[obj].wander = 0;
      gOverworld.objects[obj].hasShadow = 1;
      UpdateObjectElevation(obj);
      CopyOverworldSpriteFrameTiles(gOverworld.objects[obj].spriteId,
                  gOverworld.objects[obj].direction * 3 + arg3,
                  gBgVram.cbb4 + gBgTileOffsetTable[obj] * 32);
      RefreshOverworldObjectsAndTextboxForScript();
      break;
    case 4:
      gOverworld.objects[obj].x = x;
      gOverworld.objects[obj].y = y;
      gOverworld.objects[obj].wander = 0;
      gOverworld.objects[obj].hasShadow = 0;
      UpdateObjectElevation(obj);
      CopyOverworldSpriteFrameTiles(gOverworld.objects[obj].spriteId,
                  gOverworld.objects[obj].direction * 3 + arg3,
                  gBgVram.cbb4 + gBgTileOffsetTable[obj] * 32);
      RefreshOverworldObjectsAndTextboxForScript();
      break;
  }
}

void BlinkObjectsOffscreen (u16 arg0, struct ScriptCtx* script) {
  u16 sp[15][3];
  u8 i;
  script->portraitShown = 0;
  HidePortraitWindow(script);
  for (i = 0; i < 15; i++) {
    sp[i][0] = gOverworld.objects[i].x;
    sp[i][1] = gOverworld.objects[i].y;
    sp[i][2] = gOverworld.objects[i].elevation;
  }
  for (i = 0; gFrameWaitList[i] != -1; i++) {
    u8 j;
    u16 mask = 1;

    for (j = 0; j < 15; mask <<= 1, j++)
      if (arg0 & mask) {
        gOverworld.objects[j].x = sp[j][0];
        gOverworld.objects[j].y = sp[j][1];
        gOverworld.objects[j].elevation = sp[j][2];
      }

    for (j = 0; j < gFrameWaitList[i]; j++)
      RefreshOverworldObjectsAfterScriptMove();

    i++;

    for (mask = 1, j = 0; j < 15; mask <<= 1, j++)
      if (arg0 & mask) {
        gOverworld.objects[j].x = 0xC0;
        gOverworld.objects[j].y = 0xC0;
        gOverworld.objects[j].elevation = 0;
      }

    for (j = 0; j < gFrameWaitList[i]; j++)
      RefreshOverworldObjectsAfterScriptMove();
  }
}

void CmdObjectEffect (u16 arg0, u8 arg1, struct ScriptCtx* script) {
  int i, ii;
  u16 mask;
  switch (arg1) {
    case 0:
      script->portraitShown = 0;
      HidePortraitWindow(script);
      for (mask = 1, i = 0; i < 15; mask <<= 1, i++)
        if (arg0 & mask) {
          gOverworld.objects[i].wander = 0;
          gOverworld.objects[i].hasShadow = 0;
          gOverworld.objects[i].facePlayer = 0;
          gOverworld.objects[i].direction = 4;
          gOverworld.objects[i].animFrame = 0;
          LoadObjectCurrentSpriteFrame(i);
        }
      RefreshOverworldObjectsAfterScriptMove();
      break;
    case 1:
      script->portraitShown = 0;
      HidePortraitWindow(script);
      for (ii = 0; gBlendListE[ii] != -1; ii++) {
        for (mask = 1, i = 0; i < 15; mask <<= 1, i++)
          if (arg0 & mask)
            gOverworld.objects[i].scriptYOffset = gBlendListE[ii];
        RefreshOverworldObjectsAfterScriptMove();
      }
      break;
    case 2:
      BlinkObjectsOffscreen(arg0, script);
      break;
  }
}

void CmdWalkObjectX (u8 obj, u8 arg1, struct ScriptCtx* script) {
  int distance, i;
  s16 temp;

  script->portraitShown = 0;
  HidePortraitWindow(script);
  temp = arg1;
  if (arg1 > 223) {
    temp = (s8)arg1; // implementation defined?
  }
  gOverworld.objects[obj].direction = 3;
  distance = temp - gOverworld.objects[obj].x;
  if (gOverworld.objects[obj].x > temp) {
    gOverworld.objects[obj].direction = 1;
    distance = gOverworld.objects[obj].x - temp;
  }
  for (i = 0; i < distance; i++) {
    // Paradox brothers sound effect
    if (gOverworld.objects[obj].spriteId == 122 || gOverworld.objects[obj].spriteId == 123)
      if (i % 15 == 0)
        PlayMusic(MUSIC_313);

    gOverworld.objects[obj].x += gDirectionDeltaX[gOverworld.objects[obj].direction];
    gOverworld.objects[obj].y += gDirectionDeltaY[gOverworld.objects[obj].direction];
    UpdateObjectElevation(obj);
    DecrementObjectWalkAnimationCounter(obj);
    LoadObjectCurrentSpriteFrame(obj);
    RefreshOverworldObjectsAfterScriptMove();
    RefreshOverworldObjectsAfterScriptMove();
  }
  gOverworld.objects[obj].wander = 0;
  ResetObjectAnimationToIdleFrame(obj);
  LoadObjectCurrentSpriteFrame(obj);
  RefreshOverworldObjectsAfterScriptMove();
}

void CmdWalkObjectY (u8 obj, u8 arg1, struct ScriptCtx* script) {
  int distance, i;
  s16 temp;

  script->portraitShown = 0;
  HidePortraitWindow(script);

  temp = arg1;
  if (arg1 > 223) {
    temp = (s8)arg1; // implementation defined?
  }
  gOverworld.objects[obj].direction = 0;
  distance = temp - gOverworld.objects[obj].y;
  if (gOverworld.objects[obj].y > temp) {
    gOverworld.objects[obj].direction = 2;
    distance = gOverworld.objects[obj].y - temp;
  }
  for (i = 0; i < distance; i++) {
    gOverworld.objects[obj].x += gDirectionDeltaX[gOverworld.objects[obj].direction];
    gOverworld.objects[obj].y += gDirectionDeltaY[gOverworld.objects[obj].direction];
    UpdateObjectElevation(obj);
    DecrementObjectWalkAnimationCounter(obj);
    LoadObjectCurrentSpriteFrame(obj);
    RefreshOverworldObjectsAfterScriptMove();
    RefreshOverworldObjectsAfterScriptMove();
  }
  gOverworld.objects[obj].wander = 0;
  ResetObjectAnimationToIdleFrame(obj);
  LoadObjectCurrentSpriteFrame(obj);
  RefreshOverworldObjectsAfterScriptMove();
}

void CmdReaction(u8 reaction, u16 arg1, struct ScriptCtx* script) {
  unsigned i;
  script->portraitShown = 0;
  HidePortraitWindow(script);
  for (i = 0; gReactionPathTable[reaction][i].a != -1; i++) {
    int j;
    u16 mask;
    for (mask = 1, j = 0; j < 15; mask <<= 1, j++) {
      if (arg1 & mask) {
        gOverworld.objects[j].reactionBubbleType = gReactionPathTable[reaction][i].a;
        CopyReactionBubbleTilesToObjectVram(j);
      }
    }
    RefreshReactionBubbleOamForScript();
    for (j = 1; j < gReactionPathTable[reaction][i].b; j++)
      RefreshReactionBubbleOamForScript();
  }
}

inline void TestDefeatedArkanaThroughStrings (struct ScriptCtx* script) {
  script->choiceSelection = 0;
  if (CheckFlag(0x52) && CheckFlag(0x53) &&
      CheckFlag(0x54) && CheckFlag(0x55) && CheckFlag(0x56))
    script->choiceSelection = 1;
}

inline void TestSpecialPassword2Flag0 (struct ScriptCtx* script) {
  script->choiceSelection = 0;
  if (CheckSpecialPasswordFlag2(0) == 1)
    script->choiceSelection = 1;
}

inline void TestSpecialPassword2Flag1 (struct ScriptCtx* script) {
  script->choiceSelection = 0;
  if (CheckSpecialPasswordFlag2(1) == 1)
    script->choiceSelection = 1;
}

inline void TestCanAfford1000Domino (struct ScriptCtx* script) {
  script->choiceSelection = 0;
  if (CanAfford(1000) == 1)
    script->choiceSelection = 1;
}

void CmdConditionCheck (struct ScriptCtx* script, u8 arg1) {
  switch (arg1) {
    case 0:
      TestDefeatedArkanaThroughStrings(script);
      break;
    case 1:
      TestSpecialPassword2Flag0(script);
      break;
    case 2:
      TestSpecialPassword2Flag1(script);
      break;
    case 3:
      TestCanAfford1000Domino(script);
      break;
  }
}

//unused? inline?
void PlaceObjectAtPosition (u8 obj, s16 x, s16 y, struct ScriptCtx* script) {
  script->portraitShown = 0;
  HidePortraitWindow(script);
  gOverworld.objects[obj].x = x;
  gOverworld.objects[obj].y = y;
  UpdateObjectElevation(obj);
  LoadObjectCurrentSpriteFrame(obj);
  RefreshOverworldObjectsAndTextboxForScript();
}

void CmdSetObjectPosition (u8 obj, s16 x, s16 y, u16 arg3, struct ScriptCtx* script) {
  gOverworld.objects[obj].x = x;
  gOverworld.objects[obj].y = y;
  gOverworld.objects[obj].wander = 0;
  UpdateObjectElevation(obj);
  CopyOverworldSpriteFrameTiles(gOverworld.objects[obj].spriteId,
              gOverworld.objects[obj].direction * 3 + arg3,
              gBgVram.cbb4 + gBgTileOffsetTable[obj] * 32);
  RefreshOverworldObjectsAndTextboxForScript();
}

void CmdSwapObjectSprite (u8 obj, u8 arg1, struct ScriptCtx* script) {
  script->portraitShown = 0;
  HidePortraitWindow(script);
  gOverworld.objects[obj].spriteId = arg1;
  LoadObjectCurrentSpriteFrame(obj);
  UploadChangedObjectSpriteTiles();
}

// move object faster (twice the "normal" speed)
void CmdSlideObject (u8 obj, u8 direction, u8 distance, struct ScriptCtx* script) {
  int i;

  script->portraitShown = 0;
  HidePortraitWindow(script);
  for (i = 0; i < distance / 2; i++) {
    gOverworld.objects[obj].x += gDirectionDeltaX[direction] * 2;
    gOverworld.objects[obj].y += gDirectionDeltaY[direction] * 2;
    UpdateObjectElevation(obj);
    LoadObjectCurrentSpriteFrame(obj);
    RefreshOverworldObjectsAfterScriptMove();
  }
  gOverworld.objects[obj].wander = 0;
  ResetObjectAnimationToIdleFrame(obj);
  LoadObjectCurrentSpriteFrame(obj);
  RefreshOverworldObjectsAfterScriptMove();
}

void CmdFadeScreen (u8 arg0) {
  int i, temp;
  HidePortrait();
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0xFF;
  REG_WINOUT = 0x3D3E;
  for (i = 0; i < 16; i++) {
    REG_BLDY = i;
    temp = arg0;
    while (--temp != -1)
      RefreshOverworldObjectsAndTextboxForScript();
  }
}
