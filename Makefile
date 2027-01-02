# ygodm8 — matching-decompilation build (vanilla only).
#
# This branch was forked from the ROM-hack trunk and stripped of all custom
# functionality (src_custom/, configs/, LynJump patching, manifest-driven
# generators) so the remaining decompilation work happens against a clean,
# byte-comparable baseline. See README.md ("Remaining work").
#
#   make            build ygodm8.gba (+ .elf/.map)
#   make compare    rebuild and check sha1 against the retail ROM
#   make MODS=1     build ygodm8.gba with the mods on (overwrites the retail image)
#
# Requires: baserom.gba in the repo root, arm-none-eabi-* (devkitARM or
# system), tools/agbcc (see tools/agbcc/build.sh / INSTALL notes in README).

ifeq ($(OS),Windows_NT)
NPROC ?= 4
else
NPROC := $(shell nproc 2>/dev/null || echo 4)
endif
MAKEFLAGS ?= -j$(NPROC)

PREFIX := arm-none-eabi-
CC := $(PREFIX)gcc
CPP := $(CC) -E
OBJCOPY := $(PREFIX)objcopy
AS := $(PREFIX)as
LD := $(PREFIX)ld
NM := $(PREFIX)nm

ifeq ($(OS),Windows_NT)
EXE := .exe
else ifneq ($(wildcard tools/agbcc/bin/agbcc.exe),)
EXE := .exe
else
EXE :=
endif

# Both builds write ygodm8.gba (plus .elf/.map); the mods build overwrites
# the retail image. The default build stays byte-identical to retail.
MODS ?= 0
BUILD_NAME := ygodm8

CC1      := tools/agbcc/bin/agbcc$(EXE)
PREPROC  := tools/preproc/preproc$(EXE)

CPPFLAGS := -I tools/agbcc/include -I tools/agbcc -iquote . -iquote include -Wno-trigraphs
CFLAGS   := -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -fprologue-bugfix
# The MP2K sound-driver TU containing sub_805882C was built at -O1;
# -O2 hoists the second copy's literal loads into r4/r5 across the
# first loop and does not match.
CFLAGS_O1 := -mthumb-interwork -Wimplicit -Werror -O1 -fhex-asm -fshort-enums -fprologue-bugfix
ASFLAGS  := -mcpu=arm7tdmi -I asm

C_SUBDIR = src
ASM_SUBDIR = asm
DATA_ASM_SUBDIR = data
ifeq ($(MODS),1)
BUILD_DIR = build/mods
else
BUILD_DIR = build
endif

C_BUILDDIR = $(BUILD_DIR)/$(C_SUBDIR)
ASM_BUILDDIR = $(BUILD_DIR)/$(ASM_SUBDIR)
DATA_ASM_BUILDDIR = $(BUILD_DIR)/$(DATA_ASM_SUBDIR)

ROM          := $(BUILD_NAME).gba
ELF          := $(ROM:.gba=.elf)
MAP          := $(ROM:.gba=.map)
LDSCRIPT     := ldscript.ld

# ROM origin (retail 0x08000000). A different origin links a shifted image; the
# image is padded to ROM_BASE + 16 MiB so retail stays the default.
ROM_BASE     ?= 0x08000000
ifeq ($(MODS),1)
# 32 MiB, so that both halves of the cartridge can be used.
ROM_PAD_TO   := $(shell printf '0x%X' $$(( $(ROM_BASE) + 0x2000000 )))
else
ROM_PAD_TO   := $(shell printf '0x%X' $$(( $(ROM_BASE) + 0x1000000 )))
endif
# Retail code refers to ROM data through the 0x09xxxxxx mirror of the 16 MiB
# chip. A shifted image refers to the same bytes through 0x08xxxxxx, because
# the mirror is past the shifted image. ROM_MIRROR is 0x01000000 for retail
# and 0 for a shifted image, so the literal is 0x09 in retail and 0x08 when shifted.
ROM_MIRROR   := $(if $(filter 0x08000000,$(ROM_BASE)),0x01000000,0)
ROM_MIRROR_BASE := $(shell printf '0x%X' $$(( $(ROM_BASE) + $(ROM_MIRROR) )))
ROM_BASE_STAMP := $(BUILD_DIR)/rom_base.txt

