/* R on the overworld, facing no one: the old mods' debug menu. */
#include "global.h"
#include "mods.h"
#include "card_anim.h"
#include "constants/music_ids.h"
#include "debug_menu.h"
#include "debug_panel.h"
#include "debug_tools.h"
#include "duel.h"
#include "mod_settings.h"
#include "mods_audio.h"
#include "overworld.h"

#if MOD_DEBUG_MENU

struct Entry {
  u16 id;
  const char *name;
};

#include "debug_menu_tables.inc"

enum {
  PAGE_ROOT,
  PAGE_VIEWERS,
  PAGE_WORLD,
  PAGE_DUEL,
  PAGE_SYSTEM,
  MENU_PAGES,
  PAGE_MUSIC = MENU_PAGES,
  PAGE_PORTRAITS,
  PAGE_SPRITES,
  PAGE_REACTIONS,
  PAGE_GRAPHICS,
  PAGE_VOICES,
  PAGE_MAPS,
  PAGE_SCENES,
  PAGE_DUELISTS,
  PAGE_CURSORS,
  PAGE_MATCH,
  PAGE_RULESETS,
  PAGE_DECKS,
  PAGE_TIMED,
  PAGE_TUTORIALS,
  PAGE_SETTINGS,
  PAGE_COUNT,
  /* rows that do something at once */
  DO_CARD_ANIMATIONS = PAGE_COUNT,
  DO_ANIMATION_SPEED,
  DO_AI_BOTH_SIDES,
  DO_SAVE
};

struct MenuRow {
  const char *label;
  const char *desc;
  u8 target;
};

struct Page {
  const char *title;
  const char *desc;  /* lists only; a menu's rows have their own */
  const char *hintA; /* what A does, or NULL */
  u8 parent;
  u8 count;          /* 0 if it has to be worked out */
  const struct MenuRow *rows;
  const struct Entry *entries;
};

static const struct MenuRow sRootRows[] = {
  {"Viewers", "Music, voices, characters and scenes", PAGE_VIEWERS},
  {"World", "Go to any map or story scene", PAGE_WORLD},
  {"Duel", "Start a duel, or watch one", PAGE_DUEL},
  {"System", "Settings and saving", PAGE_SYSTEM},
};
static const struct MenuRow sViewerRows[] = {
  {"Music", "Listen to the soundtrack", PAGE_MUSIC},
  {"Portrait", "Faces from the text boxes", PAGE_PORTRAITS},
  {"Sprite", "Characters without a portrait", PAGE_SPRITES},
  {"Reaction", "Reaction bubbles", PAGE_REACTIONS},
  {"Graphic", "Full screen effects", PAGE_GRAPHICS},
#if MOD_CUSTOM_VOICES
  {"Voice", "Duel voice clips", PAGE_VOICES},
#endif
  {"Cursor", "The start menu's cursor", PAGE_CURSORS},
};
static const struct MenuRow sWorldRows[] = {
  {"Map Teleport", "Warp to a map", PAGE_MAPS},
  {"Scene Viewer", "Play the scene of a map and state", PAGE_SCENES},
  {"Match Setter", "Put a duelist outside your house", PAGE_MATCH},
};
static const struct MenuRow sDuelRows[] = {
  {"Start a Duel", "Duel anyone from here", PAGE_DUELISTS},
  {"AI Both Sides", "The AI plays your turns as well", DO_AI_BOTH_SIDES},
  {"Ruleset", "The rules for every duel", PAGE_RULESETS},
  {"Deck Presets", "Swap your deck for a ready-made one", PAGE_DECKS},
  {"Timed Duels", "Puzzles against the clock", PAGE_TIMED},
  {"Mechanics", "Short lessons on how duels work", PAGE_TUTORIALS},
};
static const struct MenuRow sSystemRows[] = {
#if MOD_CARD_ANIMATIONS
  {"Card Animations", "Off shows the retail text boxes", DO_CARD_ANIMATIONS},
  {"Animation Speed", "How fast card animations play", DO_ANIMATION_SPEED},
#endif
  {"Runtime Config", "Turn each mod on or off", PAGE_SETTINGS},
  {"Save Anywhere", "Save, and continue from this spot", DO_SAVE},
};

