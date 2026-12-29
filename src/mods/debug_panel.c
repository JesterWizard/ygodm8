/* The debug menu's glass panel, from the old mods' debug_menu_panel.c. */
#include "global.h"
#include "mods.h"
#include "debug_panel.h"
#include "duel.h"
#include "gfx_reg_buffers.h"

#if MOD_DEBUG_MENU

/* The panel in tiles. */
#define COLS  28
#define ROWS  18
#define TILES (COLS * ROWS)
#define TILE_X 1
#define TILE_Y 1
#define WIDTH  (COLS * 8)
#define HEIGHT (ROWS * 8)

/* The list, in the panel's pixels. The lines beside it are opaque. */
#define LIST_Y       24
#define ROW_HEIGHT   11
#define LIST_END     (LIST_Y + PANEL_LIST_ROWS * ROW_HEIGHT)
#define HEADER_LINE  20
#define FOOTER_LINE  113
#define DESC_Y       116
#define HINT_Y       130
#define TITLE_Y      7
#define LABEL_X      14
#define BAR_RIGHT    214
#define BAR_RIGHT_BY_PICTURE 142
#define SCROLL_X     218

/* The glass, on the screen. */
#define GLASS_LEFT   (TILE_X * 8)
#define GLASS_RIGHT  (GLASS_LEFT + WIDTH)
#define GLASS_TOP    (TILE_Y * 8 + HEADER_LINE + 1)
#define GLASS_BOTTOM (TILE_Y * 8 + FOOTER_LINE)

#define SCREEN_BLOCK    29 /* BG0's map on the overworld */
#define HALF_TILES      1024 /* 4bpp tiles one BG can reach */
#define PALETTE_COLORS  16
#define PICTURE_PALETTE (256 + 12 * 16)
#define PICTURE_COLORS  64

/* Icons in the font. */
#define ICON_DISC     1
#define ICON_A        2
#define ICON_B        3
#define ICON_CHEVRON  4
#define ICON_CURSOR   5
#define ICON_L        9
#define ICON_R        10

enum {
  COLOR_CLEAR,
  COLOR_TEXT,
  COLOR_SHADOW,
  COLOR_DIM,
  COLOR_ACCENT,
  COLOR_ON,
  COLOR_OFF,
  COLOR_BORDER,
  COLOR_RULE,
  COLOR_HEAD_TOP,
  COLOR_HEAD,
  COLOR_BAR_TOP,
  COLOR_BAR,
  COLOR_GLOW,
  COLOR_UNUSED,
  COLOR_BODY
};

struct Glyph {
  u32 rows[9]; /* 0xF for each lit pixel, the first in the low nibble */
  u8 width;
};

struct Tile {
  u32 rows[8];
};

struct DebugPanel {
  struct Tile canvas[TILES];
  u32 hashes[TILES];
  u8 repeats[TILES];    /* this cell looks like the one before it */
  u16 cells[TILES];     /* which tile of the drawing each cell shows */
  u16 unique[TILES];    /* the first cell with each tile */
  u16 slots[TILES + 1]; /* free tile numbers; the first is left blank */
  u16 slotCount;
  u16 uniqueCount;
  u16 slotsUsed;        /* the most there have been since opening */
  u8 charBase;          /* 0 or 2 */
  /* what the next vertical blank has to do */
  u8 opening;
  u8 closing;
  u8 changed;
  u8 pictureChanged;
  /* the overworld's registers */
  u16 dispCnt;
  u16 bg0Cnt;
  u16 bg0HOfs;
  u16 bg0VOfs;
  u16 bldCnt;
  u16 bldAlpha;
  u16 winIn;
  struct PanelView shown;
};

/* One row of the panel's tiles. */
struct Strip {
  struct Tile *tiles;
  s32 y;
};

extern struct DebugPanel gDebugPanel;
extern struct OamData gOamBuffer[];

typedef char PanelFitsItsMemory[sizeof(struct DebugPanel) <= 0x5800 ? 1 : -1];

void LoadBgOffsets(void);
void LoadOam(void);
void SetVBlankCallback(void (*)(void));
void WaitForVBlank(void);

