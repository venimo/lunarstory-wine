#!/bin/bash
# The few libraries Wine loads, from their official sources into $WORK/deps. Homebrew no longer has all of them ready-made for Intel.
set -euo pipefail
source "$(dirname "$0")/env.sh"
export MACOSX_DEPLOYMENT_TARGET=15.0 CC="/usr/bin/clang -arch x86_64" CXX="/usr/bin/clang++ -arch x86_64" CFLAGS=-O2
export PKG_CONFIG_LIBDIR="$DEPS/lib/pkgconfig" CPPFLAGS="-I$DEPS/include" LDFLAGS="-L$DEPS/lib -Wl,-headerpad_max_install_names"
mkdir -p "$DEPS/lib" "$DEPS/licenses" "$WORK/src"; : > "$DEPS/VERSIONS.txt"
get() { # name version sha256 url...
  local name=$1 version=$2 sha=$3 file="$WORK/src/$1-$2.tar"; shift 3
  for url in "$@"; do curl -fsSL --retry 2 --max-time 240 -o "$file" "$url" && echo "$sha  $file" | shasum -a 256 -c - && break; rm -f "$file"; done
  [ -f "$file" ]; tar xf "$file" -C "$WORK/src"; echo "$name $version $sha $1" >> "$DEPS/VERSIONS.txt"
}
build() { # name-version configure-flags...
  local dir="$WORK/src/$1"; shift; cd "$dir"
  { ./configure --prefix="$DEPS" --disable-static --enable-shared "$@" && make -j"$(sysctl -n hw.ncpu)" && make install; } > build.log 2>&1 || { tail -70 build.log; exit 1; }
  for f in COPYING* LICENSE* docs/FTL.TXT; do [ -f "$f" ] && cp "$f" "$DEPS/licenses/$(basename "$dir")-$(basename "$f")"; done; echo "built $(basename "$dir")"
}
get freetype 2.15.0 93cd47eb719c325107f2d3cf087d06299e944c3b48a40b55537302304dea1dd5 https://downloads.sourceforge.net/project/freetype/freetype2/2.15.0/freetype-2.15.0.tar.xz https://download.savannah.gnu.org/releases/freetype/freetype-2.15.0.tar.xz
get gmp 6.3.0 a3c2b80201b89e68616f4ad30bc66aee4927c3ce50e33929ca819d5c43538898 https://ftpmirror.gnu.org/gmp/gmp-6.3.0.tar.xz https://ftp.gnu.org/gnu/gmp/gmp-6.3.0.tar.xz
get nettle 4.0 3addbc00da01846b232fb3bc453538ea5468da43033f21bb345cb1e9073f5094 https://ftpmirror.gnu.org/nettle/nettle-4.0.tar.gz https://ftp.gnu.org/gnu/nettle/nettle-4.0.tar.gz
get libtasn1 4.21.0 1d8a444a223cc5464240777346e125de51d8e6abf0b8bac742ac84609167dc87 https://ftpmirror.gnu.org/libtasn1/libtasn1-4.21.0.tar.gz https://ftp.gnu.org/gnu/libtasn1/libtasn1-4.21.0.tar.gz
get gnutls 3.8.14 7e2d258071f5db9620aa7ff34259331d004f7beafa3eb18560cfaf60acfbf02a https://www.gnupg.org/ftp/gcrypt/gnutls/v3.8/gnutls-3.8.14.tar.xz
get moltenvk 1.4.2 f95765a6229cb7b915990a2890ce12ebe36a730b021545d3d52ae69ce4c4024e https://github.com/KhronosGroup/MoltenVK/releases/download/v1.4.2/MoltenVK-macos.tar
build freetype-2.15.0 --with-zlib=no --with-bzip2=no --with-png=no --with-harfbuzz=no --with-brotli=no
build gmp-6.3.0 --enable-fat --build=x86_64-apple-darwin
build nettle-4.0 --enable-fat --disable-documentation --disable-openssl
build libtasn1-4.21.0 --disable-doc
build gnutls-3.8.14 --disable-doc --disable-tools --disable-tests --disable-cxx --disable-nls --disable-libdane --with-included-unistring \
  --without-p11-kit --without-idn --without-tpm --without-tpm2 --without-brotli --without-zstd --without-zlib
cd "$WORK/src"
lib="$(find . -path '*dynamic*' -name libMoltenVK.dylib | head -1)"; lipo "$lib" -thin x86_64 -output "$DEPS/lib/libMoltenVK.dylib"
cp "$(find . -ipath '*moltenvk*' -name LICENSE | head -1)" "$DEPS/licenses/moltenvk-LICENSE"
ls -l "$DEPS/lib"/*.dylib; cat "$DEPS/VERSIONS.txt"
