This repository does not contains assets or any files from the game. You need to provide your own copy of the PAL disc SLES-52568.

## Build (Linux)

You will need:

- glibc 2.39, libstdc++ 14.2.0, cmake 3.21+, ninja, python3
- [devkitPro](https://devkitpro.org/wiki/Getting_Started) in `/opt/devkitpro`, via `sudo dkp-pacman -S --needed switch-dev devkitA64 switch-sdl2 switch-ffmpeg`: devkitA64 r29.2, libnx 4.12.0, deko3d 0.5.0, uam 1.1.0, switch-sdl2 2.28.5, switch-ffmpeg 7.1
- [wasi-sdk 24.0](https://github.com/WebAssembly/wasi-sdk/releases/tag/wasi-sdk-24) and [wabt 1.0.42](https://github.com/WebAssembly/wabt/releases/tag/1.0.42), Linux x86_64 archives, next to this folder

Then, from this folder:

```
mkdir -p tools/toolchain/wasi-sdk tools/toolchain/wabt
tar -xzf ../wasi-sdk-24.0-x86_64-linux.tar.gz -C tools/toolchain/wasi-sdk --strip-components=1
tar -xzf ../wabt-1.0.42-linux-x64.tar.gz -C tools/toolchain/wabt --strip-components=1
bash build.sh
```

`build.sh` creates `out/switch/reNsanity/reNsanity.nro` and checks its SHA-256, the one expected with these versions:

```
0eaf5b8b6dafb33cff58d99bde07c1c1a7b2fd79c93d2cb6e8d66f0ec35e4721
```

## Install

Copy `out/switch` to the root of the SD card, put your disc image at `/switch/reNsanity/game.iso` and start reNsanity from the Homebrew Menu.

## Hardware profile

| | Handheld | Docked |
|---|---|---|
| Output | 1280×720 | 1920×1080 |
| Internal rendering | 720×720 (1.41× PS2) | 1080×1080 (2.11× PS2) |
| FPS (stable) | 60, vsync | 60, vsync |
| CPU | 1020 MHz | 1020 MHz |
| GPU | 384 MHz | 768 MHz |
| Memory | 1331.2 MHz | 1600 MHz |

## Credits

Thanks to:

- the TwinsanityEvolved contributors for [TwinsanityEvolved](https://github.com/menaman123/TwinsanityEvolved), MIT License (`LICENSES/TwinsanityEvolved-MIT.txt`), and the NativeEE contributors for NativeEE, MIT License (`engine/LICENSE`);
- Smartkin for [twinsanity-reversed](https://github.com/Smartkin/twinsanity-reversed), used with permission;
- the [WABT](https://github.com/WebAssembly/wabt) authors: `tools/w2c_call_indirect.py` and `tools/w2c_unchecked.py` contain fragments of the wasm2c template, Apache License 2.0 (`LICENSES/WABT-Apache-2.0.txt`);
- the [libnx](https://github.com/switchbrew/libnx) authors: the heap setup in `runner/te_switch.cpp` starts from libnx's, ISC License (`LICENSES/libnx-ISC.txt`);
- the University of California, Berkeley: `game/src/ps2/libc.cpp` follows 4.4BSD's `qsort` as the game has it, BSD 3-Clause License (`LICENSES/4.4BSD-qsort-BSD-3-Clause.txt`);
- Sun Microsystems and Cygnus Support: `game/src/ps2/libm.cpp` follows fdlibm's `expf` as the game has it (`LICENSES/fdlibm-Sun.txt`);
- Doug Lea: `game/src/ps2/malloc.cpp` follows his malloc 2.6.4 as the game has it, public domain.
