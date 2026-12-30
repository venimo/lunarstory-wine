# Third-party notices

Wine runs as a separate program; its source is unmodified apart from the generated `distversion.h` in `scripts/`.
DXVK is changed by `scripts/patch-dxvk.sh`.
A release of the runtime must include the exact source archive it was built from.

| Component | Licence | Source |
|---|---|---|
| Wine (CrossOver sources 26.2.0) | LGPL-2.1-or-later | https://media.codeweavers.com/pub/crossover/source/crossover-sources-26.2.0.tar.gz |
| DXVK (from the same archive) | zlib | https://github.com/doitsujin/dxvk |
| MoltenVK (built with patches/spirv-cross-alias-sampler.patch, a later SPIRV-Cross commit) | Apache-2.0 | https://github.com/KhronosGroup/MoltenVK |
| FreeType | FTL | https://freetype.org/ |
| GnuTLS, libtasn1 | LGPL-2.1-or-later | https://gnutls.org/ |
| Nettle, GMP, libunistring (inside GnuTLS) | LGPL-3.0-or-later / GPL-2.0-or-later | https://www.gnu.org/software/ |

The runtime contains `VERSIONS.txt` with the exact library versions and `licenses/` with the texts shipped by each package.
