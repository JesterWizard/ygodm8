/* Debug menu glass panel root (port of gx-duel-academy src/ram_display.c
 * menu). Replaces the old sidebar root list: a translucent panel with its
 * own proportional-font strip renderer over the live overworld.
 *
 * Presentation: BG0 is entirely ours while the panel is open (charbase 1,
 * screenbase 19, as in the legacy viewers), BG1 is the solid-black
 * backdrop, and BG2/BG3/OBJ keep their overworld enables. The list area
 * sits in WIN0 (alpha blend, BG0 over the layers behind it) and the whole
 * panel in WIN1 (BG0 only), so header/footer stay opaque — the same
 * window trick gx uses.
 *
 * Opening a viewer tears the panel down to the legacy sidebar graphics
 * (DebugMenuLoadGraphics), runs the existing viewer loop, then reloads
 * the panel. Viewer backends are unchanged.
 *
 * State, canvas, cellmap and dedup representatives live in EWRAM
 * (gDebugPanelState/Canvas/Cellmap/Reps in asm/ram_map_ewram.s).
 */
#include "global.h"
#include "configs/runtime.h"
#include "constants/music_ids.h"
#include "debug_menu.h"
#include "debug_menu_internal.h"
#include "debug_save_anywhere.h"

extern u16 gOamBuffer[];
extern const u16 gOverworldEntityPalettes[];

/* ---- EWRAM panel buffers (asm/ram_map_ewram.s) ---- */
#define PANEL_COLS 28
#define PANEL_ROWS 18
#define PANEL_TILES (PANEL_COLS * PANEL_ROWS)
#define PANEL_W (PANEL_COLS * 8)
#define PANEL_H (PANEL_ROWS * 8)
#define PANEL_TX0 1
#define PANEL_TY0 1

extern u32 gDebugPanelCanvas[PANEL_TILES * 8];
extern u8 gDebugPanelCellmap[PANEL_TILES];
extern u16 gDebugPanelReps[PANEL_TILES];

/* ---- Font (tools/gen_debug_menu_font.py -> generated header) ---- */
typedef struct {
  u32 rows[9]; /* 4bpp nibble masks, pixel 0 in the low nibble */
  u8 width;
} DebugGlyph;

#include "../generated/debug_menu_font.h"

/* ---- Palette (borrowed BG palette bank 15, as in gx) ---- */
#define DBG_RGB(r, g, b) ((u16)((r) | ((g) << 5) | ((b) << 10)))
#define C_CLEAR 0
#define C_TEXT 1
#define C_SHADOW 2
#define C_DIM 3
#define C_ACCENT 4
#define C_ON 5
#define C_OFF 6
#define C_BORDER 7
#define C_RULE 8
#define C_HEAD_TOP 9
#define C_HEAD_BOT 10
#define C_SEL_TOP 11
#define C_SEL_BOT 12
#define C_GLOW 13
#define C_DISABLED 14
#define C_BODY 15

static const u16 sPanelPalette[16] APPEND_RODATA = {
    DBG_RGB(0, 0, 0),    /* CLEAR */
    DBG_RGB(31, 31, 31), /* TEXT */
    DBG_RGB(0, 1, 4),    /* SHADOW */
    DBG_RGB(17, 20, 25), /* DIM */
    DBG_RGB(10, 26, 31), /* ACCENT */
    DBG_RGB(11, 27, 29), /* ON */
    DBG_RGB(7, 9, 13),   /* OFF */
    DBG_RGB(12, 20, 30), /* BORDER */
    DBG_RGB(5, 9, 17),   /* RULE */
    DBG_RGB(13, 21, 31), /* HEAD_TOP */
    DBG_RGB(4, 8, 18),   /* HEAD_BOT */
    DBG_RGB(9, 17, 29),  /* SEL_TOP */
    DBG_RGB(5, 11, 22),  /* SEL_BOT */
    DBG_RGB(17, 27, 31), /* GLOW */
    DBG_RGB(10, 12, 16), /* DISABLED */
    DBG_RGB(1, 2, 7),    /* BODY */
};

/* Icon codes in sDebugFont (see tools/gen_debug_menu_font.py). */
#define ICON_DISC 0x01
#define ICON_A 0x02
#define ICON_B 0x03
#define ICON_CHEVRON 0x04
#define ICON_CURSOR 0x05
#define ICON_L 0x09
#define ICON_R 0x0A

#define PANEL_BLDCNT 0x3E41
#define PANEL_BLDALPHA 0x040C /* EVA 12 | EVB 4 << 8 (final glass blend) */
#define LIST_Y 24
#define ROW_H 11
#define LIST_ROWS 8
#define LIST_END (LIST_Y + LIST_ROWS * ROW_H)
#define SEP_Y 113
#define DESC_Y 116
#define HINT_Y 128
#define BAR_RIGHT 216

#define SCR_ROOT 0
#define SCR_VIEWERS 1
#define SCR_WORLD 2
#define SCR_DUEL 3
#define SCR_SYSTEM 4
#define SCR_COUNT 5

#define ROW_OPEN 0
#define ROW_ACTION 1

typedef struct {
  const char *label;
  const char *desc;
  u8 type;
  u8 arg; /* OPEN: target screen; ACTION: legacy root item index */
} MenuRow;

/* Legacy root item indices (dispatch order of the old DebugMenuRoot). */
enum {
  ITEM_MUSIC = 0,
  ITEM_PORTRAIT,
  ITEM_SPRITE,
  ITEM_REACTION,
  ITEM_GRAPHIC,
  ITEM_VOICE,
  ITEM_MATCH_SETTER,
  ITEM_MAP,
  ITEM_SCENE,
  ITEM_AI_MODE,
  ITEM_RULESET,
  ITEM_DECK_PRESET,
  ITEM_RUNTIME_CONFIG,
  ITEM_TIMED_DUEL,
  ITEM_MECHANICS,
  ITEM_CURSOR,
  ITEM_SAVE_ANYWHERE,
  ITEM_COUNT
};

