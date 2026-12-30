#!/bin/bash
# Draws with the bundled DXVK through the bundled Wine and takes a screenshot.   graphics-test.sh <lunar-wine> <d3d9-test.exe> <picture folder> <icon.png>
set -uo pipefail
dir="$(cd "$1" && pwd)"; pictures="$3"; mkdir -p "$pictures"; t="$(mktemp -d)"; cp "$2" "$t/Test.exe"; cp "$dir/dxvk/d3d9.dll" "$t/"
export WINEPREFIX="$t/prefix" WINEDEBUG=err+all,fixme-all DYLD_FALLBACK_LIBRARY_PATH="$dir/lib:/usr/lib" DXVK_LOG_LEVEL=warn DXVK_LOG_PATH=none MVK_CONFIG_LOG_LEVEL=1 WINEDLLPATH="$dir/lib/wine"
cp "$dir/bin/wineloader" "$dir/bin/DockName" # the name in the Dock is the name of this file
WINEDLLOVERRIDES="mscoree,mshtml=" "$dir/bin/wineloader" wineboot -i >/dev/null 2>&1; "$dir/bin/wineserver" -w
cp "$4" "$WINEPREFIX/drive_c/icon.png"; export APP_ICON_PNG='C:\icon.png'
cd "$t"; export WINEDLLOVERRIDES="mscoree,mshtml=;d3d9=n"
run() { # <argument buffers 0/1> <seconds>
  echo "== Metal argument buffers: $1 =="
  MVK_CONFIG_USE_METAL_ARGUMENT_BUFFERS=$1 "$dir/bin/DockName" Test.exe "$2" > "out$1.txt" 2>&1 & local p=$!
  for i in $(seq 60); do
    kill -0 $p 2>/dev/null || break
    grep -q '^shadow' "out$1.txt" && [ -z "${shot:-}" ] && [ "$1" = 0 ] && { shot=1; sleep 4; screencapture -x "$pictures/screen.png"; ps -axo command | grep -iE 'DockName|Test.exe' | grep -v grep
      osascript -e 'tell application "System Events" to get name of every process whose background only is false' 2>&1; lsappinfo list 2>/dev/null | grep -iE -A6 'DockName|wine|Test' | head -30; }
    sleep 1
  done
  "$dir/bin/wineserver" -k 2>/dev/null; cat "out$1.txt" | cut -c1-300 | head -60; echo
}
run 1 0; run 0 12
rm "$dir/bin/DockName"
grep -q D3D9_OK out0.txt
