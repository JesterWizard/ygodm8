#ifndef GUARD_DEBUG_MENU_H
#define GUARD_DEBUG_MENU_H

/* FALSE if the player faces someone, so R should challenge them as usual.
 * Otherwise runs the menu, which may set off a warp. */
bool8 TryDebugMenu(void);

/* The duel AI plays the player's turns as well. */
extern u8 gAiBothSides;

/* The spot that Save Anywhere saved. Any other save forgets it. */
struct SavedSpot {
  u8 mark;
  u8 direction;
  u16 map;
  u16 state;
  u16 connection;
  s16 x;
  s16 y;
};

extern struct SavedSpot gSavedSpot;

void SaveAnywhere(void);
void ForgetSavedSpot(void);
/* Continue: goes to the spot's map, or returns FALSE if there is none... */
bool8 GoToSavedMap(void);
/* ...and once the map is set up, to the spot itself. */
void StandOnSavedSpot(void);

#endif
