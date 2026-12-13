# OpenRGB BIOSTAR v1.0 — draft release notes

Independent OC | ResearchLab controller overlay for OpenRGB 1.1.

## Highlights
- Native BIOSTAR Vivid LED V14 support, hardware validated on A620MP-E PRO.
- Static RGB, brightness, speed, hardware effects, Smooth RGB and Direct mode.
- Effects Plugin 1.1 integration, optional elevated Windows startup and profile restoration.
- Four additional AM5 models available as explicit experimental opt-in; not hardware validated.
- Complete application source archive; independent source rebuild verified in CI.

## Requirements and limitations
Windows x64, official PawnIO installation, administrator access for motherboard control. One logical ARGB zone; no per-pixel control or true smooth spatial rainbow. Read INSTALL-WINDOWS.md and TEST-WINDOWS.md. Separate Effects Plugin download.

## Planned assets
Windows x64 portable ZIP, FullSource ZIP, SHA256SUMS.txt, BINARY-INVENTORY.csv and applicable license notices.

**Draft only:** final binary provenance and corresponding source review, final packaging and publication remain pending. Do not represent this draft as a published stable release.

## Final-version build preparation
Windows package uses v1.0 filenames, copies LICENSES and excludes optional system DXC DLLs via Qt deployment option. CI verifies archive contents and CLI launch; hardware GUI and ARGB regression remain required. Qt source evidence collected in a separate CI job. No claim of final legal clearance or public release until review is complete.
