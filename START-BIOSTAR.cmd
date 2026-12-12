@echo off
cd /d "%~dp0"
powershell.exe -NoProfile -Command "Start-Process -FilePath (Join-Path (Get-Location) 'OpenRGB.exe') -WorkingDirectory (Get-Location).Path -ArgumentList '--noautoconnect --loglevel 6 --i2c-tools' -Verb RunAs"
