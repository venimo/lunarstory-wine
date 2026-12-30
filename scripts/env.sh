# Shared settings. Source this file; WORK may be set beforehand.
export CX_VERSION=26.2.0
export CX_SHA256=3846ae094dd49c073467bb2b5e6e17d5bacaebcfab4b6dd2af3f132c64cad6cf
export CX_URL="https://media.codeweavers.com/pub/crossover/source/crossover-sources-$CX_VERSION.tar.gz"
export REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export WORK="${WORK:-$REPO/work}"
export DEPS="$WORK/deps"
mkdir -p "$WORK"