#include "debug_panel_font.inc"

#define RGB(r, g, b) ((r) | (g) << 5 | (b) << 10)

static const u16 sPalette[PALETTE_COLORS] = {
  RGB(0, 0, 0),    RGB(31, 31, 31), RGB(0, 1, 4),   RGB(17, 20, 25),
  RGB(10, 26, 31), RGB(11, 27, 29), RGB(7, 9, 13),  RGB(12, 20, 30),
  RGB(5, 9, 17),   RGB(13, 21, 31), RGB(4, 8, 18),  RGB(9, 17, 29),
  RGB(5, 11, 22),  RGB(17, 27, 31), RGB(10, 12, 16), RGB(1, 2, 7),
};

/* ---- Drawing ---- */

static bool32 Touches(const struct Strip *strip, s32 top, s32 bottom) {
  return bottom >= strip->y && top < strip->y + 8;
}

static void DrawSpan(const struct Strip *strip, s32 y, u32 left, u32 right, u32 color) {
  u32 fill = color * 0x11111111;
  u32 leftMask;
  u32 rightMask;
  struct Tile *tile;
  struct Tile *last;

  if (y < strip->y || y >= strip->y + 8)
    return;
  y -= strip->y;
  leftMask = 0xFFFFFFFF << (left % 8 * 4);
  rightMask = 0xFFFFFFFF >> ((7 - right % 8) * 4);
  tile = &strip->tiles[left / 8];
  last = &strip->tiles[right / 8];
  if (tile == last)
    leftMask &= rightMask;
  tile->rows[y] = (tile->rows[y] & ~leftMask) | (fill & leftMask);
  if (tile == last)
    return;
  while (++tile != last)
    tile->rows[y] = fill;
  tile->rows[y] = (tile->rows[y] & ~rightMask) | (fill & rightMask);
}

static void DrawRect(const struct Strip *strip, s32 left, s32 top, s32 right, s32 bottom, u32 color) {
  s32 y;

  if (top < strip->y)
    top = strip->y;
  if (bottom > strip->y + 7)
    bottom = strip->y + 7;
  for (y = top; y <= bottom; y++)
    DrawSpan(strip, y, left, right, color);
}

static s32 TextWidth(const char *text) {
  s32 width = 0;

  for (; *text != '\0'; text++)
    width += sFont[*text & 0x7F].width + 1;
  return width;
}

/* Returns where the next character would go. */
static s32 DrawPlainText(const struct Strip *strip, u32 x, s32 y, const char *text, u32 color) {
  u32 fill = color * 0x11111111;
  s32 first = strip->y - y;
  s32 last = strip->y + 8 - y;
  s32 row;

  if (first < 0)
    first = 0;
  if (last > 9)
    last = 9;
  for (; *text != '\0'; text++) {
    const struct Glyph *glyph = &sFont[*text & 0x7F];
    struct Tile *tile = &strip->tiles[x / 8];
    u32 shift = x % 8 * 4;
    u32 *pixels;

    if (x + glyph->width > WIDTH)
      break;
    pixels = &tile->rows[y + first - strip->y];
    for (row = first; row < last; row++, pixels++) {
      u32 mask = glyph->rows[row];

      if (mask == 0)
        continue;
      pixels[0] = (pixels[0] & ~(mask << shift)) | (fill & (mask << shift));
      if (shift != 0 && (mask >>= 32 - shift) != 0)
        pixels[8] = (pixels[8] & ~mask) | (fill & mask);
    }
    x += glyph->width + 1;
  }
  return x;
}

static s32 DrawText(const struct Strip *strip, s32 x, s32 y, const char *text, u32 color) {
  if (!Touches(strip, y, y + 9))
    return x + TextWidth(text);
  return DrawPlainText(strip, x, y, text, color);
}

static void DrawShadowedText(const struct Strip *strip, s32 x, s32 y, const char *text, u32 color) {
  DrawText(strip, x + 1, y + 1, text, COLOR_SHADOW);
  DrawText(strip, x, y, text, color);
}

