#ifndef GUARD_WORLD_MAP_H
#define GUARD_WORLD_MAP_H

extern unsigned char gWorldMapPrevLocation;
extern unsigned char gWorldMapDestLocation;
extern unsigned char gWorldMapUnlockStage;

void WorldMapMain (void);
void DrawWorldMapCursorSprites (unsigned char);
void LoadWorldMapLocationGfx (unsigned char);
void UpdateWorldMapRepeatedButtons (void);
void WorldMapVBlankCallback (void);
void DrawWorldMapStaticSprites (void);
unsigned char GetWorldMapCursorIndex (unsigned char);
void FadeOutWorldMap (void);
void DrawWorldMapLocationSprites (unsigned char);

#endif // GUARD_WORLD_MAP_H