static const char sStr_Viewers[] APPEND_RODATA = "Viewers";
static const char sStr_Games_assets_and_previews[] APPEND_RODATA = "Games assets and previews";
static const char sStr_World[] APPEND_RODATA = "World";
static const char sStr_Spawns_warps_and_scenes[] APPEND_RODATA = "Spawns, warps and scenes";
static const char sStr_Duel[] APPEND_RODATA = "Duel";
static const char sStr_AI_rulesets_and_deck_tests[] APPEND_RODATA = "AI, rulesets and deck tests";
static const char sStr_System[] APPEND_RODATA = "System";
static const char sStr_Runtime_config_and_save[] APPEND_RODATA = "Runtime config and save";
static const char sStr_Music[] APPEND_RODATA = "Music";
static const char sStr_Preview_soundtrack_tracks[] APPEND_RODATA = "Preview soundtrack tracks";
static const char sStr_Portrait[] APPEND_RODATA = "Portrait";
static const char sStr_Dialogue_portrait_preview[] APPEND_RODATA = "Dialogue portrait preview";
static const char sStr_Sprite[] APPEND_RODATA = "Sprite";
static const char sStr_Overworld_sprite_preview[] APPEND_RODATA = "Overworld sprite preview";
static const char sStr_Reaction[] APPEND_RODATA = "Reaction";
static const char sStr_Reaction_bubble_preview[] APPEND_RODATA = "Reaction bubble preview";
static const char sStr_Graphic[] APPEND_RODATA = "Graphic";
static const char sStr_Overworld_graphics_preview[] APPEND_RODATA = "Overworld graphics preview";
static const char sStr_Voice[] APPEND_RODATA = "Voice";
static const char sStr_Preview_voice_clips[] APPEND_RODATA = "Preview voice clips";
static const char sStr_Cursor[] APPEND_RODATA = "Cursor";
static const char sStr_Cursor_icon_preview[] APPEND_RODATA = "Cursor icon preview";
static const char sStr_Match_Setter[] APPEND_RODATA = "Match Setter";
static const char sStr_Spawn_a_test_duelist[] APPEND_RODATA = "Spawn a test duelist";
static const char sStr_Map_Teleport[] APPEND_RODATA = "Map Teleport";
static const char sStr_Warp_to_a_preset_map[] APPEND_RODATA = "Warp to a preset map";
static const char sStr_Scene_Viewer[] APPEND_RODATA = "Scene Viewer";
static const char sStr_Run_a_map_entry_script[] APPEND_RODATA = "Run a map entry script";
static const char sStr_AI_Mode[] APPEND_RODATA = "AI Mode";
static const char sStr_AI_both_sides_toggle[] APPEND_RODATA = "AI both sides toggle";
static const char sStr_Ruleset[] APPEND_RODATA = "Ruleset";
static const char sStr_Duel_ruleset_presets[] APPEND_RODATA = "Duel ruleset presets";
static const char sStr_Deck_Presets[] APPEND_RODATA = "Deck Presets";
static const char sStr_Test_deck_loadouts[] APPEND_RODATA = "Test deck loadouts";
static const char sStr_Timed_Duels[] APPEND_RODATA = "Timed Duels";
static const char sStr_Timed_duel_puzzles[] APPEND_RODATA = "Timed duel puzzles";
static const char sStr_Mechanics[] APPEND_RODATA = "Mechanics";
static const char sStr_Mechanics_tutorial_scenes[] APPEND_RODATA = "Mechanics tutorial scenes";
static const char sStr_Runtime_Config[] APPEND_RODATA = "Runtime Config";
static const char sStr_Runtime_feature_toggles[] APPEND_RODATA = "Runtime feature toggles";
static const char sStr_Save_Anywhere[] APPEND_RODATA = "Save Anywhere";
static const char sStr_Save_from_any_tile[] APPEND_RODATA = "Save from any tile";
static const char sStr_Debug_Menu[] APPEND_RODATA = "Debug Menu";
static const char sStr_Debug_Viewers[] APPEND_RODATA = "Debug > Viewers";
static const char sStr_Debug_World[] APPEND_RODATA = "Debug > World";
static const char sStr_Debug_Duel[] APPEND_RODATA = "Debug > Duel";
static const char sStr_Debug_System[] APPEND_RODATA = "Debug > System";
static const char sStr_Open[] APPEND_RODATA = "Open";
static const char sStr_Close[] APPEND_RODATA = "Close";
static const char sStr_Back[] APPEND_RODATA = "Back";
static const char sStr_Page[] APPEND_RODATA = "Page";
static const char sStr_Empty[] APPEND_RODATA = "";

static const MenuRow sRowsRoot[4] APPEND_RODATA = {
    {sStr_Viewers, sStr_Games_assets_and_previews, ROW_OPEN, SCR_VIEWERS},
    {sStr_World, sStr_Spawns_warps_and_scenes, ROW_OPEN, SCR_WORLD},
    {sStr_Duel, sStr_AI_rulesets_and_deck_tests, ROW_OPEN, SCR_DUEL},
    {sStr_System, sStr_Runtime_config_and_save, ROW_OPEN, SCR_SYSTEM},
};
static const MenuRow sRowsViewers[7] APPEND_RODATA = {
    {sStr_Music, sStr_Preview_soundtrack_tracks, ROW_ACTION, ITEM_MUSIC},
    {sStr_Portrait, sStr_Dialogue_portrait_preview, ROW_ACTION, ITEM_PORTRAIT},
    {sStr_Sprite, sStr_Overworld_sprite_preview, ROW_ACTION, ITEM_SPRITE},
    {sStr_Reaction, sStr_Reaction_bubble_preview, ROW_ACTION, ITEM_REACTION},
    {sStr_Graphic, sStr_Overworld_graphics_preview, ROW_ACTION, ITEM_GRAPHIC},
    {sStr_Voice, sStr_Preview_voice_clips, ROW_ACTION, ITEM_VOICE},
    {sStr_Cursor, sStr_Cursor_icon_preview, ROW_ACTION, ITEM_CURSOR},
};
static const MenuRow sRowsWorld[3] APPEND_RODATA = {
    {sStr_Match_Setter, sStr_Spawn_a_test_duelist, ROW_ACTION, ITEM_MATCH_SETTER},
    {sStr_Map_Teleport, sStr_Warp_to_a_preset_map, ROW_ACTION, ITEM_MAP},
    {sStr_Scene_Viewer, sStr_Run_a_map_entry_script, ROW_ACTION, ITEM_SCENE},
};
static const MenuRow sRowsDuel[5] APPEND_RODATA = {
    {sStr_AI_Mode, sStr_AI_both_sides_toggle, ROW_ACTION, ITEM_AI_MODE},
    {sStr_Ruleset, sStr_Duel_ruleset_presets, ROW_ACTION, ITEM_RULESET},
    {sStr_Deck_Presets, sStr_Test_deck_loadouts, ROW_ACTION, ITEM_DECK_PRESET},
    {sStr_Timed_Duels, sStr_Timed_duel_puzzles, ROW_ACTION, ITEM_TIMED_DUEL},
    {sStr_Mechanics, sStr_Mechanics_tutorial_scenes, ROW_ACTION, ITEM_MECHANICS},
};
static const MenuRow sRowsSystem[2] APPEND_RODATA = {
    {sStr_Runtime_Config, sStr_Runtime_feature_toggles, ROW_ACTION, ITEM_RUNTIME_CONFIG},
    {sStr_Save_Anywhere, sStr_Save_from_any_tile, ROW_ACTION, ITEM_SAVE_ANYWHERE},
};

