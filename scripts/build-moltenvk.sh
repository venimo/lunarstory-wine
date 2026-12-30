#!/bin/bash
# Builds MoltenVK 1.4.2 with a later repair of SPIRV-Cross (commit d8f6641e): without it every Direct3D 9 shader that reads a picture is refused.
set -euo pipefail
source "$(dirname "$0")/env.sh"
src="$WORK/src/moltenvk-source"; cross="$WORK/src/spirv-cross"; out="$WORK/moltenvk"
mkdir -p "$WORK/src" "$out"; rm -rf "$src" "$cross"
get() { git init -q "$1"; git -C "$1" fetch -q --depth 1 "$2" "$3"; git -C "$1" -c advice.detachedHead=false checkout -q FETCH_HEAD; }
get "$src" https://github.com/KhronosGroup/MoltenVK db66022459ffb663aa2b50f6b018bc2e124f5edf
get "$cross" https://github.com/KhronosGroup/SPIRV-Cross "$(cat "$src/ExternalRevisions/SPIRV-Cross_repo_revision")"
git -C "$cross" apply "$REPO/patches/spirv-cross-alias-sampler.patch"
cd "$src"
./fetchDependencies --macos --spirv-cross-root "$cross" > fetch.log 2>&1 || { grep -n 'error' fetch.log | head -20; tail -40 fetch.log; exit 1; }
make macos > make.log 2>&1 || { grep -n 'error' make.log | head -20; tail -40 make.log; exit 1; }
lib="$(find Package/Release -path '*dynamic*' -name libMoltenVK.dylib | head -1)"
lipo -info "$lib"; lipo "$lib" -thin x86_64 -output "$out/libMoltenVK.dylib"
grep -q 'minos 1[0-5]' <(otool -l "$out/libMoltenVK.dylib"); ls -l "$out"
