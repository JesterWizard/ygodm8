#include "global.h"
#include "mods.h"
#include "ui_mods.h"
#include "mods.h"
#include "ui_mods.h"
#include "common-chax.h"
#include "casino.h"
#include "custom_events.h"

static void RunScriptLoop (struct ScriptCtx*);
void ExecuteScriptCommand (struct ScriptCtx *);
void UpdateScriptParagraphWait (struct ScriptCtx *);
void UpdateScriptChoice (struct ScriptCtx *);
void ProcessScriptTextBuffer (struct ScriptCtx *);
void SetCurrentScript(struct ScriptCtx *, struct Script *);
static void AdvanceScriptTextCursor (struct ScriptCtx *);
void InitScriptTextGraphics (struct ScriptCtx *);
static void CopyPlayerNameToScriptBuffer (struct ScriptCtx *);


void OverworldSetRegDispcnt2 (void);
void UploadScriptTextboxGraphicsOnVBlank (void);
void CmdShakeScreen(struct ScriptCtx *script, u8);


extern u32** gPortraitTileTable[];
extern u16** gPortraitPaletteTable[];
extern u8 gSharedMem[];
extern struct OamData gOamBuffer[];
extern u16 gNewButtons;



void InitiateScript (struct Script *script) {
  struct ScriptCtx scriptCtx;
#if MOD_CASINO
  script = CasinoMapScript(script);
#endif
#if MOD_CUSTOM_EVENTS
  script = ResolveCustomEventScript(script);
#endif
  scriptCtx.portraitId = PORTRAIT_NONE;
  scriptCtx.pointer = 0;
  scriptCtx.choiceSelection = 0;
  scriptCtx.textCursorTile = 0;
  scriptCtx.textState = 0;
  scriptCtx.textLayout = 1;
  scriptCtx.blinkFrameCounter = 0;
  scriptCtx.glyphIndex = 0;
  scriptCtx.textScrollX = 0;
  scriptCtx.textScrollY = 0;
  scriptCtx.blinkPeriod = 0x1D;
  scriptCtx.textPageFlag = 1;
  scriptCtx.textCursorKind = 3;
  scriptCtx.textEnabledFlag = 1;
  scriptCtx.textboxUpdatedFlag = 0;
  scriptCtx.portraitShown = 0;
  SetCurrentScript(&scriptCtx, script);
  InitScriptTextGraphics(&scriptCtx); //argument doesn't get used
  RunScriptLoop(&scriptCtx);
  scriptCtx.portraitId = PORTRAIT_NONE;
  scriptCtx.pointer = 0;
  scriptCtx.textCursorTile = 0;
}




static inline void CopyPortraitTilesToVRAMInline (u8* dest, u8* src) {
  int i, j;
  for (i = 0; i < 8; dest += 512, i++)
    for (j = 0; j < 512; j++)
      *dest++ = *src++;
}

void DisplayPortrait (struct ScriptCtx* scriptCtx) {
  struct OamData* oam = gOamBuffer;
  if (scriptCtx->portraitShown == 1) {
    REG_WIN1H = 0x03ED;
    REG_WIN1V = 0x739D;
    (*(vu8 *)(REG_BASE + 0x49)) = 0x3F;
    REG_WINOUT = 0x1D1E;
    OverworldSetRegDispcnt2();
    REG_BLDCNT = 0xDE;
    REG_BLDY = 7;
  }
  SetPortraitOam(oam, 2);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  SetPortraitOam(oam, scriptCtx->portraitVariant);
#if MOD_PLAYER_PORTRAIT
  if (scriptCtx->portraitId == PORTRAIT_PLAYER)
    LoadPlayerPortrait();
  else
#endif
  {
    LZ77UnCompWram(gPortraitTileTable[scriptCtx->portraitId][scriptCtx->portraitFrame], gSharedMem);
    CopyPortraitTilesToVRAMInline(gBgVram.cbb4 + 0x2000, gSharedMem);
    CpuCopy16(*gPortraitPaletteTable[scriptCtx->portraitId], gPaletteBuffer + 256 + 0xC0, 128);
  }
  if (CheckFlag(0xF3))
    ConvertPaletteRangeToTintedGrayscale(gPaletteBuffer, 0x1C0, 0x1FF);
  WaitForVBlank();
  UploadPortraitAndTextboxGraphics();
}

