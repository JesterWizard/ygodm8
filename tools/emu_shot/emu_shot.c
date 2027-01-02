/*
 * emu_shot: headless libmgba runner that plays a key script and writes PPM frames.
 *
 * Usage: emu_shot <rom> <script> <outdir>
 *
 * Script lines (blank lines and text after '#' are ignored):
 *   wait N                       run N frames with no keys held
 *   press KEY [hold=4] [after=12] hold KEY for `hold` frames, then run `after` idle frames
 *   hold KEY[+KEY] N             hold the key combination for N frames
 *   shot NAME                    write <outdir>/NAME.ppm with the current frame
 *   repeat N KEY [hold=] [after=] press KEY N times
 *   dump ADDR LEN NAME [LABEL]   write <outdir>/NAME.txt: LEN bytes at GBA address ADDR (hex, 16 per row)
 *   cards ADDR COUNT NAME [LABEL] ADDR holds COUNT DuelCard pointers; write each card id (u16 at the pointer)
 * The Python wrapper (tools/emu_shot.py) turns the user lines `peek SYMBOL OFFSET LEN NAME` and
 * `peekcards SYMBOL OFFSET COUNT NAME` into these two commands, with the ELF address resolved (see examples/peek.txt).
 * Keys: A B SELECT START RIGHT LEFT UP DOWN R L (case-insensitive).
 *
 * The whole script is parsed before the ROM runs, so syntax errors fail fast.
 * Exit status: 0 on success, 1 on runtime/IO error, 2 on usage or script error.
 */

#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba/gba/core.h>

#define MAX_OPS 4096
#define MAX_LINE 512
#define MAX_TOKENS 16
#define SHOT_NAME_MAX 64

enum OpKind { OP_WAIT, OP_PRESS, OP_HOLD, OP_SHOT, OP_REPEAT, OP_DUMP, OP_CARDS };

#define DUMP_MAX 1024
#define LABEL_MAX 128

struct Op {
  enum OpKind kind;
  unsigned keys;     /* bitmask of GBA key bits */
  unsigned count;    /* frames (wait/hold) or repetitions (repeat) */
  unsigned hold;     /* frames the key stays down (press/repeat) */
  unsigned after;    /* idle frames after release (press/repeat) */
  int line;          /* 1-based script line, for error messages */
  char name[SHOT_NAME_MAX];
  unsigned addr;     /* dump / cards: GBA address */
  char label[LABEL_MAX];
};

struct KeyName {
  const char *name;
  unsigned bit;
};

static const struct KeyName sKeyNames[] = {
  {"A", 0}, {"B", 1}, {"SELECT", 2}, {"START", 3}, {"RIGHT", 4},
  {"LEFT", 5}, {"UP", 6}, {"DOWN", 7}, {"R", 8}, {"L", 9},
};

#define DEFAULT_HOLD 4
#define DEFAULT_AFTER 12
#define SCREEN_W 240
#define SCREEN_H 160

static void SilentLog(struct mLogger *logger, int category, enum mLogLevel level,
                      const char *format, va_list args) {
  (void)logger;
  (void)category;
  (void)level;
  (void)format;
  (void)args;
}

static void Die(int status, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  fputs("emu_shot: ", stderr);
  vfprintf(stderr, fmt, args);
  fputc('\n', stderr);
  va_end(args);
  exit(status);
}

static void ScriptError(int line, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  fprintf(stderr, "emu_shot: script line %d: ", line);
  vfprintf(stderr, fmt, args);
  fputc('\n', stderr);
  va_end(args);
  exit(2);
}

static int ParseKey(const char *text, unsigned *bit) {
  size_t i;
  for (i = 0; i < sizeof(sKeyNames) / sizeof(sKeyNames[0]); i++) {
    if (strcasecmp(text, sKeyNames[i].name) == 0) {
      *bit = sKeyNames[i].bit;
      return 1;
    }
  }
  return 0;
}

