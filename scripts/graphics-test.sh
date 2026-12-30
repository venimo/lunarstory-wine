#!/bin/bash
# Draws with the bundled DXVK through the bundled Wine.   graphics-test.sh <lunar-wine> <d3d9-test.exe>
set -uo pipefail
dir="$(cd "$1" && pwd)"; t="$(mktemp -d)"; cp "$2" "$t/test.exe"; cp "$dir/dxvk/d3d9.dll" "$t/"
export WINEPREFIX="$t/prefix" WINEDEBUG=err+all,fixme-all DYLD_FALLBACK_LIBRARY_PATH="$dir/lib:/usr/lib" DXVK_LOG_LEVEL=info DXVK_LOG_PATH=none MVK_CONFIG_LOG_LEVEL=1
WINEDLLOVERRIDES="mscoree,mshtml=" "$dir/bin/wineloader" wineboot -i >/dev/null 2>&1; "$dir/bin/wineserver" -w
cd "$t"; export WINEDLLOVERRIDES="mscoree,mshtml=;d3d9=n"
"$dir/bin/wineloader" test.exe > out.txt 2>&1 & p=$!
for _ in $(seq 60); do kill -0 $p 2>/dev/null || break; sleep 1; done; "$dir/bin/wineserver" -k 2>/dev/null
cat out.txt; grep -q D3D9_OK out.txt
