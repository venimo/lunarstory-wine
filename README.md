# lunarstory-wine

Build recipe for the Wine runtime used to run a Windows game on Apple Silicon Macs (through Rosetta 2).
Build scripts and licence notices only: no game files, no launcher.

- Wine: CodeWeavers' published CrossOver sources 26.2.0 (Wine 11.0), target x86_64.
- DXVK: `d3d9.dll`, built from the DXVK tree in the same source archive.
- FreeType, GMP, Nettle and GnuTLS from their official sources, MoltenVK from its official release (`scripts/build-deps.sh`).

`.github/workflows/build.yml` is the complete procedure; every step also runs by hand on an Intel Mac
(or in an x86_64 shell on Apple Silicon). `scripts/env.sh` pins the source archive by SHA-256.

The build scripts are adapted from [LithMS/lith-wine](https://github.com/LithMS/lith-wine) (MIT), itself based on
[neptuwunium/wine-cx-build](https://github.com/neptuwunium/wine-cx-build). See `LICENSE`.
The binaries fall under the licences in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).
