#!/bin/bash
# Starts the movable runtime from another place, with Homebrew's libraries out of reach.
set -euo pipefail
dir="$(cd "$1" && pwd)"
export WINEPREFIX="$(mktemp -d)/prefix" WINEDEBUG=err+all,fixme-all WINEDLLOVERRIDES="mscoree,mshtml="
export DYLD_FALLBACK_LIBRARY_PATH="$dir/lib:/usr/lib"
wine="$dir/bin/wineloader"; [ -x "$wine" ] || wine="$dir/bin/wine"
file "$wine"
"$wine" wineboot -i
"$dir/bin/wineserver" -w
"$wine" cmd /c ver | tee ver.txt
grep -q Windows ver.txt
[ -f "$WINEPREFIX/drive_c/windows/system32/kernel32.dll" ]
echo "== libraries Wine really loads =="
WINEDEBUG=+module "$wine" cmd /c exit 0 >/dev/null 2>&1 || true
DYLD_PRINT_LIBRARIES=1 "$wine" notepad >load.txt 2>&1 & sleep 25; "$dir/bin/wineserver" -k || true
grep -oE '[^ ]*(freetype|gnutls|MoltenVK)[^ ]*dylib' load.txt | sort -u || true
echo SMOKE_OK