static const MenuRow *const sScreenRows[SCR_COUNT] APPEND_RODATA = {
    sRowsRoot, sRowsViewers, sRowsWorld, sRowsDuel, sRowsSystem,
};
static const u8 sScreenCounts[SCR_COUNT] APPEND_RODATA = {4, 7, 3, 5, 2};
static const char *const sScreenTitles[SCR_COUNT] APPEND_RODATA = {
    sStr_Debug_Menu, sStr_Debug_Viewers, sStr_Debug_World, sStr_Debug_Duel, sStr_Debug_System,
};

struct PanelState {
  u8 screen;
  u8 cursor[SCR_COUNT];
  u8 dirty;
  u8 published; /* first burst done: windows/blend may be enabled */
  u8 palBank;   /* borrowed BG palette bank (picked free at load; 0 = not picked) */
  u16 saveTileBase; /* first borrowed cbb1 tile index */
  u16 saveTileCap;  /* borrowed tile run length */
  u32 appliedMask; /* bit n: legacy item n opened this boot */
  u16 savedDispcnt;
  u16 savedBg0Cnt;
  u16 savedBldCnt;
  u16 savedBldAlpha;
  u16 savedBldY;
  u16 savedWinIn;
  u16 savedWinOut;
  u16 savedPal[16];
};

extern u8 gDebugPanelState[0x100];

static struct PanelState *PanelSt(void) {
  return (struct PanelState *)gDebugPanelState;
}

/* ---- Strip renderer (gx port) ---- */
typedef struct {
  u32 *px;
  s16 sy;
} PanelStrip;

typedef struct {
  u8 screen;
  u8 count;
  u8 cursor;
  const char *title;
  char ctx[24];
  char desc[64];
  const char *hintA;
  const char *hintB;
  const char *hintLR;
  s16 barRight;
  s16 valueRight;
  u32 applied;
} PanelView;

static s32 Strip_Hits(const PanelStrip *s, s32 y0, s32 y1) {
  return y1 >= s->sy && y0 < s->sy + 8;
}

static void Strip_Span(const PanelStrip *s, s32 y, s32 x0, s32 x1, u8 color) {
  u32 fill;
  u32 m0;
  u32 m1;
  u32 *row;
  s32 n;

  if (y < s->sy || y >= s->sy + 8)
    return;
  if (x0 < 0)
    x0 = 0;
  if (x1 > PANEL_W - 1)
    x1 = PANEL_W - 1;
  if (x0 > x1)
    return;
  fill = (u32)color * 0x11111111;
  row = s->px + (x0 >> 3) * 8 + (y - s->sy);
  m0 = 0xFFFFFFFFu << ((x0 & 7) * 4);
  m1 = 0xFFFFFFFFu >> ((7 - (x1 & 7)) * 4);
  n = (x1 >> 3) - (x0 >> 3);
  if (n == 0) {
    m0 &= m1;
    *row = (*row & ~m0) | (fill & m0);
    return;
  }
  *row = (*row & ~m0) | (fill & m0);
  row += 8;
  while (--n != 0) {
    *row = fill;
    row += 8;
  }
  *row = (*row & ~m1) | (fill & m1);
}

static void Strip_Rect(const PanelStrip *s, s32 x0, s32 y0, s32 x1, s32 y1, u8 color) {
  s32 y;

  if (!Strip_Hits(s, y0, y1))
    return;
  for (y = y0; y <= y1; y++)
    Strip_Span(s, y, x0, x1, color);
}

static s32 Strip_TextPass(const PanelStrip *s, s32 x, s32 y, const char *str, u8 color) {
  s32 r0 = s->sy - y;
  s32 r1 = s->sy + 8 - y;
  u32 fill = (u32)color * 0x11111111;
  u32 *base;

  if (r0 < 0)
    r0 = 0;
  if (r1 > 9)
    r1 = 9;
  base = s->px + (y + r0 - s->sy);
  for (; *str != '\0'; str++) {
    const DebugGlyph *g = &sDebugFont[(u8)*str & 0x7F];
    s32 t = x >> 3;
    s32 sh = (x & 7) * 4;

    if (r0 < r1 && x >= 0 && t < PANEL_COLS) {
      const u32 *m = g->rows + r0;
      u32 *row = base + t * 8;
      s32 n = r1 - r0;

      if (sh == 0 || t + 1 >= PANEL_COLS) {
        do {
          u32 k = *m++ << sh;

          if (k != 0)
            *row = (*row & ~k) | (fill & k);
          row++;
        } while (--n != 0);
      } else {
        s32 rsh = 32 - sh;

        do {
          u32 k = *m++;
          if (k != 0) {
            u32 lo = k << sh;
            u32 hi = k >> rsh;

            row[0] = (row[0] & ~lo) | (fill & lo);
            if (hi != 0)
              row[8] = (row[8] & ~hi) | (fill & hi);
          }
          row++;
        } while (--n != 0);
      }
    }
    x += g->width + 1;
  }
  return x;
}

static s32 PanelTextWidth(const char *str) {
  s32 w = 0;

  while (*str != '\0') {
    w += sDebugFont[(u8)*str & 0x7F].width + 1;
    str++;
  }
  return w != 0 ? w - 1 : 0;
}

static s32 Strip_Text(const PanelStrip *s, s32 x, s32 y, const char *str, u8 color, u8 shadow) {
  if (!Strip_Hits(s, y, y + 9))
    return x + PanelTextWidth(str) + 1;
  if (shadow != C_CLEAR)
    Strip_TextPass(s, x + 1, y + 1, str, shadow);
  return Strip_TextPass(s, x, y, str, color);
}