static void DrawIcon(const struct Strip *strip, s32 x, s32 y, u32 icon, u32 color) {
  char text[2];

  text[0] = icon;
  text[1] = '\0';
  DrawText(strip, x, y, text, color);
}

static s32 DrawButton(const struct Strip *strip, s32 x, u32 letter, const char *label) {
  DrawIcon(strip, x, HINT_Y, ICON_DISC, COLOR_ACCENT);
  DrawIcon(strip, x + 2, HINT_Y + 1, letter, COLOR_BODY);
  return DrawText(strip, x + 10, HINT_Y, label, COLOR_DIM) + 8;
}

static void DrawTick(const struct Strip *strip, s32 x, s32 y) {
  static const u8 sTops[] = {2, 3, 4, 3, 2, 1, 0};
  u32 i;

  for (i = 0; i < ARRAY_COUNT(sTops); i++)
    DrawRect(strip, x + i, y + sTops[i], x + i, y + sTops[i] + 1, COLOR_ON);
}

static char *WriteNumber(char *text, u32 number) {
  if (number >= 10)
    text = WriteNumber(text, number / 10);
  *text++ = '0' + number % 10;
  return text;
}

static void DrawHeader(const struct Strip *strip, const struct PanelView *view) {
  char place[16];
  char *end;

  if (strip->y > HEADER_LINE)
    return;
  DrawRect(strip, 1, 1, WIDTH - 2, 2, COLOR_HEAD_TOP);
  DrawRect(strip, 1, 3, WIDTH - 2, HEADER_LINE - 1, COLOR_HEAD);
  DrawSpan(strip, HEADER_LINE, 1, WIDTH - 2, COLOR_BORDER);
  DrawText(strip, 8, TITLE_Y, view->title, COLOR_TEXT);
  end = WriteNumber(place, view->index + 1);
  *end++ = ' ';
  *end++ = '/';
  *end++ = ' ';
  end = WriteNumber(end, view->count);
  *end = '\0';
  DrawText(strip, WIDTH - 7 - TextWidth(place), TITLE_Y, place, COLOR_DIM);
}

static void DrawListRow(const struct Strip *strip, const struct PanelView *view, u32 row) {
  s32 right = view->picture ? BAR_RIGHT_BY_PICTURE : BAR_RIGHT;
  s32 y = LIST_Y + row * ROW_HEIGHT;
  u32 color = row == view->row ? COLOR_TEXT : COLOR_DIM;

  if (view->labels[row] == NULL || !Touches(strip, y, y + ROW_HEIGHT - 1))
    return;
  if (row == view->row) {
    DrawSpan(strip, y, 3, right, COLOR_BAR_TOP);
    DrawRect(strip, 3, y + 1, right, y + 9, COLOR_BAR);
    DrawIcon(strip, 5, y + 1, ICON_CURSOR, COLOR_TEXT);
  }
  DrawShadowedText(strip, LABEL_X, y + 1, view->labels[row], color);
  right -= 6;
  if (view->chevrons & (1 << row)) {
    DrawIcon(strip, right - 3, y + 1, ICON_CHEVRON, color);
    right -= 11;
  }
  if (view->ticks & (1 << row)) {
    DrawTick(strip, right - 6, y + 2);
    right -= 11;
  }
  if (view->values[row] != NULL)
    DrawShadowedText(strip, right + 2 - TextWidth(view->values[row]), y + 1, view->values[row],
                     view->lit & (1 << row) ? COLOR_ACCENT : color);
}

static void DrawScrollBar(const struct Strip *strip, const struct PanelView *view) {
  u32 height = LIST_END - LIST_Y;
  u32 top = view->index - view->row;
  u32 thumb;
  u32 y;

  if (view->count <= PANEL_LIST_ROWS)
    return;
  thumb = height * PANEL_LIST_ROWS / view->count;
  if (thumb < 6)
    thumb = 6;
  y = LIST_Y + (height - thumb) * top / (view->count - PANEL_LIST_ROWS);
  DrawRect(strip, SCROLL_X, LIST_Y, SCROLL_X + 1, LIST_END - 1, COLOR_RULE);
  DrawRect(strip, SCROLL_X, y, SCROLL_X + 1, y + thumb - 1, COLOR_ACCENT);
}

