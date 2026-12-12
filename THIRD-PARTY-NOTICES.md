# Third-party review (pre-release)

This is an inventory for compliance work, not a completed redistribution clearance or substitute for license texts.

| Component | Build input | Review |
| --- | --- | --- |
| OpenRGB | release_1.1 | GPL v2 text verified; check file-level version grants and exact corresponding source |
| Qt | 6.8.3 MSVC x64, Qt5Compat | Identify actual deployed modules, license options, source and LGPL/GPL obligations |
| PawnIOLib and PawnIO modules | Prebuilt upstream dependency files | Verify exact source revisions, licenses and binary redistribution conditions |
| libusb | upstream 1.0.27 | Verify exact binary provenance and LGPL obligations |
| hidapi-hotplug | upstream prebuilt dependency | Verify fork revision, selected license and notices |
| Mbed TLS | upstream 3.2.1 | Verify selected licensing terms, source provenance and GPL compatibility |
| Other runtime dependencies | windeployqt output | Inventory actual files and applicable notices |

PawnIO driver and Effects Plugin are intended for separate official installation, not bundled installers. PawnIO library and modules are currently copied by upstream build rules and still require review. Do not assume that presence in upstream repository grants unrestricted redistribution.

Sources for further verification:
- https://www.gnu.org/licenses/old-licenses/gpl-2.0.html
- https://www.qt.io/licensing/open-source-lgpl-obligations
- https://pawnio.eu/
- https://github.com/CalcProgrammer1/OpenRGB/tree/release_1.1

Public binary release is blocked until exact artifacts, compatible licensing terms, corresponding source and notices are verified.
