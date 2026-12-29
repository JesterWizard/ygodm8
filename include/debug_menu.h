#ifndef GUARD_DEBUG_MENU_H
#define GUARD_DEBUG_MENU_H

/* The menu ran and the overworld needs drawing again. */
#define DEBUG_MENU_CLOSED -1

/* -2 if the player faces someone, so R should challenge them as usual.
 * Otherwise runs the menu and returns a map to warp to, or DEBUG_MENU_CLOSED. */
#define DEBUG_MENU_NOT_OPENED -2
s32 TryDebugMenu(void);

#endif