static void Strip_TextRight(const PanelStrip *s, s32 right, s32 y, const char *str, u8 color, u8 shadow) {
  Strip_Text(s, right - PanelTextWidth(str) + 1, y, str, color, shadow);
}

static s32 Strip_Glyph(const PanelStrip *s, s32 x, s32 y, u8 code, u8 color) {
  char str[2];

  str[0] = (char)code;
  str[1] = '\0';
  return Strip_TextPass(s, x, y, str, color) - x;
}

static s32 Strip_ButtonHint(const PanelStrip *s, s32 x, s32 y, u8 letter, const char *label) {
  Strip_Glyph(s, x, y, ICON_DISC, C_ACCENT);
  Strip_Glyph(s, x + 2, y + 1, letter, C_BODY);
  x += 10;
  x = Strip_Text(s, x, y, label, C_DIM, C_CLEAR);
  return x + 9;
}

/* Check mark (7x6, two pixels thick) whose left edge is x, top y. */
static void Strip_Tick(const PanelStrip *s, s32 x, s32 y, u8 color) {
  s32 i;

  if (!Strip_Hits(s, y, y + 6))
    return;
  for (i = 0; i < 3; i++) {
    Strip_Span(s, y + 2 + i, x + i, x + i, color);
    Strip_Span(s, y + 3 + i, x + i, x + i, color);
  }
  for (i = 0; i < 4; i++) {
    Strip_Span(s, y + 3 - i, x + 3 + i, x + 3 + i, color);
    Strip_Span(s, y + 4 - i, x + 3 + i, x + 3 + i, color);
  }
}

static const MenuRow *RowAt(u8 screen, u8 idx) {
  return &sScreenRows[screen][idx];
}

static void RenderStrip(const PanelView *v, const PanelStrip *s) {
  u32 i;
  s32 vi;

  for (i = 0; i < PANEL_COLS * 8; i++)
    s->px[i] = (u32)C_BODY * 0x11111111;
  Strip_Span(s, 0, 0, PANEL_W - 1, C_BORDER);
  Strip_Span(s, PANEL_H - 1, 0, PANEL_W - 1, C_BORDER);
  Strip_Rect(s, 0, 0, 0, PANEL_H - 1, C_BORDER);
  Strip_Rect(s, PANEL_W - 1, 0, PANEL_W - 1, PANEL_H - 1, C_BORDER);
  Strip_Rect(s, 1, 1, PANEL_W - 2, 2, C_HEAD_TOP);
  Strip_Rect(s, 1, 3, PANEL_W - 2, 19, C_HEAD_BOT);
  Strip_Span(s, 20, 1, PANEL_W - 2, C_BORDER);
  if (Strip_Hits(s, 7, 15)) {
    Strip_Text(s, 8, 7, v->title, C_TEXT, C_CLEAR);
    Strip_TextRight(s, PANEL_W - 8, 7, v->ctx, C_DIM, C_CLEAR);
  }
  for (vi = 0; vi < LIST_ROWS; vi++) {
    u8 idx = (u8)vi;
    const MenuRow *row;
    s32 y;
    s32 selected;

    if (idx >= v->count)
      break;
    row = RowAt(v->screen, idx);
    y = LIST_Y + vi * ROW_H;
    selected = idx == v->cursor;
    if (selected) {
      Strip_Rect(s, 3, y, v->barRight, y, C_SEL_TOP);
      Strip_Rect(s, 3, y + 1, v->barRight, y + 9, C_SEL_BOT);
      Strip_Glyph(s, 5, y + 1, ICON_CURSOR, C_TEXT);
    }
    Strip_Text(s, 14, y + 1, row->label, selected ? C_TEXT : C_DIM, C_SHADOW);
    Strip_Glyph(s, v->valueRight - 3, y + 1, ICON_CHEVRON, selected ? C_TEXT : C_DIM);
    if (row->type == ROW_ACTION && (v->applied & (1u << row->arg)))
      Strip_Tick(s, v->valueRight - 14, y + 2, C_ON);
  }
  Strip_Span(s, SEP_Y, 1, PANEL_W - 2, C_RULE);
  if (Strip_Hits(s, DESC_Y, DESC_Y + 9))
    Strip_Text(s, 8, DESC_Y, v->desc, C_DIM, C_CLEAR);
  if (Strip_Hits(s, HINT_Y, HINT_Y + 9)) {
    s32 x;

    x = Strip_ButtonHint(s, 8, HINT_Y, ICON_A, v->hintA);
    x = Strip_ButtonHint(s, x, HINT_Y, ICON_B, v->hintB);
    x = Strip_ButtonHint(s, x, HINT_Y, ICON_L, sStr_Empty);
    Strip_ButtonHint(s, x, HINT_Y, ICON_R, v->hintLR);
  }
}

static void BuildViewText(struct PanelState *st, PanelView *v) {
  const MenuRow *row;
  s32 len;
  s32 i;

  row = RowAt(v->screen, v->cursor);
  /* Header context: "c / n" position readout. */
  len = 0;
  if (v->cursor + 1 >= 10)
    v->ctx[len++] = '1';
  v->ctx[len++] = (char)('0' + (v->cursor + 1) % 10);
  v->ctx[len++] = ' ';
  v->ctx[len++] = '/';
  v->ctx[len++] = ' ';
  if (v->count >= 10)
    v->ctx[len++] = '1';
  v->ctx[len++] = (char)('0' + v->count % 10);
  v->ctx[len] = '\0';

  for (i = 0; row->desc[i] != '\0' && i < 63; i++)
    v->desc[i] = row->desc[i];
  v->desc[i] = '\0';

  v->hintA = sStr_Open;
  v->hintB = v->screen == SCR_ROOT ? sStr_Close : sStr_Back;
  v->hintLR = sStr_Page;
  (void)st;
}

/* ---- Render + dedup (gx port, fixed tile base) ---- */
static s32 TileEq(const u32 *a, const u32 *b) {
  s32 i;

  for (i = 0; i < 8; i++)
    if (a[i] != b[i])
      return 0;
  return 1;
}

