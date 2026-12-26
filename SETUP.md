# Setup (decomp branch)

Requirements:

- `baserom.gba` — a clean retail dump in the repo root (never committed).
  Expected sha1: `dad3aa7dd470c9b475236fed2ea867b04ab1b089`.
- `arm-none-eabi-*` toolchain (devkitARM or system packages).
- agbcc in `tools/agbcc/` (tracked sources; build with `tools/agbcc/build.sh`
  if `tools/agbcc/bin/agbcc` is missing — the binaries are gitignored).
- `libpng`/`zlib` dev headers for `tools/gbagfx`.

Build + verify:

```bash
make            # builds tools, converts graphics, links ygodm8.gba
make compare    # clean rebuild + sha1 must print: ygodm8.gba: OK
```