static void DrawFooter(const struct Strip *strip, const struct PanelView *view) {
  s32 x = 8;

  if (strip->y + 7 < FOOTER_LINE)
    return;
  DrawSpan(strip, FOOTER_LINE, 1, WIDTH - 2, COLOR_RULE);
  DrawText(strip, 8, DESC_Y, view->desc, COLOR_DIM);
  if (view->hintA != NULL)
    x = DrawButton(strip, x, ICON_A, view->hintA);
  x = DrawButton(strip, x, ICON_B, view->hintB);
  if (view->count > PANEL_LIST_ROWS) {
    x = DrawButton(strip, x, ICON_L, "") - 6;
    DrawButton(strip, x, ICON_R, "Page");
  }
}

static void DrawStrip(const struct Strip *strip, const struct PanelView *view) {
  u32 row;

  DrawRect(strip, 0, 0, WIDTH - 1, HEIGHT - 1, COLOR_BODY);
  DrawHeader(strip, view);
  for (row = 0; row < PANEL_LIST_ROWS; row++)
    DrawListRow(strip, view, row);
  DrawScrollBar(strip, view);
  DrawFooter(strip, view);
  DrawSpan(strip, 0, 0, WIDTH - 1, COLOR_BORDER);
  DrawSpan(strip, HEIGHT - 1, 0, WIDTH - 1, COLOR_BORDER);
  DrawRect(strip, 0, 0, 0, HEIGHT - 1, COLOR_BORDER);
  DrawRect(strip, WIDTH - 1, 0, WIDTH - 1, HEIGHT - 1, COLOR_BORDER);
}

static u32 StripsBetween(s32 top, s32 bottom) {
  u32 strips = 0;

  for (top /= 8; top <= bottom / 8; top++)
    strips |= 1 << top;
  return strips;
}

/* The strips where two views differ. */
static u32 ChangedStrips(const struct PanelView *old, const struct PanelView *new) {
  u32 strips = 0;
  u32 row;

  if (old->title != new->title || old->count != new->count || old->picture != new->picture)
    return (1 << ROWS) - 1;
  if (old->index != new->index)
    strips |= StripsBetween(TITLE_Y, TITLE_Y + 8);
  if (old->desc != new->desc)
    strips |= StripsBetween(DESC_Y, DESC_Y + 8);
  if (old->hintA != new->hintA || old->hintB != new->hintB)
    strips |= StripsBetween(HINT_Y, HINT_Y + 8);
  if (old->index - old->row != new->index - new->row)
    return strips | StripsBetween(LIST_Y, LIST_END - 1);
  for (row = 0; row < PANEL_LIST_ROWS; row++) {
    u32 bit = 1 << row;

    if (old->labels[row] != new->labels[row] || old->values[row] != new->values[row]
        || (old->lit & bit) != (new->lit & bit) || (old->ticks & bit) != (new->ticks & bit)
        || (row == old->row) != (row == new->row))
      strips |= StripsBetween(LIST_Y + row * ROW_HEIGHT, LIST_Y + (row + 1) * ROW_HEIGHT - 1);
  }
  return strips;
}

/* ---- Tiles ---- */

static bool32 SameTile(const struct Tile *a, const struct Tile *b) {
  return a->rows[0] == b->rows[0] && a->rows[1] == b->rows[1] && a->rows[2] == b->rows[2]
         && a->rows[3] == b->rows[3] && a->rows[4] == b->rows[4] && a->rows[5] == b->rows[5]
         && a->rows[6] == b->rows[6] && a->rows[7] == b->rows[7];
}

static u32 HashTile(const struct Tile *tile) {
  u32 hash = tile->rows[0];

  hash = hash * 31 + tile->rows[1];
  hash = hash * 31 + tile->rows[2];
  hash = hash * 31 + tile->rows[3];
  hash = hash * 31 + tile->rows[4];
  hash = hash * 31 + tile->rows[5];
  hash = hash * 31 + tile->rows[6];
  hash = hash * 31 + tile->rows[7];
  return hash ^ hash >> 11 ^ hash >> 22;
}