static u32 PanelRender(void) {
  struct PanelState *st = PanelSt();
  PanelView v;
  PanelStrip s;
  u16 *reps = gDebugPanelReps;
  u8 *cellmap = gDebugPanelCellmap;
  u32 *canvas = gDebugPanelCanvas;
  u32 uniq;
  s32 cell;
  s32 strip;
  s16 table[512];

  v.screen = st->screen;
  v.count = sScreenCounts[st->screen];
  v.cursor = st->cursor[st->screen];
  if (v.cursor >= v.count)
    v.cursor = (u8)(v.count - 1);
  v.title = sScreenTitles[st->screen];
  v.applied = st->appliedMask;
  v.barRight = BAR_RIGHT;
  v.valueRight = v.barRight - 4;
  BuildViewText(st, &v);

  for (strip = 0; strip < PANEL_ROWS; strip++) {
    s.px = canvas + strip * PANEL_COLS * 8;
    s.sy = (s16)(strip * 8);
    RenderStrip(&v, &s);
  }
  uniq = 0;
  for (cell = 0; cell < 512; cell++)
    table[cell] = -1;
  for (cell = 0; cell < PANEL_TILES; cell++) {
    const u32 *tile = canvas + cell * 8;
    s32 found = -1;
    u32 h = (tile[0] * 31u + tile[1]) * 31u + tile[2];
    u32 slot;

    h = (h * 31u + tile[3]) * 31u + tile[4];
    h = (h * 31u + tile[5]) * 31u + tile[6];
    h = (h * 31u + tile[7]);
    slot = (h ^ (h >> 11)) & 511;
    while (table[slot] >= 0) {
      if (TileEq(tile, canvas + reps[table[slot]] * 8)) {
        found = table[slot];
        break;
      }
      slot = (slot + 1) & 511;
    }
    if (found < 0) {
      if (uniq < st->saveTileCap) {
        reps[uniq] = (u16)cell;
        found = (s32)uniq;
        table[slot] = (s16)uniq;
        uniq++;
      } else {
        found = 0; /* borrowed run exhausted: reuse first unique tile */
      }
    }
    cellmap[cell] = (u8)found;
  }
  return uniq;
}

static void PanelWaitVBlankSpin(void) {
  u32 timeout = 100000;

  while ((REG_VCOUNT < 160 || REG_VCOUNT > 175) && timeout != 0)
    timeout--;
}

static void DebugMenuPanelVBlank(void);

/* Publish the rendered panel: palette bank, unique tiles (borrowed
 * cbb1 run saveTileBase..+uniq, tile 0 stays the blank), and sbb19
 * cells, in staging and VRAM. */
static void PanelBurst(u32 uniq) {
  struct PanelState *st = PanelSt();
  u32 id;
  s32 row;
  s32 col;
  const u8 *cm = gDebugPanelCellmap;
  vu16 *pal = (vu16 *)(((u8 *)0x05000000) + st->palBank * 32);
  u16 palMask = (u16)st->palBank << 12;

  PanelWaitVBlankSpin();
  for (id = 0; id < 16; id++)
    pal[id] = sPanelPalette[id];
  for (id = 0; id < uniq; id++) {
    u32 *src = gDebugPanelCanvas + gDebugPanelReps[id] * 8;
    u32 *dst = (u32 *)((u8 *)(0x06004000) + (st->saveTileBase + id) * 32);
    u32 *stage = (u32 *)(gBgVram.cbb1 + (st->saveTileBase + id) * 32);

    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    /* Mirror into staging too: vanilla VBlank uploads re-copy BG
     * staging to VRAM, and after a viewer visit the staging range
     * holds legacy glyph tiles — without the mirror they bleed back
     * over the panel tiles on the next upload. */
    stage[0] = src[0];
    stage[1] = src[1];
    stage[2] = src[2];
    stage[3] = src[3];
    stage[4] = src[4];
    stage[5] = src[5];
    stage[6] = src[6];
    stage[7] = src[7];
  }
  /* All staging fills + VRAM copies live here, inside VBlank, so the
   * overworld frame being displayed at open is never recoloured or
   * blanked mid-frame, and vanilla VBlank cannot re-upload blanked
   * staging before publish. BG1 is disabled in DISPCNT (see the
   * register section), so charblock 0 is never touched: blanking
   * its first 2KB for a screenbase-0 backdrop map blanked the
   * 8bpp BG2 layer's tiles 0-31. */
  CpuFill16(0, gBgVram.cbb1, 32);
  CpuFill16(DEBUG_BG1_TEXT_PAL_BANK << 12, gBgVram.sbb19, sizeof(gBgVram.sbb19));
  CpuCopy32(gBgVram.cbb1, (void *)0x06004000, 32);
  CpuCopy32(gBgVram.sbb19, (void *)0x06009800, 0x800);
  for (row = 0; row < PANEL_ROWS; row++) {
    for (col = 0; col < PANEL_COLS; col++) {
      u16 entry = (u16)(palMask | (st->saveTileBase + *cm++));
      gBgVram.sbb19[PANEL_TY0 + row][PANEL_TX0 + col] = entry;
      ((u16 *)0x06009800)[(PANEL_TY0 + row) * 32 + (PANEL_TX0 + col)] = entry;
    }
  }
  /* Windows/blend go live only now that the first frame is published
   * (still inside the VBlank spin window), matching gx: enabling them
   * in the VBlank callback before the first burst showed an empty
   * blended rectangle for a frame or two at open. The burst also sets
   * the BG CNTs/scroll itself: the registered VBlank callback does
   * not run while the main loop is blocked in the menu (verified by
   * counter dump), so nothing else reapplies them after the legacy
   * interludes (WaitRelease/viewer loads) that leave legacy values. */
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_16COLOR | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(DEBUG_BG0_SBB);
  REG_BG0HOFS = 0;
  REG_BG0VOFS = 0;
  /* BG1 mirrors the panel map (same charbase/screenbase, priority 2):
   * its pixels match BG0's, so it adds nothing visible and needs no
   * backdrop screenblock of its own. */
  REG_BLDCNT = PANEL_BLDCNT;
  REG_BLDALPHA = PANEL_BLDALPHA;
  REG_WIN0H = WIN_RANGE(8, 232);
  REG_WIN0V = WIN_RANGE(29, 121);
  REG_WIN1H = WIN_RANGE(8, 232);
  REG_WIN1V = WIN_RANGE(8, 152);
  REG_WININ = 0x013F; /* WIN0: BG0-BG3+OBJ (glass, sprites visible); WIN1: BG0 only (opaque bands) */
  REG_WINOUT = 0x003F;
  /* BG2/BG3 enables come from the saved overworld DISPCNT, not the
   * current register: legacy interludes (WaitRelease/viewer loads)
   * clear them, and preserving from current value lost the layers
   * behind the glass after the first transition. */
  REG_DISPCNT = (st->savedDispcnt & (DISPCNT_BG2_ON | DISPCNT_BG3_ON)) |
                DISPCNT_BG0_ON | DISPCNT_OBJ_ON |
                DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
  /* Re-register our callback: input helpers (DebugMenuWaitRelease on
   * the A-press path) switch it to the legacy DebugMenuVBlank, which
   * would otherwise override these registers every frame after the
   * first burst (panel shifted, windows/blend lost). */
  SetVBlankCallback(DebugMenuPanelVBlank);
  st->published = 1;
}