C_SRCS := $(wildcard $(C_SUBDIR)/*.c $(C_SUBDIR)/*/*.c $(C_SUBDIR)/*/*/*.c)
ifeq ($(MODS),1)
CPPFLAGS += -DMODS
ASFLAGS  += --defsym MODS=1
else
C_SRCS := $(filter-out $(C_SUBDIR)/mods/%,$(C_SRCS))
endif
# PACK_DATA repacks bulky data (tools/mods/pack_rom_data.py). On with MODS;
# `make MODS=1 clean` before changing it on its own.
PACK_DATA ?= $(MODS)
ifeq ($(PACK_DATA),1)
CPPFLAGS += -DPACK_DATA
ASFLAGS  += --defsym PACK_DATA=1
PACKED_OBJ := $(BUILD_DIR)/packed/data.o
endif
C_OBJS := $(patsubst $(C_SUBDIR)/%.c,$(C_BUILDDIR)/%.o,$(C_SRCS))

RAM_MAP_FRAGMENTS := $(ASM_SUBDIR)/ram_map_iwram.s $(ASM_SUBDIR)/ram_map_ewram.s $(ASM_SUBDIR)/ram_map_sram.s
# The HQ sound mixer (asm/m4a_hq_mixer.s) is a mod.
ASM_SRCS := $(filter-out $(RAM_MAP_FRAGMENTS) $(if $(filter 1,$(MODS)),,$(ASM_SUBDIR)/m4a_hq_mixer.s),$(wildcard $(ASM_SUBDIR)/*.s))
ASM_OBJS := $(patsubst $(ASM_SUBDIR)/%.s,$(ASM_BUILDDIR)/%.o,$(ASM_SRCS))

DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_ASM_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(DATA_ASM_BUILDDIR)/%.o,$(DATA_ASM_SRCS))

ALL_OBJS := $(C_OBJS) $(ASM_OBJS) $(DATA_ASM_OBJS) $(PACKED_OBJ)
SUBDIRS := $(sort $(dir $(ALL_OBJS)))

LIB := -L $(CURDIR)/tools/agbcc/lib -lc -lgcc
GEN_LDSCRIPT := $(BUILD_DIR)/ldscript.ld

# Sources with numeric ROM addresses; their compiled literals become symbols.
LITERAL_SRCS := src/trade_menu.c src/duel/duel_main.c

#### Recipes ####
$(shell mkdir -p $(SUBDIRS))

all: $(ROM)

# Records the last ROM_BASE so that changing it relinks the ELF.
.PHONY: FORCE
FORCE:
$(ROM_BASE_STAMP): FORCE
	@echo $(ROM_BASE) | cmp -s - $@ || echo $(ROM_BASE) > $@

baserom.gba:
	@test -f $@ || (echo "error: baserom.gba is required — place a clean retail ROM dump in the project root" >&2; exit 1)

# Bootable shifted image (task 7): links the ROM at SHIFT_BASE, then wraps it
# with a header and jump stub so the BIOS can boot from 0x08000000. The
# shifted build is written to shiftable-work/, and the default ROM is rebuilt
# at the retail origin afterwards.
SHIFT        ?= 0x00800000
SHIFT_BASE   := $(shell printf '0x%X' $$(( 0x08000000 + $(SHIFT) )))
SHIFTED_ROM  := shiftable-work/ygodm8_shifted.gba

# Always rebuilt: the image depends on every object, so it is not a file rule.
shifted-rom: FORCE
	@mkdir -p shiftable-work
	$(MAKE) ROM_BASE=$(SHIFT_BASE) $(ROM)
	cp $(ROM) shiftable-work/ygodm8_shift_image.gba
	python3 tools/decomp/shiftable/make_boot_stub.py shiftable-work/ygodm8_shift_image.gba $(SHIFTED_ROM) --shift $(SHIFT)
	$(MAKE) ROM_BASE=0x08000000 $(ROM)

compare: clean $(ROM)
	sha1sum -c $(BUILD_NAME).sha1

include make_tools.mk
include graphics.mk

$(ROM): $(ELF) | tools-rules
	@echo "OBJCOPY $@"
	$(OBJCOPY) -O binary --pad-to $(ROM_PAD_TO) $< $@

$(GEN_LDSCRIPT): $(LDSCRIPT)
	$(CPP) -x c -P -undef $(if $(filter 1,$(MODS)),-DMODS) $< -o $@

$(ELF): $(ALL_OBJS) $(GEN_LDSCRIPT) generated/card_counts.ld $(ROM_BASE_STAMP)
	@echo "LINK    $@"
	cd $(BUILD_DIR) && $(LD) --defsym=ROM_BASE=$(ROM_BASE) --defsym=ROM_MIRROR_BASE=$(ROM_MIRROR_BASE) -T $(CURDIR)/$(GEN_LDSCRIPT) -T $(CURDIR)/generated/card_counts.ld -Map $(CURDIR)/$(MAP) -o $(CURDIR)/$@ $(patsubst $(BUILD_DIR)/%,%,$(ALL_OBJS)) $(LIB)

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/$*.d $< -o $(C_BUILDDIR)/$*.i
	@$(PREPROC) $(C_BUILDDIR)/$*.i charmap.txt | $(CC1) $(CFLAGS) -o $(C_BUILDDIR)/$*.s
	$(if $(filter $<,$(LITERAL_SRCS)),python3 tools/decomp/shiftable/symbolize_literals.py $< $(C_BUILDDIR)/$*.s)
	@echo ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/$*.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/$*.s -o $@

# trap_effects.o needs its exports globalized for the retail symbol layout.
$(C_BUILDDIR)/duel/trap_effects.o: $(C_SUBDIR)/duel/trap_effects.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/duel/trap_effects.d $< -o $(C_BUILDDIR)/duel/trap_effects.i
	@$(PREPROC) $(C_BUILDDIR)/duel/trap_effects.i charmap.txt | $(CC1) $(CFLAGS) -o $(C_BUILDDIR)/duel/trap_effects.s
	@echo ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/duel/trap_effects.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/duel/trap_effects.s -o $@
	$(OBJCOPY) --globalize-symbols=tools/trap_effects_exports.sym $@

# MP2K functions that match only under old_agbcc -O2.
$(C_BUILDDIR)/m4a_old.o: $(C_SUBDIR)/m4a_old.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/m4a_old.d $< -o $(C_BUILDDIR)/m4a_old.i
	@$(PREPROC) $(C_BUILDDIR)/m4a_old.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/m4a_old.s
	@echo ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/m4a_old.s
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/m4a_old.s -o $@

# sub_805882C's TU was built at -O1 (see CFLAGS_O1 above).
# ClearPlyTrackModulation (sub_80594D0) is a 26-byte body: relax only its section alignment to
# 2 bytes so the assembler does not pad it with a c046 halfword;
# retail has 0000 there (the linker gap before the following asm
# blob, whose THUMB_FUNC_START aligns to 4).
$(C_BUILDDIR)/code_80584B4.o: $(C_SUBDIR)/code_80584B4.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_80584B4.d $< -o $(C_BUILDDIR)/code_80584B4.i
	@$(PREPROC) $(C_BUILDDIR)/code_80584B4.i charmap.txt | $(CC1) $(CFLAGS_O1) -o $(C_BUILDDIR)/code_80584B4.s
	@sed -i '/section \.text_80594D0/,/ClearPlyTrackModulation:/ s/align[[:space:]]*2, 0/align\t1, 0/' $(C_BUILDDIR)/code_80584B4.s
	@echo ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/code_80584B4.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_80584B4.s -o $@

# sub_805A114 (MP2K sound driver) matches only under old_agbcc -O2;
# split into its own TU for that reason.
$(C_BUILDDIR)/code_805A114.o: $(C_SUBDIR)/code_805A114.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_805A114.d $< -o $(C_BUILDDIR)/code_805A114.i
	@$(PREPROC) $(C_BUILDDIR)/code_805A114.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_805A114.s
	@sed -i 's/align[[:space:]]*2, 0/align\t1, 0/' $(C_BUILDDIR)/code_805A114.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_805A114.s -o $@

# sub_805A17C (MP2K CgbMain) matches only under old_agbcc -O2;
# split into its own TU for that reason. old_agbcc rejects
# -fprologue-bugfix. The appended 0000 halfword fills the pad
# after the 1098-byte body: at .align 2 the assembler would pad
# with c046, but retail has 0000 there (the following asm blob's
# leading pad bytes are dropped in asm/code_80584B4.s).
$(C_BUILDDIR)/code_805A17C.o: $(C_SUBDIR)/code_805A17C.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_805A17C.d $< -o $(C_BUILDDIR)/code_805A17C.i
	@$(PREPROC) $(C_BUILDDIR)/code_805A17C.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_805A17C.s
	@echo ".section .text_805A17C" >> $(C_BUILDDIR)/code_805A17C.s
	@echo "\t.short 0" >> $(C_BUILDDIR)/code_805A17C.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_805A17C.s -o $@

# sub_8059D7C (MP2K sound driver, MPlayStart) matches only under
# old_agbcc -O2; split into its own TU for that reason. old_agbcc
# rejects -fprologue-bugfix.
$(C_BUILDDIR)/code_8059D7C.o: $(C_SUBDIR)/code_8059D7C.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_8059D7C.d $< -o $(C_BUILDDIR)/code_8059D7C.i
	@$(PREPROC) $(C_BUILDDIR)/code_8059D7C.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_8059D7C.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_8059D7C.s -o $@
# code_805A994 TU (MP2K sound driver): sub_0805A9C8 (union word build)
# matches only under old_agbcc -O2; neighbours verified under both
# compilers. old_agbcc rejects -fprologue-bugfix.
$(C_BUILDDIR)/code_805A994.o: $(C_SUBDIR)/code_805A994.c | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_805A994.d $< -o $(C_BUILDDIR)/code_805A994.i
	@$(PREPROC) $(C_BUILDDIR)/code_805A994.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_805A994.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_805A994.s -o $@

# sub_8059588 (MP2K MPlayContinue) matches only under old_agbcc -O2;
# split into its own TU for that reason (at -O1 the PAUSE clear folds
# to a shift pair). old_agbcc rejects -fprologue-bugfix. No align
# relaxation: the in-function literal pool sits at a 4-byte boundary
# in retail.
$(C_BUILDDIR)/code_8059588.o: $(C_SUBDIR)/code_8059588.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_8059588.d $< -o $(C_BUILDDIR)/code_8059588.i
	@$(PREPROC) $(C_BUILDDIR)/code_8059588.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_8059588.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_8059588.s -o $@

# sub_8059EA0 (MP2K sound driver, FadeOutBody) matches only under
# old_agbcc -O2; its (u16)/(s16) fadeOV casts reuse a shared 0xFFFF
# literal where agbcc -O1 folds them to shift pairs. Split into its
# own TU for that reason. old_agbcc rejects -fprologue-bugfix. No
# align relaxation: the in-function literal pool sits at a 4-byte
# boundary in retail.
$(C_BUILDDIR)/code_8059EA0.o: $(C_SUBDIR)/code_8059EA0.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_8059EA0.d $< -o $(C_BUILDDIR)/code_8059EA0.i
	@$(PREPROC) $(C_BUILDDIR)/code_8059EA0.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_8059EA0.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_8059EA0.s -o $@

# sub_8059F68 (MP2K sound driver) matches only under old_agbcc -O2;
# split into its own TU for that reason. old_agbcc rejects
# -fprologue-bugfix.
$(C_BUILDDIR)/code_8059F68.o: $(C_SUBDIR)/code_8059F68.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_8059F68.d $< -o $(C_BUILDDIR)/code_8059F68.i
	@$(PREPROC) $(C_BUILDDIR)/code_8059F68.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_8059F68.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_8059F68.s -o $@

# sub_805A734 (MP2K sound driver) matches only under old_agbcc -O2;
# agbcc at any -O level merges its two flag branches. Split into its
# own TU for that reason. old_agbcc rejects -fprologue-bugfix. Also
# relax the section alignment to 2 bytes: at .align 2 the assembler
# pads the 30-byte body with a c046 halfword, but retail has 0000
# there (the first halfword of the following asm blob).
$(C_BUILDDIR)/code_805A734.o: $(C_SUBDIR)/code_805A734.c include/constants/card_ids.h | tools/preproc/preproc
	@echo "CC      $<"
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(C_BUILDDIR)/code_805A734.d $< -o $(C_BUILDDIR)/code_805A734.i
	@$(PREPROC) $(C_BUILDDIR)/code_805A734.i charmap.txt | tools/agbcc/bin/old_agbcc$(EXE) -mthumb-interwork -Wimplicit -Werror -O2 -fhex-asm -fshort-enums -o $(C_BUILDDIR)/code_805A734.s
	@sed -i 's/align[[:space:]]*2, 0/align\t1, 0/' $(C_BUILDDIR)/code_805A734.s
	@echo "AS      $@"
	$(AS) $(ASFLAGS) $(C_BUILDDIR)/code_805A734.s -o $@

$(ASM_BUILDDIR)/%.o: $(ASM_SUBDIR)/%.s
	@echo "AS      $<"
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(ASM_BUILDDIR)/ram_map.o: $(RAM_MAP_FRAGMENTS) generated/card_memory_sizes.inc

$(DATA_ASM_BUILDDIR)/%.o: $(DATA_ASM_SUBDIR)/%.s baserom.gba
	@echo "AS      $<"
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

ifeq ($(PACK_DATA),1)
$(BUILD_DIR)/packed/data.s: tools/mods/pack_rom_data.py $(wildcard graphics/mods/maps/graveyard/*.bin) $(OVERWORLD_ENTITY_TILES) src/overworld/entities/entities.c data/data4.s data/data6.s baserom.gba | tools-rules
	@mkdir -p $(dir $@)
	python3 tools/mods/pack_rom_data.py $@

$(PACKED_OBJ): $(BUILD_DIR)/packed/data.s
	$(AS) $(ASFLAGS) $< -o $@
endif

ifneq (,$(findstring mods,$(BUILD_DIR)))
TITLE_ART := graphics/mods/title_screen.8bpp.lz graphics/mods/title_screen.gbapal
$(C_BUILDDIR)/mods/title_screen_mods.o: $(TITLE_ART)
CURSOR_PNGS := $(wildcard graphics/mods/cursors/*.png)
$(C_BUILDDIR)/mods/menu_cursor.o: $(CURSOR_PNGS:.png=.4bpp) $(CURSOR_PNGS:.png=.gbapal)
graphics/mods/title_screen.8bpp.lz: graphics/mods/title_screen.8bpp | tools-rules
	tools/gbagfx/gbagfx $< $@
BUBBLE_PNGS := $(wildcard graphics/mods/thought_bubbles/*/thought.png)
$(C_BUILDDIR)/mods/thought_bubbles.o: $(BUBBLE_PNGS:.png=.lz) $(BUBBLE_PNGS:.png=.gbapal)
BOOT_PNGS := $(wildcard graphics/mods/boot_screens/*.png)
$(C_BUILDDIR)/mods/boot_screens.o: $(BOOT_PNGS:.png=.8bpp.lz) $(BOOT_PNGS:.png=.gbapal)
graphics/mods/boot_screens/%.8bpp: graphics/mods/boot_screens/%.png | tools-rules
	tools/gbagfx/gbagfx $< $@ -num_tiles 600
graphics/mods/boot_screens/%.8bpp.lz: graphics/mods/boot_screens/%.8bpp | tools-rules
	tools/gbagfx/gbagfx $< $@
$(C_BUILDDIR)/mods/player_portrait.o: graphics/mods/portraits/player.8bpp.lz graphics/mods/portraits/player.gbapal
graphics/mods/portraits/player.8bpp.lz: graphics/mods/portraits/player.png tools/mods/offset_portrait_8bpp.py | tools-rules
	tools/gbagfx/gbagfx $< graphics/mods/portraits/player.8bpp
	python3 tools/mods/offset_portrait_8bpp.py graphics/mods/portraits/player.8bpp graphics/mods/portraits/player.shifted.8bpp
	tools/gbagfx/gbagfx graphics/mods/portraits/player.shifted.8bpp $@
$(C_BUILDDIR)/mods/new_maps.o: graphics/mods/maps/graveyard/tiles.lz graphics/mods/maps/graveyard/palette.bin
graphics/mods/maps/graveyard/tiles.lz: graphics/mods/maps/graveyard/tiles.bin | tools-rules
	tools/gbagfx/gbagfx $< $@
$(C_BUILDDIR)/mods/custom_cards.o: graphics/mods/cards/magic_cylinder.huff graphics/mods/cards/magic_cylinder.gbapal graphics/mods/cards/magic_cylinder_mini.lz
graphics/mods/cards/%.huff: graphics/mods/cards/%.8bpp | tools-rules
	tools/gbagfx/gbagfx $< $@ -depth 8 -ygodm
graphics/mods/cards/%_mini.8bpp: graphics/mods/cards/%.png baserom.gba tools/mods/build_mini_art.py | tools-rules
	python3 tools/mods/build_mini_art.py $< $@
graphics/mods/cards/%_mini.lz: graphics/mods/cards/%_mini.8bpp | tools-rules
	tools/gbagfx/gbagfx $< $@
# Two 64x64 objects' tiles, laid out as they sit in OBJ memory, then LZ77.
graphics/mods/thought_bubbles/%.lz: graphics/mods/thought_bubbles/%.png tools/mods/repack_128x64_obj.py | tools-rules
	tools/gbagfx/gbagfx $< $(@:.lz=.4bpp)
	python3 tools/mods/repack_128x64_obj.py $(@:.lz=.4bpp) $(@:.lz=.obj.4bpp)
	tools/gbagfx/gbagfx $(@:.lz=.obj.4bpp) $@
endif

$(C_BUILDDIR)/card.o: $(CARD_RENDER_ASSETS)
$(C_BUILDDIR)/overworld/entities/entities.o: $(OVERWORLD_ENTITY_TILES) src/overworld/entities/palette.gbapal

.PHONY: all clean compare shifted-rom emu-shot

# Headless libmgba screenshot runner (not part of `all`; needs libmgba-dev).
emu-shot:
	$(MAKE) -C tools/emu_shot

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ROM) $(ELF) $(MAP)

-include $(C_OBJS:.o=.d)