/* KEY or KEY+KEY+... into a bitmask. Returns 0 on an unknown key. */
static int ParseKeyCombo(const char *text, unsigned *mask) {
  char buf[MAX_LINE];
  char *save = NULL;
  char *tok;
  unsigned bit;

  strncpy(buf, text, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';
  *mask = 0;
  for (tok = strtok_r(buf, "+", &save); tok != NULL; tok = strtok_r(NULL, "+", &save)) {
    if (!ParseKey(tok, &bit))
      return 0;
    *mask |= 1u << bit;
  }
  return *mask != 0;
}

static int ParseUnsigned(const char *text, unsigned *value) {
  char *end = NULL;
  unsigned long v;

  if (text[0] == '\0' || text[0] == '-')
    return 0;
  errno = 0;
  v = strtoul(text, &end, 0);
  if (errno != 0 || end == text || *end != '\0' || v > 0x7fffffffUL)
    return 0;
  *value = (unsigned)v;
  return 1;
}

/* Parses key=value options for press/repeat. */
static void ParseTimingOptions(struct Op *op, int line, char **tokens, int count) {
  int i;
  for (i = 0; i < count; i++) {
    char *eq = strchr(tokens[i], '=');
    unsigned value;

    if (eq == NULL)
      ScriptError(line, "expected option hold=N or after=N, got '%s'", tokens[i]);
    *eq = '\0';
    if (!ParseUnsigned(eq + 1, &value))
      ScriptError(line, "bad number in option '%s=%s'", tokens[i], eq + 1);
    if (strcasecmp(tokens[i], "hold") == 0) {
      if (value == 0)
        ScriptError(line, "hold must be at least 1");
      op->hold = value;
    } else if (strcasecmp(tokens[i], "after") == 0) {
      op->after = value;
    } else {
      ScriptError(line, "unknown option '%s' (use hold= or after=)", tokens[i]);
    }
  }
}

static int IsShotNameValid(const char *name) {
  size_t i;
  size_t len = strlen(name);
  if (len == 0 || len >= SHOT_NAME_MAX)
    return 0;
  for (i = 0; i < len; i++) {
    char c = name[i];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
          c == '_' || c == '-'))
      return 0;
  }
  return 1;
}

static int IsLabelValid(const char *label) {
  size_t i;
  size_t len = strlen(label);
  if (len == 0 || len >= LABEL_MAX)
    return 0;
  for (i = 0; i < len; i++) {
    char c = label[i];
    if (c <= ' ' || c > '~')
      return 0;
  }
  return 1;
}

