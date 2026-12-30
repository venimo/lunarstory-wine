#!/bin/bash
# Builds only d3d9.dll (64-bit). Needs mingw-w64, meson, ninja and glslang.
set -euo pipefail
source "$(dirname "$0")/env.sh"
cd "$WORK/sources/dxvk"
rm -rf "$WORK/dxvk-build"
meson setup "$WORK/dxvk-build" --cross-file build-win64.txt --buildtype release --strip \
  -Denable_dxgi=false -Denable_d3d10=false -Denable_d3d11=false -Dcpp_args="-include cstdint"
ninja -C "$WORK/dxvk-build"
mkdir -p "$WORK/dxvk"
cp "$WORK/dxvk-build/src/d3d9/d3d9.dll" LICENSE "$WORK/dxvk/"
x86_64-w64-mingw32-strip "$WORK/dxvk/d3d9.dll"
ls -l "$WORK/dxvk"
