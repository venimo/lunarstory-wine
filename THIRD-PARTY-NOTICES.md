# Third-party notices

Wine runs as a separate program; its source is unmodified apart from the generated `distversion.h` in `scripts/`.
A release of the runtime must include the exact source archive it was built from.

| Component | Licence | Source |
|---|---|---|
| Wine (CrossOver sources 26.2.0) | LGPL-2.1-or-later | https://media.codeweavers.com/pub/crossover/source/crossover-sources-26.2.0.tar.gz |
| DXVK (from the same archive) | zlib | https://github.com/doitsujin/dxvk |
| MoltenVK | Apache-2.0 | https://github.com/KhronosGroup/MoltenVK |
| FreeType | FTL | https://freetype.org/ |
| libpng | libpng | http://www.libpng.org/pub/png/libpng.html |
| GnuTLS, libtasn1, gettext (libintl) | LGPL-2.1-or-later | https://gnutls.org/ |
| Nettle, GMP, libidn2, libunistring | LGPL-3.0-or-later / GPL-2.0-or-later | https://www.gnu.org/software/ |
| p11-kit | BSD-3-Clause | https://p11-glue.github.io/p11-glue/ |

The runtime contains `VERSIONS.txt` with the exact library versions and `licenses/` with the texts shipped by each package.
