#!/bin/bash
# Builds Wine for x86_64 macOS into $WORK/install. Needs mingw-w64, bison and build-deps.sh first.
# Compared with lith-wine: Apple's own clang, and no SDL, pcap, OpenCL and translations, which the game does not need.
set -euo pipefail
source "$(dirname "$0")/env.sh"
[ "$(uname -m)" = x86_64 ] || { echo "Run this in an x86_64 shell"; exit 1; }
bash "$REPO/scripts/patch-wine.sh"
brew="$(brew --prefix)"
export PATH="$brew/opt/bison/bin:$PATH"
export PKG_CONFIG_LIBDIR="$DEPS/lib/pkgconfig"
export CC="/usr/bin/clang -arch x86_64" CXX="/usr/bin/clang++ -arch x86_64"
export i386_CC=i686-w64-mingw32-gcc x86_64_CC=x86_64-w64-mingw32-gcc
export CPPFLAGS="-I$DEPS/include"
export MACOSX_DEPLOYMENT_TARGET=15.0
export CFLAGS="-O2 -Wno-deprecated-declarations -Wno-format"
export CROSSCFLAGS="-O2 -Wno-incompatible-pointer-types"
export LDFLAGS="-L$DEPS/lib -Wl,-headerpad_max_install_names -Wl,-rpath,@loader_path/../../"
export ac_cv_lib_soname_vulkan="" # makes Wine use MoltenVK directly
cp "$REPO/scripts/distversion.h" "$WORK/sources/wine/programs/winedbg/distversion.h"
mkdir -p "$WORK/build" && cd "$WORK/build"
"$WORK/sources/wine/configure" --build=x86_64-apple-darwin --prefix= --disable-tests --enable-win64 --enable-archs=i386,x86_64 \
  --with-coreaudio --with-cups --with-freetype --with-gnutls --with-mingw --with-pthread --with-unwind --with-vulkan \
  --without-alsa --without-capi --without-dbus --without-fontconfig --without-gettext --without-gettextpo --without-gphoto --without-gssapi \
  --without-gstreamer --without-inotify --without-krb5 --without-netapi --without-opencl --without-opengl --without-oss \
  --without-pcap --without-pulse --without-sane --without-sdl --without-udev --without-usb --without-v4l2 --without-x \
  || { tail -100 config.log; exit 1; }
grep -E 'SONAME_LIB(FREETYPE|GNUTLS|MOLTENVK|VULKAN)' include/config.h
make -j"$(sysctl -n hw.ncpu)" > make.log 2>&1 || { grep -nE 'error|Error' make.log | head -40; tail -60 make.log; exit 1; }
make install-image DESTDIR="$WORK/install" > install.log 2>&1 || { tail -60 install.log; exit 1; }
du -sh "$WORK/install"; ls "$WORK/install" "$WORK/install/bin"