/* Finds the cells that look the same, so that they can share a tile. */
static void FindUniqueTiles(void) {
  struct DebugPanel *panel = &gDebugPanel;
  u16 table[512]; /* one more than the tile's number, or 0 */
  u32 count = 0;
  u32 cell;

  CpuFill16(0, table, sizeof(table));
  for (cell = 0; cell < TILES; cell++) {
    u32 hash;
    u32 slot;

    if (panel->repeats[cell]) {
      panel->cells[cell] = panel->cells[cell - 1];
      continue;
    }
    hash = panel->hashes[cell];
    slot = hash % ARRAY_COUNT(table);
    while (table[slot] != 0) {
      u32 other = panel->unique[table[slot] - 1];

      if (panel->hashes[other] == hash && SameTile(&panel->canvas[cell], &panel->canvas[other]))
        break;
      slot = (slot + 1) % ARRAY_COUNT(table);
    }
    if (table[slot] == 0) {
      /* Without room the cell repeats the panel's plain colour. */
      if (count + 1 >= panel->slotCount) {
        panel->cells[cell] = panel->cells[COLS * 3 + 1];
        continue;
      }
      panel->unique[count++] = cell;
      table[slot] = count;
    }
    panel->cells[cell] = table[slot] - 1;
  }
  panel->uniqueCount = count;
  if (count > panel->slotsUsed)
    panel->slotsUsed = count;
}

static void MarkTiles(u32 *used, u32 first, u32 count) {
  for (; count != 0; first++, count--)
    if (first < HALF_TILES * 2)
      used[first / 32] |= 1 << (first % 32);
}

/* Is any of this 8x8 block of the screen in view beside the panel's opaque parts? */
static bool32 IsBlockInView(s32 x, s32 y) {
  if (x <= -8 || x >= 240 || y <= -8 || y >= 160)
    return FALSE;
  if (x < GLASS_LEFT || x + 8 > GLASS_RIGHT)
    return TRUE;
  if (y < TILE_Y * 8 || y + 8 > TILE_Y * 8 + HEIGHT)
    return TRUE;
  return y + 8 > GLASS_TOP && y < GLASS_BOTTOM;
}

static void MarkBackground(u32 *used, u32 control, s32 hOfs, s32 vOfs) {
  u32 base = control >> 2 & 3;
  u32 block = control >> 8 & 31;
  const u16 *map = (const u16 *)BG_SCREEN_ADDR(block);
  bool32 is256Color = control & BGCNT_256COLOR;
  s32 row;
  s32 col;

  MarkTiles(used, block * 64, 64);
  for (row = 0; row < 32; row++)
    for (col = 0; col < 32; col++) {
      s32 x = ((col * 8 - hOfs + 8) & 0xFF) - 8;
      s32 y = ((row * 8 - vOfs + 8) & 0xFF) - 8;
      u32 tile = map[row * 32 + col] & 0x3FF;

      if (!IsBlockInView(x, y))
        continue;
      if (is256Color)
        MarkTiles(used, base * 512 + tile * 2, 2);
      else
        MarkTiles(used, base * 512 + tile, 1);
    }
}

/* Lists the tiles that the overworld isn't showing, in whichever half of video
 * memory has more. BG0 itself, the empty text box, makes way for the panel. */
