# Setup

Requirements:

- `baserom.gba` — a clean retail dump in the repo root (never committed).
  Expected sha1: `dad3aa7dd470c9b475236fed2ea867b04ab1b089`.
- `arm-none-eabi-*` toolchain (devkitARM, or on Debian/Ubuntu the
  `gcc-arm-none-eabi` and `binutils-arm-none-eabi` packages).
- `libpng`/`zlib` dev headers for `tools/gbagfx` (`libpng-dev`).
- Python 3.
- agbcc, installed into `tools/agbcc/`. From the repository root:

  ```bash
  git clone https://github.com/pret/agbcc ../agbcc
  cd ../agbcc && ./build.sh && ./install.sh ../ygodm8
  ```

Build + verify:

```bash
make            # builds tools, converts graphics, links ygodm8.gba
make compare    # clean rebuild + sha1 must print: ygodm8.gba: OK
make MODS=1     # mods on: ygodm8_mods.gba (see docs/mods.md)
```