#define MENU(title, rows) {title, NULL, "Open", PAGE_ROOT, ARRAY_COUNT(rows), rows, NULL}
#define LIST(title, desc, hintA, parent, entries) \
  {title, desc, hintA, parent, ARRAY_COUNT(entries), NULL, entries}

static const struct Page sPages[PAGE_COUNT] = {
  MENU("Debug Menu", sRootRows),
  MENU("Debug > Viewers", sViewerRows),
  MENU("Debug > World", sWorldRows),
  MENU("Debug > Duel", sDuelRows),
  MENU("Debug > System", sSystemRows),
  {"Viewers > Music", "Listen to the soundtrack", "Play", PAGE_VIEWERS, 0, NULL, NULL},
  LIST("Viewers > Portrait", "Faces from the text boxes", NULL, PAGE_VIEWERS, sPortraits),
  LIST("Viewers > Sprite", "Characters without a portrait", NULL, PAGE_VIEWERS, sSprites),
  LIST("Viewers > Reaction", "Reaction bubbles", NULL, PAGE_VIEWERS, sReactions),
  LIST("Viewers > Graphic", "Full screen effects", "Play", PAGE_VIEWERS, sArt),
  {"Viewers > Voice", "Duel voice clips", "Play", PAGE_VIEWERS, 0, NULL, NULL},
  LIST("World > Map Teleport", "Warp to a map", "Go", PAGE_WORLD, sMaps),
  {"World > Scene Viewer", "Can change the story: save first", "Play", PAGE_WORLD,
   ARRAY_COUNT(sScenes), NULL, NULL},
  LIST("Duel > Start a Duel", "Duel anyone from here", "Duel", PAGE_DUEL, sDuelists),
  {"Viewers > Cursor", "The start menu's cursor", "Use", PAGE_VIEWERS, MENU_CURSOR_COUNT, NULL, NULL},
  {"World > Match Setter", "Waits outside your house", "Choose", PAGE_WORLD, 0, NULL, NULL},
  {"Duel > Ruleset", NULL, "Use", PAGE_DUEL, RULESET_COUNT, NULL, NULL},
  {"Duel > Deck Presets", NULL, "Use", PAGE_DUEL, 0, NULL, NULL},
  {"Duel > Timed Duels", "Win in time for a rare card, once", "Start", PAGE_DUEL, 0, NULL, NULL},
  {"Duel > Mechanics", "Short lessons on how duels work", "Start", PAGE_DUEL, 0, NULL, NULL},
  {"System > Runtime Config", NULL, "Change", PAGE_SYSTEM, SETTING_COUNT + 1, NULL, NULL},
};

/* The picture beside a list. */
#define PORTRAIT_BYTES    0x1000
#define PORTRAIT_SIZE     64
#define CHARACTER_SIZE       32
#define BUBBLE_TILE       8 /* beside the character */
#define BUBBLE_X          14
#define BUBBLE_Y          -4
#define OBJ_ROW_BYTES     0x400
#define FACING_DOWN       0

#define NOTHING_CHOSEN    0xFFFF

struct DebugMenu {
  u16 index[PAGE_COUNT];
  u16 top[PAGE_COUNT];
  u32 visited;  /* a bit for each list opened since the game started */
  u16 playing;  /* the track started here */
  u8 page;
  u8 saved;
  u8 bubbleStep;
  u8 bubbleTimer;
  char texts[PANEL_LIST_ROWS][12]; /* what a row shows, if it has to be made */
};

extern struct DebugMenu gDebugMenu;
extern u8 gDebugWarp;
extern u8 gAiBothSides;
extern u8 **gPortraitTileTable[];
extern u16 **gPortraitPaletteTable[];
extern const u8 gSpritePaletteNums[];
extern const u8 gReactionBubblePaletteNums[];
extern const struct { int bubble, frames; } gReactionPathTable[][27];
extern u8 gSharedMem[];
extern struct OamData gOamBuffer[];
extern u16 gPressedButtons;
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;

typedef char MenuFitsItsMemory[sizeof(struct DebugMenu) <= 0xD0 ? 1 : -1];