/* ---- VBlank: vanilla overworld first, then panel registers ---- */
static void DebugMenuPanelVBlank(void) {
  struct PanelState *st = PanelSt();

  ((void (*)(void))(THUMB_VBLANK_OVERWORLD | 1))();
  if (!st->published) {
    /* Nothing published yet: leave the overworld display exactly as
     * vanilla set it. The first burst switches everything at once;
     * touching BG regs here blanked/recoloured the background for the
     * frames between open and publish. */
    return;
  }
  /* BG2/BG3 enables come from the saved overworld DISPCNT (see
   * PanelBurst), not the current register. */
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_16COLOR | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(DEBUG_BG0_SBB);
  REG_BG0HOFS = 0;
  REG_BG0VOFS = 0;
  if (st->published) {
    REG_DISPCNT = (st->savedDispcnt & (DISPCNT_BG2_ON | DISPCNT_BG3_ON)) |
                  DISPCNT_BG0_ON | DISPCNT_OBJ_ON |
                  DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
    REG_BLDCNT = PANEL_BLDCNT;
    REG_BLDALPHA = PANEL_BLDALPHA;
    REG_WIN0H = WIN_RANGE(8, 232);
    REG_WIN0V = WIN_RANGE(29, 121);
    REG_WIN1H = WIN_RANGE(8, 232);
    REG_WIN1V = WIN_RANGE(8, 152);
    REG_WININ = 0x013F; /* WIN0: BG0-BG3+OBJ (glass, sprites visible); WIN1: BG0 only (opaque bands) */
    REG_WINOUT = 0x003F;
  } else {
    /* No burst published yet (just opened/reloaded): keep windows and
     * blending off so the empty panel area cannot flash a blended
     * rectangle before the first burst. */
    REG_DISPCNT = (REG_DISPCNT & (DISPCNT_BG2_ON | DISPCNT_BG3_ON)) |
                  DISPCNT_BG0_ON | DISPCNT_OBJ_ON;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_WININ = 0x3F3F;
    REG_WINOUT = 0x3F3F;
  }
}

/* Pick, before anything is touched, a free tile run in charblock 1
 * and a free BG palette bank for the panel (gx PickPanelResources,
 * adapted): scan the live VRAM tilemaps of BG1-BG3 (the layers still
 * visible behind/around the panel; BG0 and BG1's backdrop are ours
 * while open) and borrow the longest unmarked run of cbb1 slots and
 * the highest palette bank none of them references.
 *
 * Writing panel tiles at cbb1 tile 1 clobbered tiles the overworld
 * layers sharing charblock 1 use — visible as speckled tiles and a
 * black bar behind the glass. Fallback if no run of 128+ exists:
 * tile 256, the range the legacy viewer's text tiles occupied.
 * Palette: DM8 overworld screens reference every bank, so borrow
 * the least-referenced one (non-blank tiles only). */
static const u8 sPanelSbCount[4] APPEND_RODATA = {1, 2, 2, 4};

static void PanelMarkSlots(u32 *slots, s32 first, s32 count) {
  s32 k;

  for (k = first; k < first + count; k++) {
    if (k >= 0 && k < 2048)
      slots[k >> 5] |= 1u << (k & 31);
  }
}

