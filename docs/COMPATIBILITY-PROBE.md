# Compatibility diagnostics

Stage 1 implemented: Compatibility-Report.ps1 collects motherboard model/revision, BIOS version, Windows version, AMD 1022:790B PCI subsystem identities and PawnIO service status. No elevation, driver installation, SMBus reads or writes. It does not collect serial numbers, usernames or full PnP instance paths. Review JSON before sharing.

Run from PowerShell:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Compatibility-Report.ps1
```
The report is an inventory, not proof of MCU compatibility. Stage 2 (standalone read-only MCU probe) remains unimplemented; it must share the upstream SMBus locking mechanism and enforce known model/transport gates. No profile loading, address scans or writes. Existing OpenRGB detector is not a standalone read-only probe because normal profile application can write after detection.