s8 GetObjectIdInFrontOfPlayer(u8 x, u8 y, u8 playerDirection);
void RunScriptGfxEffect(struct ScriptCtx *script, unsigned char effect);
void CopyOverworldSpriteFrameTiles(int spriteId, int frame, u8 *dest);
void OverworldLoadGraphics(void);
void PlayOverworldMusic(void);
void DuelMain(void);
void LZ77UnCompWram(const void *src, void *dest);

static u32 PageCount(u32 page) {
  switch (page) {
  case PAGE_MUSIC:
    return ARRAY_COUNT(sMusic) + ModMusicCount();
#if MOD_CUSTOM_VOICES
  case PAGE_VOICES:
    return ModVoiceCount();
#endif
  case PAGE_MATCH:
    return gMatchEntryCount + 1;
  case PAGE_DECKS:
    return DeckPresetCount();
  case PAGE_TIMED:
    return TimedDuelCount();
  case PAGE_TUTORIALS:
    return TutorialCount();
  default:
    return sPages[page].count;
  }
}

static const char *MapName(u32 map) {
  u32 i;

  for (i = 0; i < ARRAY_COUNT(sMaps); i++)
    if (sMaps[i].id == map)
      return sMaps[i].name;
  return "Unknown map";
}

static const char *EntryName(u32 page, u32 index) {
  static const char *const sCursorNames[] = {"Original", "Eye", "Kuriboh", "Puzzle"};
  static const char *const sRulesetNames[] = {"Default", "Duelist Kingdom"};

  switch (page) {
  case PAGE_MUSIC:
    if (index < ARRAY_COUNT(sMusic))
      return sMusic[index].name;
    return ModMusicTitle(index - ARRAY_COUNT(sMusic));
#if MOD_CUSTOM_VOICES
  case PAGE_VOICES:
    return ModVoiceTitle(index);
#endif
  case PAGE_SCENES:
    return MapName(sScenes[index][0]);
  case PAGE_CURSORS:
    return sCursorNames[index];
  case PAGE_MATCH:
    return index == MATCH_SETTER_NONE ? "(None)" : gMatchEntries[index - 1].name;
  case PAGE_RULESETS:
    return sRulesetNames[index];
  case PAGE_DECKS:
    return DeckPresetName(index);
  case PAGE_TIMED:
    return TimedDuelName(index);
  case PAGE_TUTORIALS:
    return TutorialTitle(index);
  case PAGE_SETTINGS:
    return index < SETTING_COUNT ? gModSettingRows[index].label : "Reset to Defaults";
  default:
    if (page < MENU_PAGES)
      return sPages[page].rows[index].label;
    return sPages[page].entries[index].name;
  }
}

/* "State 12", in the row's own buffer. */
static const char *SceneName(u32 row, u32 state) {
  char *text = gDebugMenu.texts[row];

  strcpy(text, "State ");
  text += 6;
  if (state >= 10)
    *text++ = '0' + state / 10;
  *text++ = '0' + state % 10;
  *text = '\0';
  return gDebugMenu.texts[row];
}

static const char *const sOnOff[] = {"Off", "On"};

/* "1:30", in the row's own buffer. */
static const char *TimeText(u32 row, u32 seconds) {
  char *text = gDebugMenu.texts[row];

  *text++ = '0' + seconds / 60 % 10;
  *text++ = ':';
  *text++ = '0' + seconds % 60 / 10;
  *text++ = '0' + seconds % 10;
  *text = '\0';
  return gDebugMenu.texts[row];
}

/* The entry that is in use, in a list to choose from. */
static u32 ChosenIndex(u32 page) {
  switch (page) {
  case PAGE_MUSIC:
    return gDebugMenu.playing;
  case PAGE_CURSORS:
    return gMenuCursor;
  case PAGE_MATCH:
    return gMatchSetter;
  case PAGE_RULESETS:
    return gRuleset;
  case PAGE_DECKS:
    return gDeckBackup.preset;
  default:
    return NOTHING_CHOSEN;
  }
}

static void FillSettingRow(struct PanelView *view, u32 row, u32 index) {
  const struct ModSettingRow *setting = &gModSettingRows[index];

  if (index >= SETTING_COUNT)
    return;
  view->values[row] = "n/a"; /* left out of this build */
  if (!setting->built)
    return;
  view->values[row] = sOnOff[gModSettings[setting->setting]];
  if (gModSettings[setting->setting])
    view->lit |= 1 << row;
}