static size_t ParseScript(const char *path, struct Op *ops, size_t maxOps) {
  FILE *f;
  char line[MAX_LINE];
  int lineNo = 0;
  size_t nops = 0;

  f = fopen(path, "r");
  if (f == NULL)
    Die(1, "cannot open script '%s': %s", path, strerror(errno));

  while (fgets(line, sizeof(line), f) != NULL) {
    char *tokens[MAX_TOKENS];
    int count = 0;
    char *p;
    char *hash;
    struct Op op;
    unsigned value;
    unsigned bit;
    unsigned reps;

    lineNo++;
    if (strchr(line, '\n') == NULL && !feof(f))
      ScriptError(lineNo, "line too long (max %d bytes)", MAX_LINE - 2);
    hash = strchr(line, '#');
    if (hash != NULL)
      *hash = '\0';
    for (p = strtok(line, " \t\r\n"); p != NULL; p = strtok(NULL, " \t\r\n")) {
      if (count >= MAX_TOKENS)
        ScriptError(lineNo, "too many tokens");
      tokens[count++] = p;
    }
    if (count == 0)
      continue;

    if (nops >= maxOps)
      ScriptError(lineNo, "script has more than %zu operations", maxOps);
    memset(&op, 0, sizeof(op));
    op.line = lineNo;

    if (strcasecmp(tokens[0], "wait") == 0) {
      if (count != 2 || !ParseUnsigned(tokens[1], &value))
        ScriptError(lineNo, "usage: wait N");
      op.kind = OP_WAIT;
      op.count = value;
    } else if (strcasecmp(tokens[0], "press") == 0) {
      if (count < 2)
        ScriptError(lineNo, "usage: press KEY [hold=N] [after=N]");
      if (!ParseKey(tokens[1], &bit))
        ScriptError(lineNo, "unknown key '%s'", tokens[1]);
      op.kind = OP_PRESS;
      op.keys = 1u << bit;
      op.hold = DEFAULT_HOLD;
      op.after = DEFAULT_AFTER;
      ParseTimingOptions(&op, lineNo, tokens + 2, count - 2);
    } else if (strcasecmp(tokens[0], "hold") == 0) {
      if (count != 3)
        ScriptError(lineNo, "usage: hold KEY[+KEY] N");
      if (!ParseKeyCombo(tokens[1], &op.keys))
        ScriptError(lineNo, "bad key combo '%s'", tokens[1]);
      if (!ParseUnsigned(tokens[2], &value) || value == 0)
        ScriptError(lineNo, "hold needs a frame count of at least 1");
      op.kind = OP_HOLD;
      op.count = value;
    } else if (strcasecmp(tokens[0], "shot") == 0) {
      if (count != 2 || !IsShotNameValid(tokens[1]))
        ScriptError(lineNo, "usage: shot NAME (letters, digits, '_' or '-')");
      op.kind = OP_SHOT;
      strcpy(op.name, tokens[1]);
    } else if (strcasecmp(tokens[0], "repeat") == 0) {
      if (count < 3)
        ScriptError(lineNo, "usage: repeat N KEY [hold=N] [after=N]");
      if (!ParseUnsigned(tokens[1], &reps) || reps == 0)
        ScriptError(lineNo, "repeat needs a count of at least 1");
      if (!ParseKey(tokens[2], &bit))
        ScriptError(lineNo, "unknown key '%s'", tokens[2]);
      op.keys = 1u << bit;
      op.kind = OP_REPEAT;
      op.count = reps;
      op.hold = DEFAULT_HOLD;
      op.after = DEFAULT_AFTER;
      ParseTimingOptions(&op, lineNo, tokens + 3, count - 3);
    } else if (strcasecmp(tokens[0], "dump") == 0 || strcasecmp(tokens[0], "cards") == 0) {
      int isCards = strcasecmp(tokens[0], "cards") == 0;
      unsigned addr;
      unsigned len;
      if (count < 4 || count > 5)
        ScriptError(lineNo, "usage: %s ADDR %s NAME [LABEL]", tokens[0], isCards ? "COUNT" : "LEN");
      if (!ParseUnsigned(tokens[1], &addr) || !ParseUnsigned(tokens[2], &len) || len == 0)
        ScriptError(lineNo, "%s needs an address and a positive %s", tokens[0], isCards ? "count" : "length");
      if (!IsShotNameValid(tokens[3]))
        ScriptError(lineNo, "%s name must be letters, digits, '_' or '-'", tokens[0]);
      if (count == 5 && !IsLabelValid(tokens[4]))
        ScriptError(lineNo, "label must not contain spaces");
      if (isCards) {
        if (len > 64)
          ScriptError(lineNo, "cards COUNT is at most 64");
        op.kind = OP_CARDS;
      } else {
        if (len > DUMP_MAX)
          ScriptError(lineNo, "dump LEN is at most %d", DUMP_MAX);
        op.kind = OP_DUMP;
      }
      op.addr = addr;
      op.count = len;
      strcpy(op.name, tokens[3]);
      if (count == 5)
        strcpy(op.label, tokens[4]);
    } else {
      ScriptError(lineNo, "unknown command '%s'", tokens[0]);
    }

    ops[nops++] = op;
  }

  if (ferror(f))
    Die(1, "read error on script '%s'", path);
  fclose(f);
  return nops;
}

