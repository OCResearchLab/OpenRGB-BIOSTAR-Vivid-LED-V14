# Build from source — Windows x64

## Requirements
- Git, Windows PowerShell or PowerShell 7
- Visual Studio 2022 Build Tools with Desktop development with C++ and Windows SDK
- Qt 6.8.3 MSVC 2022 x64 with Qt5Compat, qmake and windeployqt
- PawnIO installed separately for hardware access

## Repository
Clone this repository and open x64 Native Tools Command Prompt for VS 2022, then start PowerShell. Run:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Build-OpenRGB.ps1
```
Override Qt location with -QtBin if needed. The script clones OpenRGB release_1.1, verifies the pinned upstream commit 8e16de27858cf2be6af54a33ce003df74cb9fd3e and applies the native controller overlay. Use a fresh checkout with no previous build output.

## Full source archive
Extract the archive, open its root in the same developer environment, then run:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Build-OpenRGB.ps1 -FromSourceArchive
```
The extracted upstream tree already contains the controller. No upstream Git clone is required. The source manifest records the original base and overlay revisions. This mode permits local changes to the extracted source; it is not a byte-for-byte reproducibility guarantee.

The source archive contains tracked OpenRGB source and overlay, including upstream prebuilt dependencies. It is not yet a complete GPL corresponding-source compliance bundle: exact third-party source and licensing review remain pending. Do not publicly redistribute RC2 binaries until the release gate passes.
