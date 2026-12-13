# Dependency provenance and redistribution gate

Research checked 2026-12-13. This matrix records source leads, not clearance for exact binaries.

| Component | Version lead | Source / evidence | Remaining action |
| --- | --- | --- | --- |
| OpenRGB | release_1.1, pinned 8e16de27858cf2be6af54a33ce003df74cb9fd3e | https://gitlab.com/CalcProgrammer1/OpenRGB/-/tree/release_1.1 | Preserve GPL-2.0-or-later grants, notices and corresponding source |
| Qt | 6.8.3 | https://doc.qt.io/qt-6.8/licensing.html | Match deployed modules, exact source, SBOM, notices and LGPL/GPL obligations |
| PawnIO modules | 0.2.11 per upstream tree history | https://github.com/namazso/PawnIO.Modules | Compare exact module hashes to release assets, include source and LGPL notices |
| PawnIOLib | Unknown exact revision | https://github.com/namazso/PawnIO | Match library hash, source and binary distribution terms |
| PawnIO driver | Separate installation | https://pawnio.eu/ | Do not bundle driver; signed binary terms differ from source |
| libusb | 1.0.27 per OpenRGB.pro | https://github.com/libusb/libusb/tree/v1.0.27 | Verify exact DLL provenance, source and LGPL-2.1 obligations |
| HIDAPI-hotplug | 0.15.0 lead from upstream history | https://codeberg.org/OpenRGB/hidapi-hotplug | Verify exact fork revision, selected license and DLL provenance |
| Mbed TLS | 3.2.1 per OpenRGB.pro | https://github.com/Mbed-TLS/mbedtls/tree/v3.2.1 | Check exact tag license and static library build provenance; do not assume current dual license applies |
| Other dependencies | Pending | Actual binary inventory and upstream build inputs | Include static libraries, headers, embedded assets and runtime components |

## Distribution decisions
- Driver and Effects Plugin remain separate official downloads.
- Preserve dynamic Qt library replacement ability; no restrictions on lawful modification.
- Use Qt 6.8 SBOM and actual runtime inventory together; neither alone proves compliance.
- No binary or FullSource publication until provenance, license texts, corresponding source and redistribution rights are checked.
- A source-only overlay release may be assessed independently because it contains no bundled upstream prebuilt libraries. Review the entire repository history before changing visibility.

## Verified source-tag license texts
Mbed TLS v3.2.1 LICENSE is Apache-2.0; libusb v1.0.27 and PawnIO.Modules 0.2.11 COPYING are LGPL 2.1 texts. HIDAPI-hotplug 0.15.0 offers GPLv3, BSD-style or original HIDAPI terms. Verbatim copies are in LICENSES/. Exact binary matching and additional notices remain pending. Apache-2.0 is not compatible with GPLv2-only; verify the entire combined application can be distributed under GPLv3-compatible terms before release.

Qt license texts verified directly at https://github.com/qt/qtbase/tree/v6.8.3/LICENSES and LGPLv3 at https://github.com/qt/qt5compat/tree/v6.8.3/LICENSES. Included in LICENSES/. Build packaging now copies the directory into the runtime. Module-specific copyright and third-party notices, exact source and actual binary matching remain open.

## Actual artifact audit
See [BINARY-AUDIT.md](BINARY-AUDIT.md). Nine runtime binaries match upstream prebuilt inputs; 13 Qt DLLs and two DirectX DLLs require separate provenance review. Do not treat source-tag licenses as clearance for the exact distributed binaries.

## Qt source collection
Official 6.8.3 archives for qtbase, qtsvg and qt5compat: https://download.qt.io/archive/qt/6.8/6.8.3/submodules/. Collect-QtSource.ps1 downloads these, verifies published SHA256 sidecars and collects installed Qt SBOM if available. Source collection is not yet validated in CI. See https://www.qt.io/blog/qt-6.8-software-bill-of-materials.
PawnIO author documentation distinguishes proprietary signed binary editions from LGPL source library: https://github.com/namazso/PawnIO.Modules/wiki/Using-PawnIO-Modules . Do not infer standalone DLL redistribution permission from installer permission. Obtain exact library provenance or explicit permission. DXC SDK redistribution remains unresolved; assess a tested no-DXC package separately.
