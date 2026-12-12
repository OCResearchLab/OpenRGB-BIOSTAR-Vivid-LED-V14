# Troubleshooting

- Missing motherboard: verify administrator launch, PawnIO service, board compatibility and detection logs. Do not probe arbitrary SMBus addresses.
- Duplicate instances: disable OpenRGB Start at Login, remove duplicate startup shortcut, keep only the OCRLab task. Check command lines using Get-CimInstance Win32_Process.
- Script blocked: use process-scoped -ExecutionPolicy Bypass only for reviewed local scripts. Do not change global policy.
- Corsair conflict: investigate service ownership of SMBus mutexes. Optional reversible scripts are provided; never disable a service needed for cooling or other required devices.
- Effects do not run: select Direct and enable the effect explicitly. One logical LED only.
- Profile not restored: verify saved profile and startup settings, then inspect %LOCALAPPDATA%/OCRLab-OpenRGB-Startup.log.
- Experimental model rejected: submit a redacted report. Do not bypass identity or state checks.