static void RunScriptLoop (struct ScriptCtx* scriptCtx) {
  while (1) {
    if (scriptCtx->currentScript.start[scriptCtx->pointer] == 0)
    {
        struct Script *chooseScript;
        if (!scriptCtx->choiceSelection)
            chooseScript = scriptCtx->currentScript.scriptFlagClear;
        else
            chooseScript = scriptCtx->currentScript.scriptFlagSet;

        scriptCtx->currentScript.start = chooseScript->start;
        scriptCtx->currentScript.scriptFlagClear = chooseScript->scriptFlagClear;
        scriptCtx->currentScript.scriptFlagSet = chooseScript->scriptFlagSet;
        scriptCtx->pointer = 0;
        scriptCtx->choiceSelection = 0;
        ResetScriptTextCursor(scriptCtx);
    }
    if (scriptCtx->currentScript.start[0] == 0x5D)
        break;
    switch (scriptCtx->textState)
    {
    case 0:
        ExecuteScriptCommand(scriptCtx); //handle scripting commands? including text?
        break;
    case 1:
        UpdateScriptParagraphWait(scriptCtx); //new paragraph?
        break;
    case 2:
        ProcessScriptTextBuffer(scriptCtx); //displays whatever is on textBuffer
        break;
    case 3:
        UpdateScriptChoice(scriptCtx); //handle option command
        break;
    }
    if (scriptCtx->portraitShown == 1) {
      REG_WIN1H = 0x03ED;
      REG_WIN1V = 0x739D;
      (*(vu8 *)(REG_BASE + 0x49)) = 0x3F;
      REG_WINOUT = 0x1D1E;
      OverworldSetRegDispcnt2();
      REG_BLDCNT = 0xDE;
      REG_BLDY = 7;
    }
    RefreshOverworldObjectsAndTextboxForScript();
  }
  
  // RestoreDisplayAfterScript inline
  if (gOverworld.flags & OVERWORLD_FLAG_MAP_TRANSITION)
    return;
  PlayOverworldMusic(); // doesn't restart if it's already playing
  scriptCtx->portraitId = PORTRAIT_NONE;
  scriptCtx->portraitFrame = 0;
  DisplayPortrait(scriptCtx);
  REG_WINOUT = 0x3D3E;
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0;
}