/* The same for a list's row. */
static void FillListRow(struct PanelView *view, u32 row, u32 page, u32 index) {
  if (index == ChosenIndex(page))
    view->ticks |= 1 << row;
  if (page == PAGE_SCENES)
    view->values[row] = SceneName(row, sScenes[index][1]);
  if (page == PAGE_SETTINGS)
    FillSettingRow(view, row, index);
  if (page == PAGE_TIMED) {
    view->values[row] = TimeText(row, TimedDuelSeconds(index));
    if (IsTimedDuelDone(index))
      view->ticks |= 1 << row;
  }
}

/* What a menu's row shows at the right, and whether it is lit. */
static void FillMenuRow(struct PanelView *view, u32 row, u32 target) {
  static const char *const sSpeeds[] = {"x1", "x1.5", "x2"};
  bool32 on;

  switch (target) {
#if MOD_CARD_ANIMATIONS
  case DO_CARD_ANIMATIONS:
    on = CardAnim_Enabled();
    view->values[row] = sOnOff[on];
    break;
  case DO_ANIMATION_SPEED:
    on = CardAnim_Enabled();
    view->values[row] = sSpeeds[CardAnim_Speed()];
    break;
#endif
  case DO_AI_BOTH_SIDES:
    on = gAiBothSides;
    view->values[row] = sOnOff[on];
    break;
  case DO_SAVE:
    on = TRUE;
    if (gDebugMenu.saved)
      view->ticks |= 1 << row;
    break;
  default:
    on = FALSE;
    view->chevrons |= 1 << row;
    if (target >= MENU_PAGES && gDebugMenu.visited & (1 << (target - MENU_PAGES)))
      view->ticks |= 1 << row;
    break;
  }
  if (on)
    view->lit |= 1 << row;
}

static const char *EntryDesc(u32 page, u32 index) {
  switch (page) {
  case PAGE_RULESETS:
    return index == RULESET_DEFAULT ? "The game's own rules" : "2000 LP, one attack, no tributes";
  case PAGE_DECKS:
    return index == DECK_PRESET_ORIGINAL ? "Your own deck" : "Your own deck is kept safe";
  case PAGE_SETTINGS:
    return index < SETTING_COUNT ? gModSettingRows[index].desc : "Every mod as it came";
  default:
    return NULL;
  }
}

static bool32 HasPicture(u32 page) {
  switch (page) {
  case PAGE_PORTRAITS:
  case PAGE_SPRITES:
  case PAGE_REACTIONS:
  case PAGE_CURSORS:
  case PAGE_MATCH:
    return TRUE;
  default:
    return FALSE;
  }
}

static void DrawPage(void) {
  struct DebugMenu *menu = &gDebugMenu;
  u32 pageId = menu->page;
  const struct Page *page = &sPages[pageId];
  struct PanelView view;
  u32 row;

  view.title = page->title;
  view.desc = page->desc;
  view.hintA = page->hintA;
  view.hintB = pageId == PAGE_ROOT ? "Close" : "Back";
  view.lit = 0;
  view.ticks = 0;
  view.chevrons = 0;
  view.picture = HasPicture(pageId);
  view.index = menu->index[pageId];
  view.count = PageCount(pageId);
  view.row = view.index - menu->top[pageId];

  for (row = 0; row < PANEL_LIST_ROWS; row++) {
    u32 index = menu->top[pageId] + row;

    view.labels[row] = NULL;
    view.values[row] = NULL;
    if (index >= view.count)
      continue;
    view.labels[row] = EntryName(pageId, index);
    if (pageId < MENU_PAGES)
      FillMenuRow(&view, row, page->rows[index].target);
    else
      FillListRow(&view, row, pageId, index);
  }
  if (view.desc == NULL)
    view.desc = EntryDesc(pageId, view.index);
  if (pageId < MENU_PAGES) {
    const struct MenuRow *selected = &page->rows[view.index];

    view.desc = selected->desc;
    if (selected->target >= PAGE_COUNT)
      view.hintA = selected->target == DO_SAVE ? "Save" : "Change";
    if (selected->target == DO_SAVE && menu->saved)
      view.desc = "Saved. Continue starts right here";
  }
  ShowPanel(&view);
}

