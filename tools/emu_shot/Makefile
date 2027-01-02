# Headless screenshot harness (libmgba). Not part of the ROM build.
# Build from the repo root with `make emu-shot`, or directly with `make -C tools/emu_shot`.
# Needs libmgba development headers (apt: libmgba-dev).

CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra -std=gnu11
LDLIBS  ?= -lmgba

EMU_SHOT := emu_shot

all: $(EMU_SHOT)

$(EMU_SHOT): emu_shot.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(EMU_SHOT)

.PHONY: all clean