void ExecuteScriptCommand(struct ScriptCtx *script)
{
    u16 var;
    int i;
    u8 temp;
    switch (script->currentScript.start[script->pointer])
    {
    case 0x23:
        switch (script->currentScript.start[++script->pointer])
        {
        case '0': //new line
            script->pointer++;
            if (script->textLayout == 1)
            {
                if (script->textCursorTile > 0x1B)
                    script->textCursorTile = 0x1B;
                script->textCursorTile = gTextCursorTileMapB[script->textCursorTile];
            }
            else
                script->textCursorTile = gTextCursorTileMapA[script->textCursorTile];
            break;
        case '1': //new paragraph
            script->textboxUpdatedFlag = 0;
            script->textState = 1;
            break;
        case '2':
            script->textLayout = 0;
            script->choiceSelection = 0;
            script->pointer++;
            script->textCursorTile = 1;
            break;
        case '3': //choose option (arrow)
            script->textboxUpdatedFlag = 0;
            script->textLayout = 1;
            script->textState = 3;
            script->pointer++;
            break;
        case '4':
            script->portraitId = script->currentScript.start[script->pointer + 1];
            script->portraitFrame = script->currentScript.start[script->pointer + 2];
            script->portraitVariant = script->currentScript.start[script->pointer + 3];
            DisplayPortrait(script);
            script->pointer += 4;
            break;
        case '5': //print player name
            CopyPlayerNameToScriptBuffer(script);
            script->pointer++;
            break;
        case '6': //set flag
            SetFlag(script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
        case '7': //check flag
            script->choiceSelection = CheckFlag(script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
        case '8': // clear flag
            ClearFlag(script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
        case '9': //restore lifepoints
            FullyRestoreLifePoints();
            script->pointer++;
            break;
        }
        break;
    case 0x24:
        script->pointer += GetCurrentLanguageStringOffset(&script->currentScript.start[script->pointer]);
        break;
    case 0x40:
        switch (script->currentScript.start[++script->pointer])
        {
        case '0': //duel
            DuelTrunkMenu();
            gDuelData.opponent = script->currentScript.start[script->pointer + 1];
            DuelMain();
            if (gDuelData.winner == DUEL_WINNER_PLAYER)
            {
                script->choiceSelection = 0;
                OverworldLoadGraphics();
                REG_WIN1H = 0x03ED;
                REG_WIN1V = 0x739D;
                (*(vu8 *)(REG_BASE + 0x49)) = 0x3F;
                REG_WINOUT = 0x1D1E;
                OverworldSetRegDispcnt2();
                REG_BLDCNT = 0xDE;
                REG_BLDY = 7;
            }
            else
                script->choiceSelection = 1;
            script->pointer += 2;
            script->portraitId = PORTRAIT_NONE;
            break;
        case '1':
            InitStartMenuFromScript();
            OverworldLoadGraphics();
            script->pointer += 2; // unused arg?
            break;
        case '2':
            SaveGame();
            script->pointer++;
            break;
        case '3': //play music (arg0 = id, .2byte)
            PlayMusic(script->currentScript.start[script->pointer + 1] +
                       (script->currentScript.start[script->pointer + 2] << 8)); //TODO: replace these 8's by CHAR_BIT (does it correspond to GAS .byte?)
            script->pointer += 3;
            break;
        case '4':
            gOverworld.music = script->currentScript.start[script->pointer + 1] +
                              (script->currentScript.start[script->pointer + 2] << 8);
            script->pointer += 3;
            break;
        case '5': //stop music?
            StopSongByNumber(script->currentScript.start[script->pointer + 1] +
                       (script->currentScript.start[script->pointer + 2] << 8));
            script->pointer += 3;
            break;
        case '6':
            FadeOutMusic(script->currentScript.start[script->pointer + 1] +
                       (script->currentScript.start[script->pointer + 2] << 8));
            script->pointer += 3;
            break;
        case '7': //move_object (arg0 = obj_id, arg1 = direction(DLUR), arg2 = distance, arg3 = wander)
            CmdMoveObject(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script->currentScript.start[script->pointer + 3],
                        script->currentScript.start[script->pointer + 4],
                        script);
            script->pointer += 5;
            break;
        case '8':
            StopFootstepSound(); //stop sound # 0xD6 (footsteps?)
            script->pointer++;
            break;
        case '9':  //move_object(instantaneous, set_object?) arg0 = obj_id, arg1 = x, arg2 = y, arg3 = frame of the sprite
            CmdSetObjectPosition(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script->currentScript.start[script->pointer + 3],
                        script->currentScript.start[script->pointer + 4],
                        script);
            script->pointer += 5;
            break;
        }
        break;
    case 0x5E:
        switch (script->currentScript.start[++script->pointer])
        {
        case '0': //show_object (obj_id, x, y, frame, arg4, unused)
                  //arg4 = 0: instant, 1: blend, 2:drop/fall, 3:instant with shadow, 4: instant no shadow?
                  //how is 0 different from 4?
            CmdShowObject(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script->currentScript.start[script->pointer + 3],
                        script->currentScript.start[script->pointer + 4],
                        script->currentScript.start[script->pointer + 5],
                        script->currentScript.start[script->pointer + 6],
                        script);
            script->pointer += 7;
            break;
        case '1':  //move_object_horizontal(walk) (arg0 = obj id, arg1 = horizontal position)
            CmdWalkObjectX(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script);
            script->pointer += 3;
            break;
        case '2': //move_object_vertical(walk) (arg0 = obj id, arg1 = vertical position)
            CmdWalkObjectY(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script);
            script->pointer += 3;
            break;
        case '3': //slide
            CmdSlideObject(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script->currentScript.start[script->pointer + 3],
                        script);
            script->pointer += 4;
            break;
        case '4':
            i = (script->currentScript.start[script->pointer + 1] << 8) |
                        script->currentScript.start[script->pointer + 2];
            CmdObjectEffect(i,
                        script->currentScript.start[script->pointer + 3],
                        script);
            script->pointer += 4;
            break;
        case '5': //various commands
            CmdSpecialCommand(script->currentScript.start[script->pointer + 1], script);
            script->pointer += 2;
            break;
        case '6': //delay
            for (i = script->currentScript.start[script->pointer + 1]; i; i--)
                RefreshOverworldObjectsAndTextboxForScript();
            script->pointer += 2;
            break;
        case '7':
            AddCardQtyToTrunk(script->currentScript.start[script->pointer + 1] +
                          (script->currentScript.start[script->pointer + 2] << 8),
                           1);
            script->pointer += 3;
            break;
        case '8':
            RemoveCardFromTrunkOrDeck(script->currentScript.start[script->pointer + 1] +
                       (script->currentScript.start[script->pointer + 2] << 8));
            script->pointer += 3;
            break;
        case '9':
            CmdConditionCheck(script, script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
#if MOD_MILLENNIUM_TRACKER
        case 'B': /* item, owned */
            SetMillenniumItemOwned(script->currentScript.start[script->pointer + 1],
                                   script->currentScript.start[script->pointer + 2]);
            script->pointer += 3;
            break;
#endif
        }
        break;
    case 0x7C:
        switch (script->currentScript.start[++script->pointer])
        {
        case '0':
            var = GetCollisionTileAtPosition(gOverworld.objects[0].x, gOverworld.objects[0].y);
            var = GetConnectedMapId(var);
            script->choiceSelection = 1;
            if (var == script->currentScript.start[script->pointer + 1] >> 2)
                script->choiceSelection = 0;
            script->pointer += 2;
            break;
        case '1':
            CmdFadeScreen(script->currentScript.start[script->pointer + 1]);
            script->portraitShown = 0;
            script->pointer += 2;
            break;
        case '2': // music fade out?
            FadeOutAllMusic(script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
        case '3': //hide_portrait (and textbox?); also does an additional thing in marik's room
            script->portraitShown = 0;
            HidePortrait();
            REG_WINOUT = 0x3D3E;
            OverworldSetRegDispcnt();
            REG_BLDCNT = 0;
            script->pointer++;
            break;
        case '4': //change object sprite?
            CmdSwapObjectSprite(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script);
            script->pointer += 3;
            break;
        case '5': //warp to another map (arg0 = map, arg1 = state, arg2 = connection, arg3 unused)
            gOverworld.flags |= OVERWORLD_FLAG_MAP_TRANSITION;
            SetMapIdAndState(script->currentScript.start[script->pointer + 1],
                        script->currentScript.start[script->pointer + 2],
                        script->currentScript.start[script->pointer + 3]);
            script->pointer += 5;
            break;
        case '6': //reaction box (arg0 = reaction (exclamation mark, heart etc), arg1 = obj flags)
            temp = script->currentScript.start[script->pointer + 1];
            i = (script->currentScript.start[script->pointer + 2] << 8) +
                 script->currentScript.start[script->pointer + 3];
            CmdReaction(temp,
                        i,
                        script);
            script->pointer += 4;
            break;
        case '7':
            CmdShakeScreen(script, script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
        case '8':
            RunScriptGfxEffect(script, script->currentScript.start[script->pointer + 1]);
            script->pointer += 2;
            break;
        }
        break;
    default:
        if (script->currentScript.start[script->pointer] & 0x80) //special chars
        {
            script->portraitShown = 1;
            var = script->currentScript.start[script->pointer + 1] << 8 | script->currentScript.start[script->pointer];
            script->pointer += 2;
        }
        else { //printable chars
          switch (script->currentScript.start[script->pointer])
            {
            case ' ': case '!': case '"': case '%': case '\'':
            case ',': case '-': case '.': case ':': case ';': case '?':
            case 'A' ... 'Z': case 'a' ... 'z':
                i = 1;
                script->portraitShown = i;
                var = gCharWidthTable[script->currentScript.start[script->pointer] - ' '][1];
                var <<= 8;
                var |= gCharWidthTable[script->currentScript.start[script->pointer] - ' '][0];

                script->pointer++;
                break;
            default:
                script->portraitShown = 1;

                var = gCharWidthTable[0][1];
                var <<= 8;
                var |= gCharWidthTable[0][0];
                script->pointer++;
                break;
            }
        }

        script->textboxUpdatedFlag = 1;
        if (script->textCursorTile & 1)
            CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD840 + script->textCursorTile / 2 * 128, var, 0x101);
        else
            CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD820 + script->textCursorTile / 2 * 128, var, 0x101);
        AdvanceScriptTextCursor(script);
    }
}

//waiting for player to press A, B, or R to close text box.
void UpdateScriptParagraphWait (struct ScriptCtx *script) {
  if (gNewButtons & (A_BUTTON | B_BUTTON | R_BUTTON)) {
    PlayMusic(SFX_DIALOGUE);
    script->pointer++;
    if (script->textLayout == 1)
      script->textCursorTile = 0;
    else
      script->textCursorTile = 1;
    script->blinkFrameCounter = 0;
    script->textState = 0;
    LZ77UnCompWram(gEmptyTextboxTiles, gVramBuffer + 0xD800);
    return;
  }
  switch (script->blinkFrameCounter++) {
    case 0:
      if (script->textCursorTile & 1)
        CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD840 + script->textCursorTile / 2 * 128, 0xA081, 0x101);
      else
        CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD820 + script->textCursorTile / 2 * 128, 0xA081, 0x101);
      break;
    case 15:
      if (script->textCursorTile & 1)
        CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD840 + script->textCursorTile / 2 * 128, 0x4081, 0x101);
      else
        CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD820 + script->textCursorTile / 2 * 128, 0x4081, 0x101);
      break;
    case 29:
      script->blinkFrameCounter = 0;
      break;
  }
}

