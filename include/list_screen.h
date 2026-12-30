#ifndef GUARD_LIST_SCREEN_H
#define GUARD_LIST_SCREEN_H

/*
 * A scrolling list on the start menu's background: rows of names, an eye beside
 * the selected one and room on the right for a picture of it.
 *
 * Draw into the buffers with the calls below and end every pass of the loop
 * with ShowListFrame, which puts all of it on the screen at once. Nothing else
 * may write to video memory while the list is up.
 */
#define LIST_ROWS  7
#define LIST_CHARS 24 /* the widest a row can be */

/* The picture's OBJ tiles, rows 12-19 of the 2D sheet, in gBgVram.cbb4. */
#define LIST_PICTURE_OFFSET 0x3000
#define LIST_PICTURE_BYTES  0x2000

/* Loads the screen with the display off; the first ShowListFrame turns it on.
 * Call DrawListRows in between. */
void OpenListScreen(void);
/* A NULL name leaves its row empty. Bit n of goldRows paints row n gold. A row
 * shows this many characters of its name; a longer one slides along while it is
 * selected. The names must stay where they are. */
void DrawListRows(const u8 *const names[LIST_ROWS], u32 goldRows, u32 chars);
/* The picture's tiles, or any palette, have changed. */
void ListPictureChanged(void);
/* Puts the eye on a row and waits for the next frame. */
void ShowListFrame(u32 row);
/* Restores the eye's colours after a picture's palettes are loaded over OBJ. */
void LoadListCursorPalette(void);
/* Waits for the button to be let go. Close blanks the screen as well. */
void WaitForListRelease(u16 button);
void CloseListScreen(u16 button);

/* The eye's 16x16 tiles (two rows of 64 bytes) and its eight colours. */
extern const u8 gListCursorTiles[];
extern const u16 gListCursorPalette[];

#endif
