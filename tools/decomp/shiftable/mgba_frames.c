/*
 * Headless frame runner for the shifted-ROM check (task 7).
 *
 * Usage: mgba_frames <rom.gba> <frames> [input-script] [shift-hex] [dump-file frame]
 *
 * Runs the ROM for <frames> frames with the same input on every run, and
 * prints one line per frame: "<frame> <fnv1a-of-video> <fnv1a-of-iwram>".
 * The input script is lines of "<frame> <keymask-hex>"; the key mask stays
 * in effect from its frame until the next line. KEYINPUT bits follow GBA
 * (bit 0 A, 1 B, 2 Select, 3 Start, 4 Right, 5 Left, 6 Up, 7 Down).
 *
 * IWRAM words that look like ROM addresses (0x08xxxxxx, 0x09xxxxxx) are
 * compared as retail-chip offsets: 0x09 folds onto 0x08, then shift-hex is
 * subtracted (default 0), so a shifted image's pointers match retail's.
 *
 * Build (see boot_shifted.py): cc -O2 mgba_frames.c -I/usr/include -lmgba
 */
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define W 240
#define H 160

static uint32_t fnv1a(const void* data, size_t len) {
	const uint8_t* p = (const uint8_t*)data;
	uint32_t h = 0x811C9DC5u;
	for (size_t i = 0; i < len; i++) {
		h ^= p[i];
		h *= 0x01000193u;
	}
	return h;
}

/* Map a ROM-window word to its retail-chip address. A shifted image's
 * pointer (at or above retail + shift) is unshifted first; then 0x09 folds
 * onto 0x08, because retail's 0x09 window mirrors the 16 MiB chip. */
static uint32_t canon(uint32_t w, uint32_t shift) {
	if ((w >> 24) == 0x08 || (w >> 24) == 0x09) {
		if (shift && w >= 0x08000000u + shift) w -= shift;
		if ((w >> 24) == 0x09) w -= 0x01000000u;
	}
	return w;
}

/* IWRAM_RAW=<hex>,<hex>,... lists IWRAM words whose bytes are code (not
 * pointers): they are hashed raw, so a ROM-looking half-word is not unshifted. */
static uint32_t raw_addrs[64];
static int raw_count;

static void parse_raw_addrs(void) {
	const char* env = getenv("IWRAM_RAW");
	if (!env) return;
	char* copy = strdup(env);
	for (char* t = strtok(copy, ","); t && raw_count < 64; t = strtok(NULL, ",")) {
		raw_addrs[raw_count++] = (uint32_t)strtoul(t, NULL, 16);
	}
	free(copy);
}

static int is_raw_addr(uint32_t addr) {
	for (int i = 0; i < raw_count; i++) {
		if (raw_addrs[i] == addr) return 1;
	}
	return 0;
}

int main(int argc, char** argv) {
	parse_raw_addrs();
	if (argc < 3) {
		fprintf(stderr, "usage: %s <rom.gba> <frames> [input-script]\n", argv[0]);
		return 2;
	}
	long frames = strtol(argv[2], NULL, 0);
	uint32_t shift = argc > 4 ? (uint32_t)strtoul(argv[4], NULL, 0) : 0;
	FILE* script = NULL;
	if (argc > 3 && strcmp(argv[3], "-") != 0) {
		script = fopen(argv[3], "r");
		if (!script) {
			fprintf(stderr, "cannot open input script %s\n", argv[3]);
			return 2;
		}
	}

	struct mCore* core = mCoreCreate(mPLATFORM_GBA);
	if (!core) {
		fprintf(stderr, "mCoreCreate failed\n");
		return 1;
	}
	mCoreInitConfig(core, NULL);
	core->init(core);

	color_t* video = calloc(W * H, sizeof(color_t));
	core->setVideoBuffer(core, video, W);

	struct VFile* vf = VFileOpen(argv[1], O_RDONLY);
	if (!vf || !core->loadROM(core, vf)) {
		fprintf(stderr, "cannot load %s\n", argv[1]);
		return 1;
	}
	core->reset(core);

	/* Trace mode (TRACE_STEPS=n): print the canonical PC after each CPU step. */
	const char* trace_env = getenv("TRACE_STEPS");
	if (trace_env) {
		long n = strtol(trace_env, NULL, 0);
		for (long i = 0; i < n; i++) {
			core->step(core);
			uint32_t pc = 0;
			if (!core->readRegister(core, "pc", &pc)) {
				fprintf(stderr, "readRegister(pc) failed\n");
				return 1;
			}
			printf("%08x", canon(pc, shift));
			if (getenv("TRACE_REGS")) {
				/* r0..r3 after the step, canonical (ROM words normalised). */
				for (int r = 0; r < 4; r++) {
					char name[4] = { 'r', (char)('0' + r), 0, 0 };
					uint32_t v = 0;
					core->readRegister(core, name, &v);
					printf(" %08x", canon(v, shift));
				}
			}
			printf("\n");
		}
		core->deinit(core);
		free(video);
		return 0;
	}

	uint32_t keys = 0;
	long next_frame = -1;
	uint32_t next_keys = 0;
	if (script) {
		if (fscanf(script, "%ld %x", &next_frame, &next_keys) != 2) next_frame = -1;
	}

	for (long f = 0; f < frames; f++) {
		while (next_frame >= 0 && f >= next_frame) {
			keys = next_keys;
			if (fscanf(script, "%ld %x", &next_frame, &next_keys) != 2) next_frame = -1;
		}
		core->setKeys(core, keys);
		core->runFrame(core);
		uint32_t vh = fnv1a(video, sizeof(color_t) * W * H);
		/* IWRAM 0x03000000, 32 KiB, as the emulated bus sees it. */
		size_t iwram_size = 0x8000;
		uint32_t* iwram = calloc(1, iwram_size);
		for (size_t i = 0; i < iwram_size / 4; i++) {
			uint32_t w = core->rawRead32(core, 0x03000000 + 4 * i, -1);
			if (!is_raw_addr(0x03000000 + 4 * i)) w = canon(w, shift);
			iwram[i] = w;
		}
		uint32_t ih = fnv1a(iwram, iwram_size);
		free(iwram);
		if (argc > 6 && f == strtol(argv[6], NULL, 0)) {
			/* Diagnostic: raw IWRAM at this frame, for comparing two runs. */
			FILE* d = fopen(argv[5], "wb");
			for (uint32_t i = 0; d && i < 0x8000 / 4; i++) {
				uint32_t w = core->rawRead32(core, 0x03000000 + 4 * i, -1);
				fwrite(&w, 4, 1, d);
			}
			if (d) fclose(d);
		}
		printf("%ld %08x %08x", f, vh, ih);
		if (getenv("FRAME_PC")) {
			uint32_t pc = 0;
			core->readRegister(core, "pc", &pc);
			printf(" pc=%08x", canon(pc, shift));
		}
		printf("\n");
	}

	if (script) fclose(script);
	core->deinit(core);
	free(video);
	return 0;
}