static void PanelPickResources(struct PanelState *st) {
  u32 slots[64];
  u32 palScore[16];
  s32 bg;
  s32 i;
  s32 runStart = 513; /* slot 512 (tile 0) stays the reserved blank */
  s32 runLen = 0;
  s32 bestStart = -1;
  s32 bestLen = 0;

  for (i = 0; i < 64; i++)
    slots[i] = 0;
  for (i = 0; i < 16; i++)
    palScore[i] = 0;
  for (bg = 1; bg <= 3; bg++) {
    u16 cnt;
    u16 *map;
    s32 cb;
    s32 sb;
    s32 n;
    s32 j;

    if (!(REG_DISPCNT & (DISPCNT_BG0_ON << bg)))
      continue;
    cnt = *(vu16 *)(0x04000008 + bg * 2);
    cb = (cnt >> 2) & 3;
    sb = (cnt >> 8) & 0x1F;
    map = (u16 *)(0x06000000 + sb * 0x800);
    if (bg >= 2 && ((REG_DISPCNT & 7) == 0)) {
      /* Visible behind the panel: count real (non-blank) tile
       * references per palette bank, but only for entries inside the
       * screen rect the panel covers (scroll-adjusted). Blank
       * entries do not render their bank, and banks referenced only
       * outside the panel rect cannot speckle the background behind
       * the glass — on DM8 screens every bank is referenced
       * somewhere, so borrow the least-visible one. */
      s32 size = (cnt >> 14) & 3;
      s32 mapW = (size >= 2) ? 64 : 32;
      s32 mapH = (size == 1 || size == 3) ? 64 : 32;
      s32 stx = (*(vu16 *)(0x04000010 + (bg - 2) * 4)) >> 3;
      s32 sty = (*(vu16 *)(0x04000012 + (bg - 2) * 4)) >> 3;
      s32 blk;

      for (blk = 0; blk < sPanelSbCount[size]; blk++) {
        s32 ox = (size == 2)  ? blk * 32
                 : (size == 3) ? (blk & 1) * 32
                               : 0;
        s32 oy = (size == 1)  ? blk * 32
                 : (size == 3) ? (blk >> 1) * 32
                               : 0;
        u16 *blkMap = map + blk * 1024;

        for (j = 0; j < 1024; j++) {
          s32 col = ox + (j & 31);
          s32 row = oy + (j >> 5);
          s32 dx = (col - stx) % mapW;
          s32 dy = (row - sty) % mapH;

          if (dx < 0)
            dx += mapW;
          if (dy < 0)
            dy += mapH;
          if (dx < 30 && dy < 20 && (blkMap[j] & 0x3FF) != 0) {
            /* References outside the panel rect (the 1-tile border)
             * render unblended at full brightness, so weight them
             * x256 against references behind the glass: prefer a
             * bank with no outside references at all. */
            u32 weight = (dx == 0 || dx >= 29 || dy == 0 || dy >= 19) ? 256 : 1;

            if ((cnt >> 7) & 1) {
              /* 8bpp layer (BG2): the palette is the full 256 colors;
               * a bank is a 16-color slice of it. Count actual pixel
               * usage in that slice across this tile's pixels. */
              const u8 *tile = (const u8 *)(0x06000000 + cb * 0x4000 +
                                            (blkMap[j] & 0x3FF) * 64);
              s32 px;

              for (px = 0; px < 64; px++) {
                u8 bank = (u8)(tile[px] >> 4);

                if (bank != 0)
                  palScore[bank] += weight;
              }
            } else {
              palScore[blkMap[j] >> 12] += 32 * weight;
            }
          }
        }
      }
    }
    n = sPanelSbCount[(cnt >> 14) & 3] * 1024;
    PanelMarkSlots(slots, sb * 64, sPanelSbCount[(cnt >> 14) & 3] * 64);
    for (j = 0; j < n; j++) {
      s32 t = map[j] & 0x3FF;

      if ((cnt >> 7) & 1)
        PanelMarkSlots(slots, cb * 512 + t * 2, 2);
      else
        PanelMarkSlots(slots, cb * 512 + t, 1);
    }
  }
  /* Longest free run of slots inside charblock 1 (slots 512..1023);
   * panel tile index B (4bpp) occupies slot 512+B. */
  for (i = 513; i <= 1024; i++) {
    s32 usedSlot = (i == 1024) || (slots[i >> 5] & (1u << (i & 31)));

    if (usedSlot) {
      if (runLen > bestLen) {
        bestLen = runLen;
        bestStart = runStart;
      }
      runStart = i + 1;
      runLen = 0;
    } else {
      runLen++;
    }
  }
  if (bestLen >= 128) {
    st->saveTileBase = (u16)(bestStart - 512);
    st->saveTileCap = (u16)bestLen;
  } else {
    st->saveTileBase = 256;
    st->saveTileCap = 254;
  }
  /* Least-used bank by weighted visible references (highest on
   * ties); bank 0 excluded. */
  {
    u32 bestScore = 0xFFFFFFFFu;

    st->palBank = 15;
    for (i = 15; i >= 1; i--) {
      if (palScore[i] < bestScore) {
        bestScore = palScore[i];
        st->palBank = (u8)i;
      }
    }
  }
}

/* Save the overworld OBJ tile subset exactly as the legacy load does
 * (DebugMenuLoadCursorObjTiles in debug_menu.c), but without
 * zeroing/clobbering it: the panel shows no OBJ cursor, and sprites
 * stay intact behind the glass. The exit path in DebugMenuMain
 * restores from this save buffer, so it must hold the overworld
 * tiles from panel-open time. */
#define PANEL_OBJ_SAVE_SIZE 0x2000
#define PANEL_OBJ_SAVE_ADDR ((void *)0x06010000)
#define PANEL_OBJ_SAVE_BUF (gBgVram.cbb5)

static void PanelLoadGraphics(void) {
  struct PanelState *st = PanelSt();
  u8 i;

  if (st->palBank == 0) {
    /* First load of the session: the display regs are the
     * overworld's. Later reloads (after a viewer) see the legacy
     * menu's regs with BG2/BG3 already dropped, so only capture
     * here. PanelCloseBurst restores exactly these in VBlank. */
    st->savedDispcnt = REG_DISPCNT;
    st->savedBg0Cnt = REG_BG0CNT;
    st->savedBldCnt = REG_BLDCNT;
    st->savedBldAlpha = REG_BLDALPHA;
    st->savedBldY = REG_BLDY;
    st->savedWinIn = REG_WININ;
    st->savedWinOut = REG_WINOUT;
    PanelPickResources(st);
  }
  st->published = 0;
  for (i = 0; i < 16; i++)
    st->savedPal[i] = gPaletteBuffer[st->palBank * 16 + i];

  CpuFastCopy(PANEL_OBJ_SAVE_ADDR, PANEL_OBJ_SAVE_BUF, PANEL_OBJ_SAVE_SIZE);
  /* Nothing here touches VRAM or BG staging: the fills, copies,
   * palette write and register switch all happen in PanelBurst
   * inside VBlank. Writing them here, mid-frame, recoloured/
   * corrupted the overworld background (and vanilla VBlank would
   * have re-uploaded the blanked staging) for the frames between
   * open and first publish. The palette shadow is left untouched
   * too, so the burst's direct VRAM palette write is the only
   * change, and a viewer opening next (LoadPalettes from the
   * shadow) restores the borrowed bank. */

  SetVBlankCallback(DebugMenuPanelVBlank);
  /* OAM is left alone (sprites stay visible behind the glass: OBJ is
   * enabled in WIN0), except slot 0: after a viewer visit it holds
   * the legacy cursor eye at the corner. Hide just that slot in the
   * shadow; the overworld rebuilds OAM after the menu closes. */
  ((u32 *)&gOamBuffer[0])[0] = 160;
  ((u32 *)&gOamBuffer[0])[1] = 0;
  st->dirty = 1;
}

static void PanelRestorePalette(void) {
  struct PanelState *st = PanelSt();
  u8 i;

  for (i = 0; i < 16; i++)
    gPaletteBuffer[st->palBank * 16 + i] = st->savedPal[i];
  /* No LoadPalettes here: PanelCloseBurst already wrote the restored
   * colors to VRAM palette RAM inside VBlank together with the
   * register restore. The menu-exit teardown that follows uploads
   * this same shadow again — identical values, no visible flash. */
}

/* Atomic close: restore the borrowed palette bank (VRAM directly)
 * and every captured overworld register inside one VBlank window,
 * so the next displayed frame is the clean overworld. Restoring
 * the palette mid-frame (the old PanelRestorePalette LoadPalettes)
 * flashed the panel tiles in overworld colors for a frame — the
 * orange flash — because the panel map was still on screen. */
