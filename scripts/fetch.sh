#!/bin/bash
# Downloads and checks the source archive, then unpacks the given parts (e.g. sources/wine).
set -euo pipefail
source "$(dirname "$0")/env.sh"
archive="$WORK/crossover-sources-$CX_VERSION.tar.gz"
[ -f "$archive" ] || curl -fsSL --retry 3 -o "$archive" "$CX_URL"
echo "$CX_SHA256  $archive" | shasum -a 256 -c -
tar xzf "$archive" -C "$WORK" "$@"
