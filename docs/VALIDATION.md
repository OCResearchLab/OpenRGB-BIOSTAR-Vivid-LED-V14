# Hardware validation — DEV-05
Reported by the hardware tester on BIOSTAR A620MP-E PRO (AMD Ryzen 5 7600X, Windows 11, RTX 3070 AORUS MASTER).
- RGB and hardware effects, speed and brightness, smooth whole-zone effects: working.
- Direct and Effects Plugin: working, synchronization reported.
- Elevated scheduled startup: working after fixing PowerShell process execution policy and disabling duplicate built-in startup.
- Cold boot after AC removal and automatic saved profile restoration: working (changed to blue Meteor before reboot; saved Rainbow restored).
- Cold boot after uninstalling VIVID LED DJ: working, reported by tester. Presence/removal of residual BS_LED service was not independently confirmed.
- Both 5V ARGB headers followed one logical zone on this board.
- True smooth spatial Rainbow: not available; hardware effects visibly step.
- No quantified long-duration stress test recorded.
- New release candidate detector and packaged startup scripts require regression tests. No other board tested.

## RC2 — 2026-12-13
Tester reported RC2 working on the existing test system. Individual RC2 startup, cold boot, and diagnostic script test results were not separately enumerated; retain those as pending explicit regression checks. RC1/RC2 CI unit tests and original packaging passed. Independent archive rebuild is now a separate CI gate.

## CI build #7
Both Windows build and independent FullSource rebuild completed successfully. Artifact 16666405476, source commit 0fb2bc0bd29434583b1605fa14e263ee476fcddc. The new runner verified the source archive checksum and produced an executable without cloning upstream. This is not a bit-identical rebuild claim. Screenshot in README documents the actual hardware UI.