/* Writes <outdir>/<name>.txt: a header (label, GBA address, length, frame) and the bytes, 16 per row. */
static void WriteDump(struct mCore *core, const char *outdir, const struct Op *op, unsigned long frame) {
  char path[1024];
  FILE *f;
  unsigned i;

  if (snprintf(path, sizeof(path), "%s/%s.txt", outdir, op->name) >= (int)sizeof(path))
    Die(1, "output path too long");
  f = fopen(path, "w");
  if (f == NULL)
    Die(1, "cannot write '%s': %s", path, strerror(errno));
  fprintf(f, "# emu_shot dump %s\n", op->name);
  fprintf(f, "label: %s\n", op->label[0] != '\0' ? op->label : "-");
  fprintf(f, "address: 0x%08x\n", op->addr);
  fprintf(f, "length: %u\n", op->count);
  fprintf(f, "frame: %lu\n", frame);
  for (i = 0; i < op->count; i++) {
    if (i % 16 == 0)
      fprintf(f, "%08x:", op->addr + i);
    fprintf(f, " %02x", (unsigned)(core->busRead8(core, op->addr + i) & 0xFF));
    if (i % 16 == 15 || i + 1 == op->count)
      fputc('\n', f);
  }
  if (fclose(f) != 0)
    Die(1, "cannot finish '%s': %s", path, strerror(errno));
  fprintf(stderr, "emu_shot: dump %s at frame %lu -> %s\n", op->name, frame, path);
}

/* Writes <outdir>/<name>.txt for an array of DuelCard pointers: one line per entry (pointer, card id). A null pointer
 * prints as -. The id is the u16 at offset 0 of the DuelCard (struct DuelCard, include/duel.h). */
static void WriteCards(struct mCore *core, const char *outdir, const struct Op *op, unsigned long frame) {
  char path[1024];
  FILE *f;
  unsigned i;

  if (snprintf(path, sizeof(path), "%s/%s.txt", outdir, op->name) >= (int)sizeof(path))
    Die(1, "output path too long");
  f = fopen(path, "w");
  if (f == NULL)
    Die(1, "cannot write '%s': %s", path, strerror(errno));
  fprintf(f, "# emu_shot cards %s\n", op->name);
  fprintf(f, "label: %s\n", op->label[0] != '\0' ? op->label : "-");
  fprintf(f, "address: 0x%08x\n", op->addr);
  fprintf(f, "count: %u\n", op->count);
  fprintf(f, "frame: %lu\n", frame);
  for (i = 0; i < op->count; i++) {
    unsigned ptr = core->busRead32(core, op->addr + 4 * i);
    if (ptr == 0) {
      fprintf(f, "[%u] ptr=0x00000000 id=-\n", i);
    } else {
      unsigned id = core->busRead16(core, ptr) & 0xFFFF;
      fprintf(f, "[%u] ptr=0x%08x id=0x%04x\n", i, ptr, id);
    }
  }
  if (fclose(f) != 0)
    Die(1, "cannot finish '%s': %s", path, strerror(errno));
  fprintf(stderr, "emu_shot: cards %s at frame %lu -> %s\n", op->name, frame, path);
}

/* Runs one frame with the given key mask held. */
static void RunFrame(struct mCore *core, unsigned keys, unsigned long *frame) {
  core->setKeys(core, keys);
  core->runFrame(core);
  (*frame)++;
}

