#!/bin/bash
# Makes a movable runtime: Wine, its libraries (in lib/, next to lib/wine) and DXVK.
set -euo pipefail
source "$(dirname "$0")/env.sh"
out="$WORK/bundle/lunar-wine"; rm -rf "$WORK/bundle"; mkdir -p "$out/licenses" "$out/dxvk"
brew="$(brew --prefix)"
cp -R "$WORK/install/." "$out/"
rm -rf "$out/include" "$out/share/man" "$out/share/applications"
cp "$WORK/dxvk/"* "$out/dxvk/"

deps() { otool -L "$1" | awk 'NR>1{print $1}' | grep "^$brew/" || true; }
# Libraries keep the name other libraries ask for, so no symlinks are needed.
add() {
  local wanted="$1" name dep cellar formula
  name="$(basename "$wanted")"
  [ -f "$out/lib/$name" ] && return 0
  cp -L "$wanted" "$out/lib/$name"; chmod u+w "$out/lib/$name"
  cellar="$(python3 -c 'import os,sys;print(os.path.realpath(sys.argv[1]))' "$wanted")"
  formula="$(echo "$cellar" | sed -E 's#.*/Cellar/([^/]+)/([^/]+)/.*#\1 \2#')"
  echo "$name $formula" >> "$out/VERSIONS.txt"
  local root; root="$(echo "$cellar" | sed -E 's#(.*/Cellar/[^/]+/[^/]+)/.*#\1#')"
  for f in "$root"/LICENSE* "$root"/COPYING*; do [ -f "$f" ] && cp "$f" "$out/licenses/${formula%% *}-$(basename "$f")"; done
  for dep in $(deps "$wanted"); do add "$dep"; done
}
add "$brew/opt/freetype/lib/libfreetype.6.dylib"
add "$brew/opt/gnutls/lib/libgnutls.30.dylib"
add "$brew/opt/molten-vk/lib/libMoltenVK.dylib"
for lib in "$out"/lib/*.dylib; do
  for dep in $(deps "$lib"); do install_name_tool -change "$dep" "@loader_path/$(basename "$dep")" "$lib" 2>/dev/null; done
  install_name_tool -id "@rpath/$(basename "$lib")" "$lib" 2>/dev/null
  codesign -f -s - "$lib"
done
cp "$REPO/THIRD-PARTY-NOTICES.md" "$REPO"/LICENSES/*.txt "$out/licenses/"
echo "crossover-sources $CX_VERSION $CX_SHA256" >> "$out/VERSIONS.txt"
sort -o "$out/VERSIONS.txt" "$out/VERSIONS.txt"; cat "$out/VERSIONS.txt"
echo "== still pointing at Homebrew (must be empty) =="
find "$out" -type f \( -name '*.dylib' -o -name '*.so' -o -path '*/bin/*' \) | while read -r f; do deps "$f" | sed "s#^#$(basename "$f"): #"; done | tee "$WORK/leftover.txt"
[ ! -s "$WORK/leftover.txt" ]
