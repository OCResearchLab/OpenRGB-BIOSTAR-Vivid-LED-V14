# Binary audit — 2026-12-13

GitHub Actions build 7, artifact 16666405476, commit 0fb2bc0bd29434583b1605fa14e263ee476fcddc. Both original build and independent source rebuild succeeded.

## Integrity verified against actual downloaded bytes

| File | SHA256 |
| --- | --- |
| Outer Actions artifact ZIP | 23117a80c1f776e68fb1a30f30661ed0df4fc9077d3c3a07849c7fd200e901c7 |
| FullSource ZIP | eea8e43d50214386dac27eaf2d1b7d161b4a8d1045b421aa89e6cb49120433e2 |
| Windows x64 ZIP | e8635142a464efc0e8bbf191019b91732edbe3e997f4d1d4349e2e3968d4e423 |

The two inner archive hashes match SHA256SUMS.txt. Manifest pins OpenRGB 8e16de27858cf2be6af54a33ce003df74cb9fd3e and Qt 6.8.3.

## Runtime inventory

25 executable/library/module files: OpenRGB.exe; 13 Qt DLLs (Core, Core5Compat, Gui, OpenGL, Svg, Widgets, SVG icon engine, GIF/ICO/JPEG/SVG image plugins, Windows platform and modern Windows style); PawnIOLib and six modules; libusb, HIDAPI-hotplug; dxcompiler.dll and dxil.dll.

Nine runtime files match the bytes of prebuilt dependencies in the corresponding upstream tree: PawnIOLib.dll, LedsValve.bin, LpcIO.bin, SmbusI801.bin, SmbusIntelSkylakeIMC.bin, SmbusNCT6793.bin, SmbusPIIX4.bin, libusb-1.0.dll, hidapi-hotplug.dll.

This establishes matching upstream build inputs, not original vendor redistribution authorization. PawnIO modules source tag 0.2.11 has LGPLv2.1 text; exact release asset matching is still open. PawnIOLib exact source revision remains open.

Qt DLLs report 6.8.3.0; qtbase, qt5compat and qtsvg are corresponding source leads. Actual third-party SBOM/notices and exact source provenance must be included as required. See https://doc.qt.io/qt-6.8/licensing.html and https://doc.qt.io/qt-6.8/licenses-used-in-qt.html .

DirectX compiler DLL: 10.0.19041.5609, SHA256 6ec587d1952778a41a5a90647b39d0c86958e7dabf87fa1cf2b14408bfe1e8de. DXIL: 101.6.2112.13, SHA256 e69b838018a1e0025201edbe9f166d061807cab2f02221c18c53ea6f5e96f0b5. Open-source DXC project terms do not by themselves establish rights for these exact Windows SDK binaries. Verify SDK redist terms or omit in a separately tested packaging change.

FullSource also contains prebuilt upstream dependencies, so it must not be published as a source-only alternative. Additional static/header dependencies include hueplusplus, libe131, ColorWheel, json, NVFC, CRCpp, httplib, mdns, stb, display-library, macUSPCIO and Mbed TLS. Review actual linked/compiled components, headers, assets and notices. No blanket clearance issued.

## Publication
Current archive predates added LICENSES directory. Final package and corresponding-source obligations remain open. No public binary release yet. Source overlay publication is a separate option; review history, authorship, file contents and Actions artifacts before changing visibility. Do not expose uncleared artifacts through a public repository.