/* ---- The picture ---- */

static void PlacePicture(u32 slot, s32 x, s32 y, u32 size, u32 tile, u32 palette) {
  struct OamData *oam = &gOamBuffer[slot];

  HideOamSprite(oam);
  oam->affineMode = ST_OAM_AFFINE_OFF;
  oam->bpp = 0;
  oam->shape = ST_OAM_SQUARE;
  oam->size = size;
  oam->tileNum = PANEL_PICTURE_TILE + tile;
  oam->priority = 0;
  oam->x = x;
  oam->y = y;
  oam->paletteNum = palette;
}

static void ShowPortrait(u32 portrait) {
  u32 row;

  LZ77UnCompWram(gPortraitTileTable[portrait][0], gSharedMem);
  for (row = 0; row < 8; row++)
    CpuCopy16(gSharedMem + row * (PORTRAIT_BYTES / 8),
              gBgVram.cbb4 + PANEL_PICTURE_OFFSET + row * OBJ_ROW_BYTES, PORTRAIT_BYTES / 8);
  CpuCopy16(*gPortraitPaletteTable[portrait], gPaletteBuffer + 256 + 12 * 16, 128);
  PanelPictureChanged();
  PlacePicture(0, PANEL_PICTURE_X - PORTRAIT_SIZE / 2, PANEL_PICTURE_Y - PORTRAIT_SIZE / 2,
               ST_OAM_SIZE_3, 0, 12);
  gOamBuffer[0].bpp = 1;
}

static void ShowSprite(u32 sprite) {
  CopyOverworldSpriteFrameTiles(sprite, FACING_DOWN, gBgVram.cbb4 + PANEL_PICTURE_OFFSET);
  PanelPictureChanged();
  PlacePicture(1, PANEL_PICTURE_X - CHARACTER_SIZE / 2, PANEL_PICTURE_Y - CHARACTER_SIZE / 2,
               ST_OAM_SIZE_2, 0, gSpritePaletteNums[sprite]);
}

static void ShowBubble(u32 bubble) {
  u8 *dest = gBgVram.cbb4 + PANEL_PICTURE_OFFSET + BUBBLE_TILE * 32;
  const u8 *src = &ReactionBubbleTiles[gReactionBubbleOffsets[bubble] * 32];

  if (bubble == 0) {
    HideOamSprite(&gOamBuffer[0]);
    return;
  }
  CpuCopy16(src, dest, 64);
  CpuCopy16(src + 0x200, dest + OBJ_ROW_BYTES, 64);
  PanelPictureChanged();
  PlacePicture(0, PANEL_PICTURE_X - CHARACTER_SIZE / 2 + BUBBLE_X,
               PANEL_PICTURE_Y - CHARACTER_SIZE / 2 + BUBBLE_Y, ST_OAM_SIZE_1, BUBBLE_TILE,
               gReactionBubblePaletteNums[bubble]);
}

/* Plays the reaction over and over. */
static void StepReaction(void) {
  struct DebugMenu *menu = &gDebugMenu;
  u32 reaction = sReactions[menu->index[PAGE_REACTIONS]].id;

  if (menu->bubbleTimer != 0) {
    menu->bubbleTimer--;
    return;
  }
  if (gReactionPathTable[reaction][menu->bubbleStep].bubble == -1)
    menu->bubbleStep = 0;
  ShowBubble(gReactionPathTable[reaction][menu->bubbleStep].bubble);
  menu->bubbleTimer = gReactionPathTable[reaction][menu->bubbleStep].frames;
  if (menu->bubbleTimer != 0)
    menu->bubbleTimer--;
  menu->bubbleStep++;
}

static void ShowCursor(u32 cursor) {
  CopyMenuCursorTiles(cursor, gBgVram.cbb4 + PANEL_PICTURE_OFFSET);
  CopyMenuCursorPalette(cursor, gPaletteBuffer + 256 + 12 * 16);
  PanelPictureChanged();
  PlacePicture(1, PANEL_PICTURE_X - MENU_CURSOR_SIZE / 2, PANEL_PICTURE_Y - MENU_CURSOR_SIZE / 2,
               ST_OAM_SIZE_1, 0, 12);
}

