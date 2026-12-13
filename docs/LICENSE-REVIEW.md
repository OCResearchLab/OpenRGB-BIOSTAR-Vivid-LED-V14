# Dependency license review — 2026-12-12

RC1 and RC2 CI builds succeeded. RC2 artifact 16629014274 is private and not cleared for redistribution.

- OpenRGB: upstream release_1.1 at 8e16de27858cf2be6af54a33ce003df74cb9fd3e. Upstream describes GPL-2.0-or-later in its SPDX correction; retain notices and check all actual linked components before selecting GPL version for distribution.
- Qt 6.8.3: https://doc.qt.io/qt-6.8/licensing.html and https://www.qt.io/development/open-source-lgpl-obligations . Actual module list, exact source and notices, applicable LGPL/GPL terms and replacement rights still required.
- PawnIO: https://pawnio.eu/ distinguishes official signed, unrestricted and source distributions. Driver installer is separate. Library source https://github.com/namazso/PawnIO/blob/master/PawnIOLib/PawnIOLib.cpp is LGPL-2.1-or-later; modules license https://github.com/namazso/PawnIO.Modules/blob/main/COPYING . Verify exact binary revisions and redistribution grants; do not infer official signed driver permissions from source license.
- libusb, HIDAPI-hotplug, Mbed TLS and all other dependencies: exact provenance and license/source review pending.
- FullSource archive includes upstream tracked prebuilt dependencies, so it too remains private pending review.

Next: inventory actual artifact, map every binary/static dependency to source and terms, and test a clean rebuild from extracted FullSource. No public binary release or compliance certification yet.

## Automated evidence
The next private CI run exports BINARY-INVENTORY.csv with paths, hashes, sizes and version metadata of packaged executable/library/module files, and runs an independent source archive rebuild on a fresh Windows runner. The inventory is evidence for provenance review, not a license grant; static dependencies must still be checked separately.
