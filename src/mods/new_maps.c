/*
 * The graveyard, a map past the retail 61, reached by walking north out of the
 * north-east back alley (the old mods' "Maiden's Alley"). Its entries in the map tables are in data/data6.s and, for
 * the packed tilemaps and collision, tools/mods/pack_rom_data.py. See
 * documentation/custom-maps.md.
 */
#include "global.h"
#include "mod_settings.h"
#include "overworld.h"
#include "constants/music_ids.h"
#include "ui_mods.h"

#if MOD_NEW_MAPS

#define ALLEY_EXIT 1 /* the back alley exit slot that leads north */

extern u16 gModAlleyExitCollision[];

/* Referred to by gMapTilesets and gMapPaletteTable. */
const u32 gModGraveyardTiles[] = INCBIN_U32("graphics/mods/maps/graveyard/tiles.lz");
const u16 gModGraveyardPalette[] = INCBIN_U16("graphics/mods/maps/graveyard/palette.bin");

#define SPAWN {25, DIRECTION_UP, 56, 67, &gNullScript, &gNullScript, 1, 1, 1, 0}
#define NO_EXIT {&gNullScript, 0, 0}

static const struct MapData sGraveyard = {
  .objects = {{-1}},
  .entryScripts = {NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT},
  /* The bottom edge goes back to the alley, arriving at its north end. */
  .exitScripts = {{&gNullScript, LOCATION_CLOCK_TOWER_SQUARE_BACK_ALLEY_NORTH_EAST, ALLEY_EXIT},
                  NO_EXIT, NO_EXIT, NO_EXIT, NO_EXIT},
  .playerInitialState = {SPAWN, SPAWN, SPAWN, SPAWN, SPAWN},
  .music = MUSIC_BACK_ALLEY,
  .followerFlags = 3,
};

/* Referred to by gMapData: one entry, as the graveyard has one state. */
const struct MapData *const gModGraveyardStates[] = {&sGraveyard};

/* TRUE when the step just taken leaves the alley northwards. */
bool8 TryNewMapExit(u16 slot) {
  if (!MOD_ON(NEW_MAPS) || gOverworld.map.id != LOCATION_CLOCK_TOWER_SQUARE_BACK_ALLEY_NORTH_EAST || slot != ALLEY_EXIT)
    return FALSE;
  SetMapIdAndState(LOCATION_GRAVEYARD, 0, 0);
  return TRUE;
}

/* Run by InitOverworld once the player has been placed from the map's data. */
void SetUpNewMapEntry(void) {
  if (!MOD_ON(NEW_MAPS) || gOverworld.map.id != LOCATION_CLOCK_TOWER_SQUARE_BACK_ALLEY_NORTH_EAST)
    return;
  gOverworld.collisionData = gModAlleyExitCollision;
  if (gOverworld.map.entryConnection != ALLEY_EXIT)
    return;
  gOverworld.objects[0].x = 48;
  gOverworld.objects[0].y = 15;
  gOverworld.objects[0].direction = DIRECTION_DOWN;
}

#endif
