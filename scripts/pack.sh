#!/bin/bash
set -euo pipefail
source "$(dirname "$0")/env.sh"
cd "$WORK/bundle"
tar cJf "$WORK/lunar-wine-macos.tar.xz" lunar-wine
ls -l "$WORK/lunar-wine-macos.tar.xz"; shasum -a 256 "$WORK/lunar-wine-macos.tar.xz"