//waiting for player to press DPAD buttons to move curosr or A, B, or R to close text box. (option text box)
void UpdateScriptChoice (struct ScriptCtx *script) {
  if (gNewButtons & (A_BUTTON | B_BUTTON | R_BUTTON)) {
    PlayMusic(SFX_SELECT);
    script->pointer += 2;
    if (script->textLayout == 1)
      script->textCursorTile = 0;
    else
      script->textCursorTile = 1;
    script->blinkFrameCounter = 0;
    script->textState = 0;
    LZ77UnCompWram(gEmptyTextboxTiles, gVramBuffer + 0xD800);
    return;
  }
  if (gNewButtons & (DPAD_LEFT | DPAD_UP) && script->choiceSelection == 1) {
    PlayMusic(SFX_MOVE_CURSOR);
    script->choiceSelection = 0;
  }
  if (gNewButtons & (DPAD_RIGHT | DPAD_DOWN) && !script->choiceSelection) {
    PlayMusic(SFX_MOVE_CURSOR);
    script->choiceSelection = 1;
  }
  switch (script->choiceSelection) {
    case 0:
      CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD820, 0x7281, 0x101);
      CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD800 + 0x720, 0x4081, 0x101);
      break;
    case 1:
      CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD820, 0x4081, 0x101);
      CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD800 + 0x720, 0x7281, 0x101);
      break;
  }
}