static void ShowPicture(void) {
  struct DebugMenu *menu = &gDebugMenu;
  u32 index = menu->index[menu->page];

  switch (menu->page) {
  case PAGE_PORTRAITS:
    ShowPortrait(sPortraits[index].id);
    break;
  case PAGE_SPRITES:
    ShowSprite(sSprites[index].id);
    break;
  case PAGE_REACTIONS:
    ShowSprite(SPRITE_PLAYER);
    menu->bubbleStep = 0;
    menu->bubbleTimer = 0;
    StepReaction();
    break;
  case PAGE_CURSORS:
    ShowCursor(index);
    break;
  case PAGE_MATCH:
    if (index == MATCH_SETTER_NONE)
      HidePanelPicture();
    else
      ShowSprite(gMatchEntries[index - 1].sprite);
    break;
  }
}

/* ---- What the entries do ---- */

static void ReturnToPanel(void) {
  OverworldLoadGraphics();
  PlayOverworldMusic();
  gDebugMenu.playing = NOTHING_CHOSEN;
  OpenPanel();
}

static void PlayGraphic(u32 effect) {
  struct ScriptCtx script;

  ClosePanel();
  CpuFill16(0, &script, sizeof(script));
  RunScriptGfxEffect(&script, effect);
  ReturnToPanel();
}

static void LeaveForDuel(void) {
  ClosePanel();
  while (gPressedButtons & A_BUTTON)
    WaitForVBlank();
}

static void StartDuel(u32 duelist) {
  LeaveForDuel();
  gDuelData.opponent = duelist;
  DuelMain();
  ReturnToPanel();
}

static void StartTimedDuel(u32 index) {
  if (IsTimedDuelDone(index)) {
    PlayMusic(SFX_FORBIDDEN);
    return;
  }
  LeaveForDuel();
  RunTimedDuel(index);
  ReturnToPanel();
}

static void StartTutorial(u32 index) {
  LeaveForDuel();
  RunTutorial(index);
  ReturnToPanel();
}

static void ChooseSetting(u32 index) {
  if (index >= SETTING_COUNT) {
    ResetModSettings();
  } else if (gModSettingRows[index].built) {
    gModSettings[gModSettingRows[index].setting] ^= TRUE;
    SaveModSettings();
  } else {
    PlayMusic(SFX_FORBIDDEN);
    return;
  }
  PlayMusic(SFX_SELECT);
}

/* Leaves this map as a script's warp does, without its exit script. */
static void Warp(u32 map, u32 state) {
  gOverworld.map.nextMapId = map;
  gOverworld.map.nextMapState = state;
  gOverworld.map.nextConnection = 0;
  gOverworld.flags |= OVERWORLD_FLAG_MAP_TRANSITION;
  gDebugWarp = TRUE;
}

static void OpenPage(u32 page) {
  gDebugMenu.page = page;
  if (page >= MENU_PAGES) {
    gDebugMenu.visited |= 1 << (page - MENU_PAGES);
    gDebugMenu.index[page] = 0;
    gDebugMenu.top[page] = 0;
  }
  ShowPicture();
}

static void ChooseRow(u32 target) {
  switch (target) {
#if MOD_CARD_ANIMATIONS
  case DO_CARD_ANIMATIONS:
    CardAnim_Toggle();
    break;
  case DO_ANIMATION_SPEED:
    CardAnim_NextSpeed();
    if (!CardAnim_Enabled())
      CardAnim_NextSpeed();
    break;
#endif
  case DO_AI_BOTH_SIDES:
    gAiBothSides ^= TRUE;
    break;
  case DO_SAVE:
    SaveAnywhere();
    gDebugMenu.saved = TRUE;
    break;
  default:
    OpenPage(target);
    break;
  }
}

