# OC | ResearchLab — OpenRGB BIOSTAR Vivid LED V14

Windows x64 native controller overlay for OpenRGB 1.1. Independent community project, not affiliated with BIOSTAR or OpenRGB.

## Compatibility

| Motherboard | Status |
| --- | --- |
| BIOSTAR A620MP-E PRO | DEV-05 hardware validated |
| BIOSTAR A620MH AURORA | Experimental candidate, not tested |
| BIOSTAR B650MP-E PRO | Experimental candidate, not tested |
| BIOSTAR B650MXC PRO | Experimental candidate, not tested |
| BIOSTAR B650MT-E PRO | Experimental candidate, not tested |

Candidate models appear in the vendor application configuration supplied during development. This does not establish protocol compatibility. Experimental detection requires an explicit empty file named `ENABLE-EXPERIMENTAL-BIOSTAR.txt` alongside OpenRGB.exe, a matching model, AMD 1022:790B PawnIO PIIX4 port 0, BIOSTAR PCI subsystem vendor 1565, MCU ID 14h and plausible readable channel A state. The original verified board retains its exact subsystem-device gate. No Intel support or unrestricted bus scans. Detection itself only reads known registers; normal OpenRGB profile application can write after detection. Do not opt in with automatic profiles enabled before manual validation. Other models require additional evidence.

## Features
- Full RGB, brightness, speed and native hardware effects.
- Smooth Breathing, Color Cycle and Color Transition (10/20/30 FPS).
- Direct mode and OpenRGB Effects Plugin 1.1 compatibility; one logical LED, newest-frame coalescing, up to 30 FPS, cached writes and error stop.
- Both physical ARGB headers followed channel A on the tested board only. No individual physical LED addressing or true smooth spatial rainbow.
- Optional Windows elevated autostart, no global UAC or security policy changes.

## Install
See [INSTALL-WINDOWS.md](INSTALL-WINDOWS.md) and [TEST-WINDOWS.md](TEST-WINDOWS.md). PawnIO must be installed through its official installer. Effects Plugin 1.1 is separate. Close other RGB software before use. Do not use the raw SMBus tools while effects run.

## Validation
See [docs/VALIDATION.md](docs/VALIDATION.md) and [docs/PROTOCOL.md](docs/PROTOCOL.md).
DEV-05 is the hardware-tested baseline; v1.0 release candidate adds experimental detection and packaging, which need regression testing. No upstream submission yet.

## Source and license
GPL-2.0-or-later controller overlay. Build using Build-OpenRGB.ps1 and upstream OpenRGB tag release_1.1 (including submodules). See upstream licensing and dependency notices. Before public binary distribution verify complete corresponding source and license obligations for the exact build and bundled dependencies. No vendor firmware or proprietary BIOSTAR binaries included in the overlay.