void ProcessScriptTextBuffer (struct ScriptCtx *script) {
  u16 var;
  script->portraitShown = 1;
  if (script->textBuffer[script->glyphIndex] <= 127) {
    var = gCharWidthTable[script->textBuffer[script->glyphIndex] - 32][1];
    var <<= 8;
    var |= gCharWidthTable[script->textBuffer[script->glyphIndex] - 32][0];
    script->glyphIndex++;
  }
  else {
    var = script->textBuffer[script->glyphIndex + 1];
    var <<= 8;
    var |= script->textBuffer[script->glyphIndex];
    script->glyphIndex += 2;
  }
  if (script->textCursorTile & 1)
    CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD840 + script->textCursorTile / 2 * 128, var, 0x101);
  else
    CopyCharTilesToVRAMBuffer(gVramBuffer + 0xD820 + script->textCursorTile / 2 * 128, var, 0x101);
  if (script->textLayout == 1)
    script->textCursorTile = gTextCursorTileMapD[script->textCursorTile];
  else
    script->textCursorTile = gTextCursorTileMapC[script->textCursorTile];
  if (!script->textBuffer[script->glyphIndex])
    script->textState = 0;
}

//unused?
static void CopyCardNameToScriptBuffer (struct ScriptCtx* script) {
  int i;
  SetCardInfo(script->cardId);
  script->glyphIndex = 0;
  script->glyphIndex += GetCurrentLanguageStringOffset(gCardInfo.name);
  for (i = 0; i < 80 && gCardInfo.name[i] && gCardInfo.name[i] != '$'; i++) {
    script->textBuffer[i] = gCardInfo.name[script->glyphIndex];
    script->glyphIndex++;
  }
  script->textBuffer[i] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
}