/* A on an entry. Returns TRUE if the menu is done. */
static bool32 Choose(void) {
  u32 page = gDebugMenu.page;
  u32 index = gDebugMenu.index[page];

  switch (page) {
  case PAGE_MUSIC:
    if (index < ARRAY_COUNT(sMusic))
      PlayMusic(sMusic[index].id);
    else
      PlayModMusic(index - ARRAY_COUNT(sMusic));
    gDebugMenu.playing = index;
    break;
#if MOD_CUSTOM_VOICES
  case PAGE_VOICES:
    PlayModVoice(index);
    break;
#endif
  case PAGE_GRAPHICS:
    PlayGraphic(sArt[index].id);
    break;
  case PAGE_DUELISTS:
    StartDuel(sDuelists[index].id);
    break;
  case PAGE_CURSORS:
    PlayMusic(SFX_SELECT);
    gMenuCursor = index;
    SaveModSettings();
    break;
  case PAGE_MATCH:
    PlayMusic(SFX_SELECT);
    gMatchSetter = index;
    RefreshMatchDuelist();
    break;
  case PAGE_RULESETS:
    PlayMusic(SFX_SELECT);
    gRuleset = index;
    SaveModSettings();
    break;
  case PAGE_DECKS:
    PlayMusic(SFX_SELECT);
    UseDeckPreset(index);
    break;
  case PAGE_TIMED:
    StartTimedDuel(index);
    break;
  case PAGE_TUTORIALS:
    StartTutorial(index);
    break;
  case PAGE_SETTINGS:
    ChooseSetting(index);
    break;
  case PAGE_MAPS:
    PlayMusic(SFX_SELECT);
    Warp(sMaps[index].id, 0);
    return TRUE;
  case PAGE_SCENES:
    PlayMusic(SFX_SELECT);
    Warp(sScenes[index][0], sScenes[index][1]);
    return TRUE;
  default:
    if (page < MENU_PAGES) {
      PlayMusic(SFX_SELECT);
      ChooseRow(sPages[page].rows[index].target);
    }
    break;
  }
  return FALSE;
}

static u32 MoveCursor(u32 index, u32 count) {
  u32 buttons = gNewButtons | gRepeatedOrNewButtons;

  if (buttons & DPAD_UP)
    return index != 0 ? index - 1 : count - 1;
  if (buttons & DPAD_DOWN)
    return index + 1 < count ? index + 1 : 0;
  if (buttons & (DPAD_LEFT | L_BUTTON))
    return index >= PANEL_LIST_ROWS ? index - PANEL_LIST_ROWS : 0;
  if (buttons & (DPAD_RIGHT | R_BUTTON))
    return index + PANEL_LIST_ROWS < count ? index + PANEL_LIST_ROWS : count - 1;
  return index;
}

static void RunMenu(void) {
  struct DebugMenu *menu = &gDebugMenu;

  menu->playing = NOTHING_CHOSEN;
  menu->saved = FALSE;
  OpenPanel();
  OpenPage(PAGE_ROOT);
  while (1) {
    u32 page = menu->page;
    u32 index;

    DrawPage();
    if (gNewButtons & B_BUTTON) {
      PlayMusic(SFX_CANCEL);
      if (page == PAGE_ROOT)
        break;
      HidePanelPicture();
      OpenPage(sPages[page].parent);
      continue;
    }
    if (gNewButtons & A_BUTTON) {
      if (Choose())
        break;
      continue;
    }
    index = MoveCursor(menu->index[page], PageCount(page));
    if (index != menu->index[page]) {
      PlayMusic(SFX_MOVE_CURSOR);
      menu->index[page] = index;
      if (index < menu->top[page])
        menu->top[page] = index;
      if (index >= menu->top[page] + PANEL_LIST_ROWS)
        menu->top[page] = index - (PANEL_LIST_ROWS - 1);
      ShowPicture();
    } else if (page == PAGE_REACTIONS) {
      StepReaction();
    }
    UpdateModVoiceDuck();
  }

  /* Nothing on the overworld would turn the music back up under a clip. */
  RestoreModMusicVolume();
  ClosePanel();
  PlayOverworldMusic();
}

bool8 TryDebugMenu(void) {
  static const s8 sStepX[] = {0, -1, 0, 1};
  static const s8 sStepY[] = {1, 0, -1, 0};
  const struct Object *player = &gOverworld.objects[0];
  u8 x = player->x + sStepX[player->direction];
  u8 y = player->y + sStepY[player->direction];

  if (GetObjectIdInFrontOfPlayer(x, y, player->direction) != -1)
    return FALSE;
  PlayMusic(SFX_SELECT);
  RunMenu();
  return TRUE;
}

#endif
