#ifndef GUARD_LIST_SCREEN_H
#define GUARD_LIST_SCREEN_H

/*
 * A scrolling list on the start menu's background: five rows of names, an eye
 * beside the selected one and room on the right for a picture of it.
 */
#define LIST_ROWS 5

/* Draws the screen. Call DrawListRows next. */
void OpenListScreen(void);
/* A NULL name leaves its row empty. Bit n of goldRows paints row n gold. */
void DrawListRows(const u8 *const names[LIST_ROWS], u32 goldRows);
/* Puts the eye on a row. It shows at the next LoadOam. */
void PlaceListCursor(u32 row);
/* Restores the eye's colours after a picture's palettes are loaded over OBJ. */
void LoadListCursorPalette(void);
/* Waits for the button to be let go, then blanks the screen. */
void CloseListScreen(u16 button);

#endif