void SetCurrentScript (struct ScriptCtx *scriptCtxPtr, struct Script *script) {
  scriptCtxPtr->currentScript.start = script->start;
  scriptCtxPtr->currentScript.scriptFlagClear = script->scriptFlagClear;
  scriptCtxPtr->currentScript.scriptFlagSet = script->scriptFlagSet;
}

static void AdvanceScriptTextCursor (struct ScriptCtx *script) {
  if (script->textLayout == 1)
    script->textCursorTile = gTextCursorTileMapD[script->textCursorTile];
  else
    script->textCursorTile = gTextCursorTileMapC[script->textCursorTile];
}

void InitScriptTextGraphics (struct ScriptCtx* unused) {
  LZ77UnCompWram(gEmptyTextboxTiles, gVramBuffer + 0xD800);
  CpuCopy16(gTextboxTilemap, gVramBuffer + 0xE800, 0x500);
  SetVBlankCallback(UploadScriptTextboxGraphicsOnVBlank);
  WaitForVBlank();
}

static void CopyPlayerNameToScriptBuffer (struct ScriptCtx *script) {
  int i = 0;
  if (gPlayerName[0] != 0) {
    do {
      script->textBuffer[i] = gPlayerName[i];
      i++;
      if (i > 79)
        break;
    } while (gPlayerName[i] != 0);
  }
  script->textBuffer[i] = 0;
  script->glyphIndex = 0;
  script->textState = 2;
}

//unused (most likely inline, as the same exact code is part of RunScriptLoop)
static void RestoreDisplayAfterScript (struct ScriptCtx* scriptCtx) {
  if (gOverworld.flags & OVERWORLD_FLAG_MAP_TRANSITION)
    return;
  PlayOverworldMusic();
  scriptCtx->portraitId = PORTRAIT_NONE;
  scriptCtx->portraitFrame = 0;
  DisplayPortrait(scriptCtx);
  REG_WINOUT = 0x3D3E;
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0;
}

void ResetScriptTextCursor (struct ScriptCtx *script) {
  if (script->textLayout == 1)
    script->textCursorTile = 0;
  else
    script->textCursorTile = 1;
}

void HidePortrait (void) {
  SetPortraitOam(gOamBuffer, 2);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

void ShowPortraitWindow (void) {
  REG_WIN1H = 0x03ED;
  REG_WIN1V = 0x739D;
  (*(vu8 *)(REG_BASE + 0x49)) = 0x3F;
  REG_WINOUT = 0x1D1E;
  OverworldSetRegDispcnt2();
  REG_BLDCNT = 0xDE;
  REG_BLDY = 7;
}

void HidePortraitWindow () {
  HidePortrait();
  REG_WINOUT = 0x3D3E;
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0;
}

static void CopyPortraitTilesToVRAM (u8* dest, u8* src) {
  int i, j;
  for (i = 0; i < 8; dest += 512, i++)
    for (j = 0; j < 512; j++)
      *dest++ = *src++;
}