static void FindFreeTiles(void) {
  struct DebugPanel *panel = &gDebugPanel;
  u32 used[HALF_TILES * 2 / 32];
  u32 count[2];
  u32 half;
  u32 i;

  CpuFill16(0, used, sizeof(used));
  MarkTiles(used, SCREEN_BLOCK * 64, 64);
  if (panel->dispCnt & DISPCNT_BG1_ON)
    MarkBackground(used, REG_BG1CNT, gBG1HOFS, gBG1VOFS);
  if (panel->dispCnt & DISPCNT_BG2_ON)
    MarkBackground(used, REG_BG2CNT, gBG2HOFS, gBG2VOFS);
  if (panel->dispCnt & DISPCNT_BG3_ON)
    MarkBackground(used, REG_BG3CNT, gBG3HOFS, gBG3VOFS);

  count[0] = count[1] = 0;
  for (i = 0; i < HALF_TILES * 2; i++)
    if (!(used[i / 32] & 1 << (i % 32)))
      count[i / HALF_TILES]++;
  half = count[1] >= count[0];
  panel->charBase = half * 2;
  panel->slotCount = 0;
  for (i = 0; i < HALF_TILES && panel->slotCount < ARRAY_COUNT(panel->slots); i++) {
    u32 tile = half * HALF_TILES + i;

    if (!(used[tile / 32] & 1 << (tile % 32)))
      panel->slots[panel->slotCount++] = i;
  }
}

/* ---- The screen, all of it changed as the vertical blank starts ---- */

static void CopyTile(struct Tile *dest, const struct Tile *src) {
  dest->rows[0] = src->rows[0];
  dest->rows[1] = src->rows[1];
  dest->rows[2] = src->rows[2];
  dest->rows[3] = src->rows[3];
  dest->rows[4] = src->rows[4];
  dest->rows[5] = src->rows[5];
  dest->rows[6] = src->rows[6];
  dest->rows[7] = src->rows[7];
}

static void LoadPanelTiles(void) {
  struct DebugPanel *panel = &gDebugPanel;
  struct Tile *vram = (struct Tile *)BG_CHAR_ADDR(panel->charBase);
  const u16 *cell = panel->cells;
  u32 i;
  u32 row;

  for (i = 0; i < panel->uniqueCount; i++)
    CopyTile(&vram[panel->slots[i + 1]], &panel->canvas[panel->unique[i]]);
  for (row = 0; row < ROWS; row++) {
    u16 *map = (u16 *)BG_SCREEN_ADDR(SCREEN_BLOCK) + (TILE_Y + row) * 32 + TILE_X;

    for (i = 0; i < COLS; i++)
      *map++ = panel->slots[*cell++ + 1];
  }
}

static void LoadPicture(void) {
  CpuFastCopy(gBgVram.cbb4 + PANEL_PICTURE_OFFSET, (u8 *)OBJ_VRAM0 + PANEL_PICTURE_OFFSET,
              PANEL_PICTURE_BYTES);
  CpuCopy16(gPaletteBuffer + PICTURE_PALETTE, (u16 *)PLTT + PICTURE_PALETTE, PICTURE_COLORS * 2);
}

