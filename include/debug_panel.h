#ifndef GUARD_DEBUG_PANEL_H
#define GUARD_DEBUG_PANEL_H

/*
 * The debug menu's glass panel: a list with a header and a footer on BG0, over
 * the overworld, which shows through the list. It draws with its own font and
 * borrows only video memory that the overworld isn't showing, so closing it
 * leaves the overworld as it was.
 *
 * Fill in a PanelView, pass it to ShowPanel, and end every pass of the loop
 * with a call that waits: ShowPanel or WaitPanelFrame.
 */
#define PANEL_LIST_ROWS 8

struct PanelView {
  const char *title;
  const char *desc;    /* the line under the list */
  const char *hintA;   /* what A and B do; NULL leaves A out */
  const char *hintB;
  const char *labels[PANEL_LIST_ROWS]; /* NULL leaves the row empty */
  const char *values[PANEL_LIST_ROWS]; /* at the right; NULL for none */
  u8 lit;      /* bit n: row n's value is bright */
  u8 ticks;    /* bit n: row n has a tick */
  u8 chevrons; /* bit n: row n leads somewhere */
  u8 picture;  /* keep the right of the list free for a picture */
  u8 row;      /* the selected row */
  u16 index;   /* the selected entry in the whole list, and its length */
  u16 count;
};

/* A picture lies over the list: OBJ tiles PANEL_PICTURE_TILE on, 16 tiles wide
 * and 8 high in gBgVram.cbb4, which the overworld keeps for portraits. It may
 * use OAM entries below PANEL_PICTURE_OAM and OBJ palettes 12-15. */
#define PANEL_PICTURE_TILE   0x100
#define PANEL_PICTURE_OFFSET 0x2000
#define PANEL_PICTURE_BYTES  0x2000
#define PANEL_PICTURE_OAM    4
/* Its middle, on the screen. */
#define PANEL_PICTURE_X      190
#define PANEL_PICTURE_Y      75

void OpenPanel(void);
void ShowPanel(const struct PanelView *view);
void WaitPanelFrame(void);
/* The picture's tiles or palettes have changed; the next frame loads them. */
void PanelPictureChanged(void);
void HidePanelPicture(void);
void ClosePanel(void);

#endif