static void PanelCloseBurst(void) {
  struct PanelState *st = PanelSt();
  vu16 *pal;
  u8 i;

  if (st->palBank == 0)
    return;
  PanelWaitVBlankSpin();
  pal = (vu16 *)(((u8 *)0x05000000) + st->palBank * 32);
  for (i = 0; i < 16; i++)
    pal[i] = st->savedPal[i];
  REG_BG0CNT = st->savedBg0Cnt;
  REG_BLDCNT = st->savedBldCnt;
  REG_BLDALPHA = st->savedBldAlpha;
  REG_BLDY = st->savedBldY;
  REG_WININ = st->savedWinIn;
  REG_WINOUT = st->savedWinOut;
  REG_DISPCNT = st->savedDispcnt;
  SetVBlankCallback(DebugMenuVBlankNoWin);
}

/* ---- Viewer dispatch (legacy root order) ---- */
static void PanelRunViewer(u8 item) {
  switch (item) {
  case ITEM_MUSIC:
    DebugMusicViewer();
    break;
  case ITEM_PORTRAIT:
    DebugPortraitViewer();
    break;
  case ITEM_SPRITE:
    DebugSpriteViewer();
    break;
  case ITEM_REACTION:
    DebugReactionViewer();
    break;
  case ITEM_GRAPHIC:
    DebugGraphicViewer();
    break;
  case ITEM_VOICE:
    DebugVoiceViewer();
    break;
  case ITEM_MATCH_SETTER:
    DebugMatchSetterViewer();
    break;
  case ITEM_MAP:
    DebugMapViewer();
    break;
  case ITEM_SCENE:
    DebugSceneViewer();
    break;
  case ITEM_AI_MODE:
    DebugAiModeViewer();
    break;
  case ITEM_RULESET:
    DebugRulesetViewer();
    break;
  case ITEM_DECK_PRESET:
    DebugDeckPresetViewer();
    break;
  case ITEM_RUNTIME_CONFIG:
    DebugRuntimeConfigViewer();
    break;
  case ITEM_TIMED_DUEL:
    DebugTimedDuelViewer();
    break;
  case ITEM_MECHANICS:
    DebugMechanicsViewer();
    break;
  case ITEM_CURSOR:
    DebugCursorViewer();
    break;
  default:
    break;
  }
}

static void PanelMove(struct PanelState *st, s32 delta) {
  u8 count = sScreenCounts[st->screen];
  u8 *cursor = &st->cursor[st->screen];

  if (delta > 0)
    *cursor = (u8)((*cursor + 1) % count);
  else
    *cursor = (u8)((*cursor + count - 1) % count);
  st->dirty = 1;
}

static void PanelPage(struct PanelState *st, s32 delta) {
  u8 count = sScreenCounts[st->screen];
  u8 *cursor = &st->cursor[st->screen];
  s32 next;

  if (delta > 0) {
    next = *cursor + LIST_ROWS;
    if (next >= count)
      next = count - 1;
  } else {
    next = *cursor >= LIST_ROWS ? *cursor - LIST_ROWS : 0;
  }
  if (next != *cursor) {
    *cursor = (u8)next;
    st->dirty = 1;
  }
}

/* Root loop replacing DebugMenuRoot. Returns when the menu closes
 * (B on the root screen) or when Save Anywhere is chosen
 * (gDebugMenuPendingSaveAnywhere set, as the old root did). */
void DebugMenuPanelMain(void) {
  struct PanelState *st = PanelSt();
  u8 i;

  st->screen = SCR_ROOT;
  for (i = 0; i < SCR_COUNT; i++)
    st->cursor[i] = 0;
  st->appliedMask = 0;
  st->palBank = 0; /* force a fresh resource pick for this session */

  PanelLoadGraphics();
  DebugMenuLatchButtons();
  while (1) {
    u16 buttons = DebugMenuButtons();
    const MenuRow *row;

    if (buttons & DPAD_UP) {
      PlayMusic(SFX_MOVE_CURSOR);
      PanelMove(st, -1);
    }
    if (buttons & DPAD_DOWN) {
      PlayMusic(SFX_MOVE_CURSOR);
      PanelMove(st, 1);
    }
    if (buttons & L_BUTTON) {
      PlayMusic(SFX_MOVE_CURSOR);
      PanelPage(st, -1);
    }
    if (buttons & R_BUTTON) {
      PlayMusic(SFX_MOVE_CURSOR);
      PanelPage(st, 1);
    }

    row = RowAt(st->screen, st->cursor[st->screen]);
    if (buttons & A_BUTTON) {
      PlayMusic(SFX_SELECT);
      DebugMenuWaitRelease(A_BUTTON);
      DebugMenuLatchButtons();
      if (row->type == ROW_OPEN) {
        st->screen = row->arg;
        st->dirty = 1;
      } else if (row->arg == ITEM_SAVE_ANYWHERE) {
        gDebugMenuPendingSaveAnywhere = TRUE;
        break;
      } else {
        /* Tear down to the legacy sidebar viewers, then reload the panel.
         * The legacy viewers write text glyph tiles into VRAM/staging
         * cbb1 tiles 200+, which the overworld BG2 layer shares: after
         * returning, reload the overworld BG graphics from ROM (the
         * same restore the menu-close path uses) before republishing,
         * or those tiles show glyph fragments behind the glass. */
        st->appliedMask |= (1u << row->arg);
        DebugMenuLoadGraphics();
        PanelRunViewer(row->arg);
        OverworldRestoreAfterDebugMenu();
        PanelLoadGraphics();
        st->dirty = 1;
        DebugMenuLatchButtons();
      }
    }
    if (buttons & B_BUTTON) {
      if (st->screen != SCR_ROOT) {
        PlayMusic(SFX_CANCEL);
        st->screen = SCR_ROOT;
        st->dirty = 1;
      } else {
        break;
      }
    }

    if (st->dirty) {
      u32 uniq = PanelRender();

      PanelBurst(uniq);
      st->dirty = 0;
    }
    /* Re-register every iteration, like the legacy viewers'
     * DebugMenuWaitVBlank: the registered callback is one-shot
     * (vanilla VBlank work resets the pointer to the default after
     * running it), and the A-press path's DebugMenuWaitRelease
     * leaves the legacy callback registered. Without this the
     * legacy regs (HOFS -8, windows/blend off) take over after the
     * first group/viewer transition. */
    SetVBlankCallback(DebugMenuPanelVBlank);
    WaitForVBlank();
  }
  PanelCloseBurst();
  PanelRestorePalette();
}
