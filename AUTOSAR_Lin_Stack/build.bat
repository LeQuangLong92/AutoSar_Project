@echo off
title AUTOSAR LIN Stack Build

powershell -NoProfile -ExecutionPolicy Bypass -Command ^
  "$cFiles = @(Get-ChildItem -Recurse -Filter '*.c' | ForEach-Object { $_.FullName });" ^
  "$incDirs = @(Get-ChildItem -Recurse -Directory | ForEach-Object { '-I' + $_.FullName });" ^
  "if (Test-Path 'autosar_lin_sim.exe') { Remove-Item 'autosar_lin_sim.exe' -Force };" ^
  "gcc -Wall -Wextra $incDirs $cFiles -o autosar_lin_sim.exe;" ^
  "if ($LASTEXITCODE -eq 0) { Write-Host '=== BUILD SUCCESS ===' -ForegroundColor Green; .\autosar_lin_sim.exe } else { Write-Host '=== BUILD FAILED ===' -ForegroundColor Red }"

if "%~1"=="" pause


