<div align="center">

# OpenRGB BIOSTAR — RGB / ARGB Control for Vivid LED V14
### OC | ResearchLab

**Open-source BIOSTAR motherboard RGB software for Windows (hardware tested on Windows 11). An independent VIVID LED DJ alternative for supported boards.**

![Platform](https://img.shields.io/badge/platform-Windows%20x64-0078D4)
![OpenRGB](https://img.shields.io/badge/OpenRGB-1.1-7656A6)
![License](https://img.shields.io/badge/controller-GPL--2.0--or--later-blue)
![Status](https://img.shields.io/badge/status-v1.0%20build%20verified-blue)

[Compatibility](#supported-biostar-am5-motherboards-a620--b650) · [Installation](#installation--how-to-control-biostar-rgb-in-openrgb) · [Features](#features) · [Development](#development) · [License](#license)

</div>

---

## BIOSTAR RGB software — VIVID LED DJ alternative

An independent native controller overlay for OpenRGB 1.1, developed through hardware experiments and protocol analysis of BIOSTAR Vivid LED V14. It allows supported motherboards to be controlled alongside GPUs and other OpenRGB devices, using PawnIO rather than the vendor's BS_LED driver.

Looking for BIOSTAR A620MP-E PRO RGB software, ARGB fan control, or an alternative to the BIOSTAR VIVID LED DJ download? This project adds native motherboard lighting control to OpenRGB without requiring the original BIOSTAR utility on the tested board. It is not an official BIOSTAR driver or a replacement for unrelated motherboard utilities.

The DEV-05 baseline was tested on a BIOSTAR A620MP-E PRO with a Ryzen 5 7600X and RTX 3070 AORUS MASTER under Windows 11. RC1 extends detection to experimental AM5 candidates and packages optional startup scripts. RC2 general hardware operation was confirmed on the same board. Public binary distribution review remains open.

## Project website and original BIOSTAR utility

- [BIOSTAR RGB software — English project website](https://ocresearchlab.github.io/OpenRGB-BIOSTAR-Vivid-LED-V14/)
- [Sterowanie RGB / ARGB BIOSTAR — polska strona projektu](https://ocresearchlab.github.io/OpenRGB-BIOSTAR-Vivid-LED-V14/pl/)
- [BIOSTAR VIVID LED DJ community archive and official download link](https://github.com/OCResearchLab/Biostar-VIVID-LED-DJ-Archive) — original vendor utility, separate from this OpenRGB project.

## Screenshot

![OpenRGB with BIOSTAR A620MP-E PRO](images/openrgb-biostar-a620mpe-pro.png)

*Actual hardware test: BIOSTAR A620MP-E PRO alongside GeForce RTX 3070 AORUS MASTER and SteelSeries Aerox 3 Wireless. The mode menu shows native effects, Smooth RGB and Direct.*

## Features

| Hardware control | Software control |
| --- | --- |
| Full RGB color | Direct mode (one logical LED) |
| Brightness and speed | OpenRGB Effects Plugin 1.1 integration |
| Nine native effects | Smooth Breathing, Color Cycle and Color Transition |
| Off / on control | Cached color writes, latest-frame coalescing, up to 30 FPS |
| Both headers followed channel A on tested board | Optional elevated Windows autostart and profile restoration |

Native effects: Meteor, Lightning, Wave, Starry Sky, Rainbow, Aurora, Breathe, Shine and Static.

**Limitations:** no individual physical LED addressing, no true smooth spatial rainbow, no verified independent second channel. Hardware animations may visibly step. Direct mode controls the whole logical zone. The 30 FPS cap is for streaming, not a guarantee of hardware refresh rate.

## Supported BIOSTAR AM5 motherboards (A620 / B650)

| Motherboard | Status |
| --- | --- |
| BIOSTAR A620MP-E PRO | Hardware validated (DEV-05) |
| BIOSTAR A620MH AURORA | Experimental / untested |
| BIOSTAR B650MP-E PRO | Experimental / untested |
| BIOSTAR B650MXC PRO | Experimental / untested |
| BIOSTAR B650MT-E PRO | Experimental / untested |

Experimental models are opt-in: create an empty `ENABLE-EXPERIMENTAL-BIOSTAR.txt` alongside OpenRGB.exe **only after reading the testing guide**. Detection checks DMI, AMD SMBus 1022:790B, PawnIO PIIX4 port 0, BIOSTAR PCI subsystem vendor 1565, MCU ID 14h and plausible channel A state. The verified model retains its exact subsystem-device gate. No Intel support or unrestricted probing. Detection reads known registers; profile application can write after detection. Disable automatic profiles and plugin startup before experimenting. Candidate listing is not proof of compatibility.

## Community testing — testers wanted

We are looking for owners of the experimental AM5 boards listed above and additional A620MP-E PRO owners. Please report your exact motherboard model, BIOS version, Windows version, detection result and tested effects through the [compatibility issue template](https://github.com/OCResearchLab/OpenRGB-BIOSTAR-Vivid-LED-V14/issues/new?template=compatibility.yml). Read [TEST-WINDOWS.md](TEST-WINDOWS.md) before enabling experimental detection. Start without automatic profiles or competing RGB software; do not enable experimental detection on unlisted boards. Report failures as well as successes. Do not post serial numbers or private logs.

The source overlay is available for review and local builds; binary redistribution remains pending the dependency review. Community testing does not imply official OpenRGB or BIOSTAR endorsement.

## Installation — how to control BIOSTAR RGB in OpenRGB

1. Read [Windows installation](INSTALL-WINDOWS.md) and back up existing OpenRGB profiles.
2. Install [PawnIO](https://pawnio.eu/) from its official provider.
3. Extract the complete build into a fresh administrator-controlled Program Files directory. Run START-BIOSTAR.cmd and verify detection.
4. Optionally install [Effects Plugin](https://openrgb.org/plugin_effects.html) 1.1 separately and select Direct.
5. Disable OpenRGB's built-in Start at Login before enabling the optional OCRLab scheduled startup.

The v1.0 build and independent source rebuild passed CI. Binary downloads are withheld pending completion of redistribution review. The controller overlay is source code, not a standalone executable; see BUILDING.md. No global UAC, Defender or Secure Boot changes are required.

## Frequently asked questions

**How do I control RGB or ARGB on a BIOSTAR A620MP-E PRO?**  
Use the controller overlay in this repository to build OpenRGB 1.1 for Windows. See [BUILDING.md](BUILDING.md) and [INSTALL-WINDOWS.md](INSTALL-WINDOWS.md). PawnIO is required for hardware access.

**Can OpenRGB replace VIVID LED DJ?**  
Yes for the tested A620MP-E PRO lighting functions. Other motherboard models remain experimental; this is not a universal replacement for BIOSTAR software.

**Why is my BIOSTAR motherboard not detected in OpenRGB?**  
This independent controller adds support beyond the pinned upstream baseline. Check the motherboard compatibility table and [troubleshooting guide](docs/TROUBLESHOOTING.md). Do not bypass detection checks.

**Where can I download BIOSTAR OpenRGB?**  
The source overlay is available in this repository. Precompiled binary distribution is pending dependency redistribution review; local build instructions are available.

**Does this support independent ARGB headers or individual LEDs?**  
Not on the tested board: both headers follow one logical lighting channel.

## Polski — sterowanie RGB / ARGB na płytach BIOSTAR

Alternatywa open source dla BIOSTAR VIVID LED DJ, zintegrowana z OpenRGB 1.1. Obsługa płyty A620MP-E PRO została przetestowana na Windows 11. Szukamy testerów płyt A620MH AURORA, B650MP-E PRO, B650MXC PRO oraz B650MT-E PRO. Pozostałe modele są eksperymentalne. Kod źródłowy i instrukcja kompilacji: [BUILDING.md](BUILDING.md).

## Hardware validation

| Test | DEV-05 |
| --- | --- |
| RGB / native effects / brightness / speed | Reported working |
| Smooth whole-zone animations | Reported working |
| Direct and Effects Plugin | Reported working |
| Synchronization with RTX 3070 | Reported working |
| Elevated autostart / saved profile | Reported working |
| AC cold boot after uninstalling VIVID LED DJ | Reported working |

Residual BS_LED removal and quantified long-duration stress testing were not independently confirmed. See [validation report](docs/VALIDATION.md) and [RC1 test guide](TEST-WINDOWS.md).

## Development

```text
Controllers/BiostarVividLEDController/  Native controller and detection
tests/                                 Protocol and board-policy tests
docs/                                  Protocol, validation and release notes
Build-OpenRGB.ps1                      Windows build
INSTALL-AUTOSTART.ps1                  Optional startup registration
REMOVE-AUTOSTART.ps1                   Startup removal
OCRLab-Startup.ps1                     Startup launcher
```

Build with MSVC 2022 x64, Qt 6.8.3 and pinned upstream OpenRGB release_1.1. See [build instructions](BUILDING.md), [troubleshooting](docs/TROUBLESHOOTING.md) and [compatibility probe design](docs/COMPATIBILITY-PROBE.md). RC2 CI successfully generated a full application source archive and SHA256 checksums; independent source rebuild passed in [CI build #7](https://github.com/OCResearchLab/OpenRGB-BIOSTAR-Vivid-LED-V14/actions/runs/49088646135). The v1.0 independent rebuild also passed in CI build #9, with Qt source collection and a CLI smoke test. Hardware regression of the exact v1.0 package and third-party corresponding source review remain open. The standalone Compatibility-Report.ps1 inventory is available in the repository; it does not access MCU registers. See [protocol notes](docs/PROTOCOL.md), [changelog](CHANGELOG.md) and [contributing](CONTRIBUTING.md). The overlay is not a full upstream source tree.

## License

Controller overlay: GPL-2.0-or-later; see [LICENSE](LICENSE). OpenRGB and its dependencies retain their respective copyright and license terms. See [NOTICE](NOTICE.md), [third-party review](THIRD-PARTY-NOTICES.md) and [publication checklist](docs/RELEASE-CHECKLIST.md). The binary release remains gated on complete corresponding source and dependency redistribution review.

Independent community project; not affiliated with or endorsed by BIOSTAR, ELAN or OpenRGB. No proprietary BIOSTAR application binaries or firmware are included in the overlay. No warranty.

<div align="center">

**OC | ResearchLab** · Hardware research & interoperability

</div>
