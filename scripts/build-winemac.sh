#!/bin/bash
# Builds only the Windows half of the Mac driver (winemac.drv), on Linux. Needs mingw-w64, bison and flex.
set -euo pipefail
source "$(dirname "$0")/env.sh"
cp "$REPO/scripts/distversion.h" "$WORK/sources/wine/programs/winedbg/distversion.h"
mkdir -p "$WORK/build-winemac" "$WORK/winemac" && cd "$WORK/build-winemac"
export x86_64_CC=x86_64-w64-mingw32-gcc CROSSCFLAGS="-O2 -Wno-incompatible-pointer-types" enable_winemac_drv=yes
"$WORK/sources/wine/configure" --disable-tests --enable-win64 --enable-archs=x86_64 --with-mingw --without-x --without-freetype --without-gnutls > configure.log 2>&1 || { tail -50 configure.log; exit 1; }
make -j"$(nproc)" dlls/winemac.drv/x86_64-windows/winemac.drv > make.log 2>&1 || { grep -nE 'error|Error|No rule' make.log | head -30; tail -20 make.log; exit 1; }
x86_64-w64-mingw32-strip --strip-debug -o "$WORK/winemac/winemac.drv" dlls/winemac.drv/x86_64-windows/winemac.drv
"$WORK/build-winemac/tools/winebuild/winebuild" --builtin "$WORK/winemac/winemac.drv"
ls -l "$WORK/winemac"
