#!/bin/bash
# Makes a movable runtime: Wine, its libraries (in lib/, next to lib/wine) and DXVK.
set -euo pipefail
source "$(dirname "$0")/env.sh"
out="$WORK/bundle/lunar-wine"; rm -rf "$WORK/bundle"; mkdir -p "$out/licenses" "$out/dxvk"
cp -R "$WORK/install/." "$out/"
rm -rf "$out/include" "$out/share/man" "$out/share/applications"
cp "$WORK/dxvk/"* "$out/dxvk/"
[ ! -f "$WORK/winemac/winemac.drv" ] || cp "$WORK/winemac/winemac.drv" "$out/lib/wine/x86_64-windows/winemac.drv"
own() { otool -L "$1" | awk 'NR>1{print $1}' | grep -E "work/deps/|^/usr/local/|^/opt/" || true; }
add() { # libraries keep the name other libraries ask for, so no symlinks are needed
  local name dep; name="$(basename "$1")"
  [ -f "$out/lib/$name" ] && return 0
  cp -L "$DEPS/lib/$name" "$out/lib/$name"; chmod u+w "$out/lib/$name"
  for dep in $(own "$DEPS/lib/$name"); do add "$dep"; done
}
for name in libfreetype.6.dylib libgnutls.30.dylib libMoltenVK.dylib; do add "$name"; done
for lib in "$out"/lib/*.dylib; do
  for dep in $(own "$lib"); do install_name_tool -change "$dep" "@loader_path/$(basename "$dep")" "$lib" 2>/dev/null; done
  install_name_tool -id "@rpath/$(basename "$lib")" "$lib" 2>/dev/null
  codesign -f -s - "$lib"
done
cp "$DEPS/licenses/"* "$REPO/THIRD-PARTY-NOTICES.md" "$REPO"/LICENSES/*.txt "$out/licenses/"
{ echo "crossover-sources $CX_VERSION $CX_SHA256 $CX_URL"; cat "$DEPS/VERSIONS.txt"; } | tee "$out/VERSIONS.txt"
ls "$out/lib"
echo "== still pointing outside the runtime (must be empty) =="
find "$out" -type f \( -name '*.dylib' -o -name '*.so' -o -path '*/bin/*' \) | while read -r f; do own "$f" | sed "s#^#$(basename "$f"): #"; done | tee "$WORK/leftover.txt"
[ ! -s "$WORK/leftover.txt" ]