static void ShowPanelScreen(void) {
  struct DebugPanel *panel = &gDebugPanel;

  CpuFill32(0, (struct Tile *)BG_CHAR_ADDR(panel->charBase) + panel->slots[0], 32);
  CpuCopy16(sPalette + 1, (u16 *)PLTT + 1, sizeof(sPalette) - 2);
  gBG0HOFS = 0;
  gBG0VOFS = 0;
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(panel->charBase) | BGCNT_16COLOR
               | BGCNT_SCREENBASE(SCREEN_BLOCK);
  /* The list is blended with what lies under it. Around it, inside the panel,
   * only the panel shows. */
  REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2
               | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_TGT2_BD;
  REG_BLDALPHA = BLDALPHA_BLEND(12, 4);
  REG_WIN0H = WIN_RANGE(GLASS_LEFT, GLASS_RIGHT);
  REG_WIN0V = WIN_RANGE(GLASS_TOP, GLASS_BOTTOM);
  REG_WIN1H = WIN_RANGE(GLASS_LEFT, GLASS_RIGHT);
  REG_WIN1V = WIN_RANGE(TILE_Y * 8, TILE_Y * 8 + HEIGHT);
  REG_WININ = WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR | WININ_WIN1_BG0;
  REG_DISPCNT = panel->dispCnt | DISPCNT_BG0_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

static void RestoreOverworld(void) {
  struct DebugPanel *panel = &gDebugPanel;
  const struct Tile *tiles = (const struct Tile *)&gBgVram + panel->charBase * 512;
  struct Tile *vram = (struct Tile *)BG_CHAR_ADDR(panel->charBase);
  u32 i;

  REG_DISPCNT = panel->dispCnt;
  REG_BG0CNT = panel->bg0Cnt;
  REG_BLDCNT = panel->bldCnt;
  REG_BLDALPHA = panel->bldAlpha;
  REG_WININ = panel->winIn;
  gBG0HOFS = panel->bg0HOfs;
  gBG0VOFS = panel->bg0VOfs;
  CpuCopy16(gPaletteBuffer, (void *)PLTT, sizeof(sPalette));
  CpuFastCopy(gBgVram.sbb1D, (void *)BG_SCREEN_ADDR(SCREEN_BLOCK), 0x800);
  for (i = 0; i <= panel->slotsUsed; i++)
    CopyTile(&vram[panel->slots[i]], &tiles[panel->slots[i]]);
}

static void ShowFrame(void) {
  struct DebugPanel *panel = &gDebugPanel;

  if (panel->closing) {
    RestoreOverworld();
  } else {
    if (panel->opening) {
      ShowPanelScreen();
      for (panel->opening = 0; panel->opening < 32; panel->opening++)
        CpuFill16(panel->slots[0], (u16 *)BG_SCREEN_ADDR(SCREEN_BLOCK) + panel->opening * 32, 64);
      panel->opening = FALSE;
    }
    if (panel->changed)
      LoadPanelTiles();
    if (panel->pictureChanged)
      LoadPicture();
    panel->changed = FALSE;
    panel->pictureChanged = FALSE;
  }
  LoadBgOffsets();
  LoadOam();
}

void WaitPanelFrame(void) {
  SetVBlankCallback(ShowFrame);
  WaitForVBlank();
}

void OpenPanel(void) {
  struct DebugPanel *panel = &gDebugPanel;

  panel->dispCnt = REG_DISPCNT;
  panel->bg0Cnt = REG_BG0CNT;
  panel->bg0HOfs = gBG0HOFS;
  panel->bg0VOfs = gBG0VOFS;
  panel->bldCnt = REG_BLDCNT;
  panel->bldAlpha = REG_BLDALPHA;
  panel->winIn = REG_WININ;
  FindFreeTiles();
  panel->slotsUsed = 0;
  panel->shown.title = NULL; /* so that all of it is drawn */
  panel->changed = FALSE;
  panel->pictureChanged = FALSE;
  panel->closing = FALSE;
  panel->opening = TRUE;
}

/* Draws in the stack's fast memory and keeps the result. */
static void RedrawStrip(u32 row, const struct PanelView *view) {
  struct DebugPanel *panel = &gDebugPanel;
  struct Tile tiles[COLS];
  struct Strip strip;
  u32 i;

  strip.tiles = tiles;
  strip.y = row * 8;
  DrawStrip(&strip, view);
  CpuFastCopy(tiles, &panel->canvas[row * COLS], sizeof(tiles));
  for (i = 0; i < COLS; i++) {
    u32 cell = row * COLS + i;

    panel->repeats[cell] = i != 0 && SameTile(&tiles[i], &tiles[i - 1]);
    panel->hashes[cell] = panel->repeats[cell] ? panel->hashes[cell - 1] : HashTile(&tiles[i]);
  }
}

void ShowPanel(const struct PanelView *view) {
  struct DebugPanel *panel = &gDebugPanel;
  u32 strips = ChangedStrips(&panel->shown, view);
  u32 i;

  for (i = 0; i < ROWS; i++)
    if (strips & (1 << i))
      RedrawStrip(i, view);
  if (strips != 0) {
    FindUniqueTiles();
    panel->changed = TRUE;
  }
  panel->shown = *view;
  WaitPanelFrame();
}

void PanelPictureChanged(void) {
  gDebugPanel.pictureChanged = TRUE;
}

void HidePanelPicture(void) {
  u32 i;

  for (i = 0; i < PANEL_PICTURE_OAM; i++)
    HideOamSprite(&gOamBuffer[i]);
}

void ClosePanel(void) {
  HidePanelPicture();
  gDebugPanel.closing = TRUE;
  WaitPanelFrame();
}

#endif
