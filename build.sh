#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"

export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"

missing=()
for tool in cmake ninja python3; do
  command -v "$tool" >/dev/null 2>&1 || missing+=("$tool")
done
for file in "$DEVKITPRO/cmake/Switch.cmake" tools/toolchain/wasi-sdk/bin/clang++ tools/toolchain/wabt/bin/wasm2c; do
  [ -e "$file" ] || missing+=("$file")
done
if [ ${#missing[@]} -gt 0 ]; then
  printf 'build.sh: missing %s (see README.md)\n' "${missing[@]}" >&2
  exit 1
fi

export PATH="$DEVKITPRO/devkitA64/bin:$DEVKITPRO/tools/bin:$PATH"
cmake -S . -B build -G Ninja
cmake --build build
mkdir -p out/switch/reNsanity
cp build/reNsanity.nro out/switch/reNsanity/reNsanity.nro
expected=0eaf5b8b6dafb33cff58d99bde07c1c1a7b2fd79c93d2cb6e8d66f0ec35e4721
actual=$(sha256sum out/switch/reNsanity/reNsanity.nro | cut -d' ' -f1)
if [ "$actual" = "$expected" ]; then
  echo "build.sh: reNsanity.nro SHA-256 OK ($expected)"
else
  echo "build.sh: reNsanity.nro SHA-256 is $actual, expected $expected (see README.md)" >&2
fi
echo "build.sh: copy out/switch to the root of the SD card and put your PAL disc image at /switch/reNsanity/game.iso"
