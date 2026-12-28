#ifndef GUARD_PACKED_DATA_H
#define GUARD_PACKED_DATA_H

/*
 * How the code reads the data that tools/mods/pack_rom_data.py repacks.
 * PACK_DATA is set by `make MODS=1`; without it everything is retail.
 */
#ifdef PACK_DATA

extern const u16 gPackedCollisionBlocks[];

/* The tile at (x, y). A map is 30x20 ids of 4x4 blocks. */
static inline u16 GetPackedCollisionTile(const u16 *map, u32 x, u32 y) {
  u32 block = map[(y >> 2) * 30 + (x >> 2)];
  return gPackedCollisionBlocks[block * 16 + (y & 3) * 4 + (x & 3)];
}

#define COLLISION_AT(map, x, y) GetPackedCollisionTile(map, x, y)

/* Copies one 32x32 overworld sprite frame to object VRAM. */
void CopyPackedSpriteFrame(unsigned spriteId, u8 frame, u8 *dest);

#else

#define COLLISION_AT(map, x, y) (map)[(y) * 120 + (x)]

#endif

#endif // GUARD_PACKED_DATA_H
