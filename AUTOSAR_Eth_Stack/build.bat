@echo off
title AUTOSAR Ethernet Stack Build
powershell -ExecutionPolicy Bypass -Command ^
  "$cFiles = @(Get-ChildItem -Recurse -Filter '*.c' | ForEach-Object { $_.FullName });" ^
  "$incDirs = @(Get-ChildItem -Recurse -Directory | ForEach-Object { '-I' + $_.FullName });" ^
  "if (Test-Path 'autosar_eth_sim.exe') { Remove-Item 'autosar_eth_sim.exe' -Force };" ^
  "gcc -Wall -Wextra $incDirs $cFiles -o autosar_eth_sim.exe;" ^
  "if ($LASTEXITCODE -eq 0) { Write-Host '--- BUILD OK ---' -ForegroundColor Green; .\autosar_eth_sim.exe } else { Write-Host '--- BUILD FAILED ---' -ForegroundColor Red }"