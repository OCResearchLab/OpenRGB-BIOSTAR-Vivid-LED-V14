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