static void WriteShot(const char *outdir, const char *name, const color_t *buf,
                      unsigned width, unsigned height, unsigned long frame) {
  char path[1024];
  FILE *f;
  unsigned i;

  if (snprintf(path, sizeof(path), "%s/%s.ppm", outdir, name) >= (int)sizeof(path))
    Die(1, "output path too long");
  f = fopen(path, "wb");
  if (f == NULL)
    Die(1, "cannot write '%s': %s", path, strerror(errno));
  fprintf(f, "P6\n%u %u\n255\n", width, height);
  for (i = 0; i < width * height; i++) {
    color_t c = buf[i];
    unsigned char px[3];
    /* color_t keeps R in the low byte (same as the libmgba probe). */
    px[0] = (unsigned char)(c & 0xFF);
    px[1] = (unsigned char)((c >> 8) & 0xFF);
    px[2] = (unsigned char)((c >> 16) & 0xFF);
    if (fwrite(px, 1, 3, f) != 3) {
      fclose(f);
      Die(1, "short write to '%s'", path);
    }
  }
  if (fclose(f) != 0)
    Die(1, "cannot finish '%s': %s", path, strerror(errno));
  fprintf(stderr, "emu_shot: shot %s at frame %lu -> %s\n", name, frame, path);
}

int main(int argc, char **argv) {
  static struct mLogger logger = {.log = SilentLog};
  struct Op *ops;
  size_t nops;
  size_t i;
  struct mCore *core;
  unsigned width = 0, height = 0;
  color_t *buf;
  unsigned long frame = 0;
  unsigned shots = 0;
  const char *rom;
  const char *outdir;

  if (argc != 4)
    Die(2, "usage: emu_shot <rom> <script> <outdir>");
  rom = argv[1];
  outdir = argv[3];

  ops = malloc(sizeof(*ops) * MAX_OPS);
  if (ops == NULL)
    Die(1, "out of memory");
  nops = ParseScript(argv[2], ops, MAX_OPS);

  if (mkdir(outdir, 0777) != 0 && errno != EEXIST)
    Die(1, "cannot create outdir '%s': %s", outdir, strerror(errno));

  mLogSetDefaultLogger(&logger);

  core = mCoreFind(rom);
  if (core == NULL)
    Die(1, "no libmgba core accepts '%s'", rom);
  if (!core->init(core))
    Die(1, "core init failed");
  mCoreInitConfig(core, NULL);
  core->desiredVideoDimensions(core, &width, &height);
  if (width == 0 || height == 0) {
    width = SCREEN_W;
    height = SCREEN_H;
  }
  buf = calloc((size_t)width * height, sizeof(color_t));
  if (buf == NULL)
    Die(1, "out of memory for video buffer");
  core->setVideoBuffer(core, buf, width);

  if (!mCoreLoadFile(core, rom))
    Die(1, "cannot load ROM '%s'", rom);
  core->reset(core);

  for (i = 0; i < nops; i++) {
    const struct Op *op = &ops[i];
    unsigned long n;

    switch (op->kind) {
    case OP_WAIT:
      for (n = 0; n < op->count; n++)
        RunFrame(core, 0, &frame);
      break;
    case OP_HOLD:
      for (n = 0; n < op->count; n++)
        RunFrame(core, op->keys, &frame);
      break;
    case OP_PRESS:
    case OP_REPEAT: {
      unsigned rep;
      unsigned reps = op->kind == OP_PRESS ? 1 : op->count;
      for (rep = 0; rep < reps; rep++) {
        unsigned h;
        for (h = 0; h < op->hold; h++)
          RunFrame(core, op->keys, &frame);
        for (h = 0; h < op->after; h++)
          RunFrame(core, 0, &frame);
      }
      break;
    }
    case OP_SHOT:
      WriteShot(outdir, op->name, buf, width, height, frame);
      shots++;
      break;
    case OP_DUMP:
      WriteDump(core, outdir, op, frame);
      break;
    case OP_CARDS:
      WriteCards(core, outdir, op, frame);
      break;
    }
  }

  fprintf(stderr, "emu_shot: done, %lu frames, %u shots\n", frame, shots);
  core->deinit(core);
  free(buf);
  free(ops);
  return 0;
}
