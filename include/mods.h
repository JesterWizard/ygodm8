#ifndef GUARD_MODS_H
#define GUARD_MODS_H

/*
 * Every mod is gated here. `make MODS=1` defines MODS; without it every
 * switch is 0 and the ROM is byte-identical to retail. To leave one mod out of
 * a mods build, set its value to 0 below. See docs/mods.md.
 */
#ifdef MODS
#define MOD_FASTER_WALKING 1         /* walking speed in steps per input; 1 is retail */
#define MOD_SKIP_OPENING 1           /* no intro cutscene */
#define MOD_NO_BAN_LIST 1            /* no forbidden or limited cards */
#define MOD_KEEP_LP_ABOVE_8000 1     /* LP over 8000 carries over; under 8000 is restored */
#define MOD_SELL_LAST_COPY 1         /* the shop buys your only copy */
#define MOD_ANTE_LAST_COPY 1         /* your only copy can be the ante */
#else
#define MOD_FASTER_WALKING 0
#define MOD_SKIP_OPENING 0
#define MOD_NO_BAN_LIST 0
#define MOD_KEEP_LP_ABOVE_8000 0
#define MOD_SELL_LAST_COPY 0
#define MOD_ANTE_LAST_COPY 0
#endif

#define MOD_WALK_STEPS 2

/*
 * A ROM address that the retail code writes as a number (changing that would
 * change retail codegen). The mods build moves data, so it uses the symbol.
 */
#ifdef MODS
#define ROM_DATA(literal, symbol, offset) \
    ({ extern u8 rom_data_[] __asm__(#symbol); (void *)(rom_data_ + (offset)); })
#else
#define ROM_DATA(literal, symbol, offset) ((void *)(literal))
#endif

#endif
