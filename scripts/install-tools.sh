#!/bin/bash
# The Windows compiler and bison, ready-made. Their own dependencies already come with GitHub's Mac;
# letting Homebrew update those would build them from source for hours, because it no longer supports Intel.
set -euo pipefail
export HOMEBREW_NO_AUTO_UPDATE=1 HOMEBREW_NO_INSTALL_UPGRADE=1 HOMEBREW_NO_INSTALLED_DEPENDENTS_CHECK=1 HOMEBREW_NO_INSTALL_CLEANUP=1
brew install --force-bottle --ignore-dependencies bison mingw-w64
t="$(mktemp -d)"; echo '#include <windows.h>
int main(void) { MessageBoxA(0, "a", "b", 0); return 0; }' > "$t/a.c"
for cpu in i686 x86_64; do "$cpu-w64-mingw32-gcc" -O2 "$t/a.c" -o "$t/$cpu.exe" -luser32; file "$t/$cpu.exe"; done
"$(brew --prefix)/opt/bison/bin/bison" --version | head -1
