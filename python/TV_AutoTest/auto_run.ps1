# --- 1. TU DONG TIM TERA TERM ---
$TeraTermPaths = @(
    "C:\Program Files (x86)\teraterm\ttermpro.exe",
    "C:\Program Files\teraterm\ttermpro.exe",
    "C:\Program Files\teraterm5\ttermpro.exe",
    "C:\Program Files (x86)\teraterm5\ttermpro.exe"
)
$TERATERM_EXE = $TeraTermPaths | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $TERATERM_EXE) { Write-Host "LOI: Khong tim thay ttermpro.exe!" -ForegroundColor Red; exit }

# --- 2. TU DONG TIM CONG COM ---
$ComPorts = Get-CimInstance Win32_SerialPort | Select-Object DeviceID, Name
if (-not $ComPorts) {
    Write-Host "LOI: Khong tim thay cong COM nao!" -ForegroundColor Red; exit
} elseif ($ComPorts.Count -eq 1) {
    $COM_PORT = $ComPorts.DeviceID -replace "COM", ""
} else {
    $ComPorts | ForEach-Object { Write-Host " - $($_.DeviceID): $($_.Name)" }
    $COM_PORT = Read-Host "Nhap so cong COM (vi du: 3)"
}

$WORK_DIR = $PSScriptRoot
$MacroPath = "$WORK_DIR\run_macro.ttl"

Write-Host "Dang ket noi COM$COM_PORT, nap script va chay Stress Test..." -ForegroundColor Cyan
Start-Process -FilePath $TERATERM_EXE -ArgumentList "/C=$COM_PORT /BAUD=115200 /M=`"$MacroPath`"" -Wait

Write-Host "Dang phan tich file uart_console.log..." -ForegroundColor Cyan
$Pattern = "ANR in|FATAL EXCEPTION|signal 11|Kernel panic|OutOfMemoryError|Segmentation fault"
$Errors = Select-String -Path "$WORK_DIR\uart_console.log" -Pattern $Pattern

if ($Errors) {
    $Errors | Out-File "$WORK_DIR\ERROR_REPORT.txt"
    Write-Host "PHAT HIEN LOI! Xem chi tiet tai ERROR_REPORT.txt" -ForegroundColor Red
} else {
    Write-Host "PASS! Khong phat hien loi trong uart_console.log." -ForegroundColor Green
}