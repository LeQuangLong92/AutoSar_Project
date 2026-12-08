Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
$rootDir = (Get-Location).Path
$outDir  = Join-Path $rootDir "06_TraceabilityMatrix"
if (-not (Test-Path $outDir)) { New-Item -ItemType Directory -Path $outDir | Out-Null }

$nsW = "http://" + "schemas.openxmlformats.org/wordprocessingml/2006/main"

function Split-Ids($rawText) {
    if ([string]::IsNullOrWhiteSpace($rawText)) { return ,@() }
    $parts = [regex]::Split($rawText, "[,;\r\n]+")
    $list = @()
    foreach ($p in $parts) {
        $trimmed = $p.Trim()
        if ($trimmed -ne "") { $list += $trimmed }
    }
    return ,[string[]]$list
}

function Get-Pct($covered, $total) {
    if ($total -eq 0) { return "0.0% (0/0)" }
    $pct = [math]::Round(($covered / $total) * 100, 1)
    return "$pct% ($covered/$total)"
}

function Read-DocxTable($path) {
    $fs = [System.IO.File]::Open($path, [System.IO.FileMode]::Open, [System.IO.FileAccess]::Read, [System.IO.FileShare]::ReadWrite)
    $zip = New-Object System.IO.Compression.ZipArchive($fs, [System.IO.Compression.ZipArchiveMode]::Read)
    $entry = $zip.GetEntry("word/document.xml")
    $reader = New-Object System.IO.StreamReader($entry.Open())
    [xml]$xml = $reader.ReadToEnd()
    $reader.Close(); $zip.Dispose(); $fs.Close()

    $rows = New-Object System.Collections.ArrayList
    $ns = New-Object System.Xml.XmlNamespaceManager($xml.NameTable)
    $ns.AddNamespace("w", $nsW)
    
    $trNodes = $xml.SelectNodes("//w:tbl/w:tr", $ns)
    for ($i = 1; $i -lt $trNodes.Count; $i++) {
        $cells = $trNodes[$i].SelectNodes("w:tc", $ns)
        $rowVals = @()
        foreach ($tc in $cells) { $rowVals += ($tc.InnerText).Trim() }
        if ($rowVals.Count -gt 0 -and $rowVals[0] -ne "") { [void]$rows.Add([string[]]$rowVals) }
    }
    return ,$rows
}

function Read-XlsxSheet($path, $sheetIndex) {
    $fs = [System.IO.File]::Open($path, [System.IO.FileMode]::Open, [System.IO.FileAccess]::Read, [System.IO.FileShare]::ReadWrite)
    $zip = New-Object System.IO.Compression.ZipArchive($fs, [System.IO.Compression.ZipArchiveMode]::Read)
    $sharedStrings = @()
    $ssEntry = $zip.GetEntry("xl/sharedStrings.xml")
    if ($ssEntry) {
        $r = New-Object System.IO.StreamReader($ssEntry.Open())
        [xml]$ssXml = $r.ReadToEnd(); $r.Close()
        foreach ($si in $ssXml.sst.si) { $sharedStrings += $si.InnerText }
    }

    $entry = $zip.GetEntry("xl/worksheets/sheet$sheetIndex.xml")
    $reader = New-Object System.IO.StreamReader($entry.Open())
    [xml]$xml = $reader.ReadToEnd()
    $reader.Close(); $zip.Dispose(); $fs.Close()

    $rows = New-Object System.Collections.ArrayList
    $xmlRows = $xml.worksheet.sheetData.row
    for ($i = 1; $i -lt $xmlRows.Count; $i++) {
        $rowVals = @()
        foreach ($c in $xmlRows[$i].c) {
            if ($c.t -eq "s") { $rowVals += $sharedStrings[[int]$c.v].Trim() }
            elseif ($c.t -eq "inlineStr") { $rowVals += $c.is.t.Trim() }
            else { $rowVals += "$($c.v)".Trim() }
        }
        if ($rowVals.Count -gt 0 -and $rowVals[0] -ne "") { [void]$rows.Add([string[]]$rowVals) }
    }
    return ,$rows
}

$swrsList   = Read-DocxTable "$rootDir\01_Requirements\01_SWE1_SWRS.docx"
$swadList   = Read-DocxTable "$rootDir\02_Architecture\02_SWE2_SWAD.docx"
$designList = Read-DocxTable "$rootDir\03_DetailedDesign\03_SWE3_HLD_LLD.docx"
$utList     = Read-XlsxSheet "$rootDir\05_Verification\04_SWE4_5_6_TestSpec.xlsx" 1
$itList     = Read-XlsxSheet "$rootDir\05_Verification\04_SWE4_5_6_TestSpec.xlsx" 2
$qtList     = Read-XlsxSheet "$rootDir\05_Verification\04_SWE4_5_6_TestSpec.xlsx" 3

$codeItems = @()
$cFiles = Get-ChildItem "$rootDir\04_SourceCode\*.c"
$funcRegex  = "(?s)(?:/\*\*((?:(?!\*/).)*?)\*/\s*)?(?:static\s+)?(?:void|uint8|uint16|uint32|int|Std_ReturnType|boolean|bool)\s+([A-Za-z0-9_]+)\s*\([^;]*?\)\s*\{"
$traceRegex = "@trace\s+([^\r\n\*]+)"

foreach ($file in $cFiles) {
    $fileName = $file.Name
    $content = Get-Content $file.FullName -Raw
    $foundMatches = [regex]::Matches($content, $funcRegex)
    foreach ($m in $foundMatches) {
        $commentBlock = $m.Groups[1].Value
        $funcName = "$($m.Groups[2].Value)()"
        $traceIds = @()
        $traceMatches = [regex]::Matches($commentBlock, $traceRegex)
        foreach ($tm in $traceMatches) {
            $traceIds += Split-Ids $tm.Groups[1].Value
        }
        $codeItems += [PSCustomObject]@{ File = $fileName; Function = $funcName; TraceLLDs = $traceIds }
    }
}

# Collect valid IDs
$validSwrsIds = @(); foreach ($x in $swrsList) { $validSwrsIds += $x[0] }
$validSwadIds = @(); foreach ($x in $swadList) { $validSwadIds += $x[0] }
$validHldIds  = @()
$validLldIds  = @()
foreach ($x in $designList) {
    if ($x[0] -match "HLD") { $validHldIds += $x[0] }
    if ($x[0] -match "LLD") { $validLldIds += $x[0] }
}

# PART A: FORWARD TRACEABILITY MATRIX (N:M)
$rtmResults = @()
foreach ($swrs in $swrsList) {
    $swrsId = $swrs[0]
    $matchedQt = @()
    foreach ($q in $qtList) {
        if ((Split-Ids $q[1]) -contains $swrsId) { $matchedQt += $q[0] }
    }
    $qtStr = $matchedQt -join ", "

    $matchedSwads = New-Object System.Collections.ArrayList
    foreach ($item in $swadList) {
        if ((Split-Ids $item[3]) -contains $swrsId) { [void]$matchedSwads.Add($item) }
    }
    if ($matchedSwads.Count -eq 0) { [void]$matchedSwads.Add([string[]]@("", "", "", "")) }

    foreach ($swad in $matchedSwads) {
        $swadId = $swad[0]
        $matchedIt = @()
        if ($swadId -ne "") {
            foreach ($it in $itList) {
                if ((Split-Ids $it[1]) -contains $swadId) { $matchedIt += $it[0] }
            }
        }
        $itStr = $matchedIt -join ", "

        $matchedHlds = New-Object System.Collections.ArrayList
        if ($swadId -ne "") {
            foreach ($item in $designList) {
                if ($item[0] -match "HLD" -and (Split-Ids $item[3]) -contains $swadId) { [void]$matchedHlds.Add($item) }
            }
        }
        if ($matchedHlds.Count -eq 0) { [void]$matchedHlds.Add([string[]]@("", "", "", "")) }

        foreach ($hld in $matchedHlds) {
            $hldId = $hld[0]
            $parentForLld = if ($hldId -ne "") { $hldId } else { $swadId }

            $matchedLlds = New-Object System.Collections.ArrayList
            if ($parentForLld -ne "") {
                foreach ($item in $designList) {
                    if ($item[0] -match "LLD" -and (Split-Ids $item[3]) -contains $parentForLld) { [void]$matchedLlds.Add($item) }
                }
            }
            if ($matchedLlds.Count -eq 0) { [void]$matchedLlds.Add([string[]]@("", "", "", "")) }

            foreach ($lld in $matchedLlds) {
                $lldId = $lld[0]

                $matchedFuncs = @()
                $matchedUt = @()
                if ($lldId -ne "") {
                    foreach ($c in $codeItems) {
                        if ($c.TraceLLDs -contains $lldId) { $matchedFuncs += $c.Function }
                    }
                    foreach ($u in $utList) {
                        if ((Split-Ids $u[1]) -contains $lldId) { $matchedUt += $u[0] }
                    }
                }

                $funcStr = $matchedFuncs -join ", "
                $utStr   = $matchedUt -join ", "

                $missing = @()
                if ($swadId -eq "")  { $missing += "SWAD" }
                if ($lldId -eq "")   { $missing += "LLD" }
                if ($funcStr -eq "") { $missing += "Code" }
                if ($utStr -eq "")   { $missing += "UnitTest" }
                if ($itStr -eq "")   { $missing += "IntTest" }
                if ($qtStr -eq "")   { $missing += "QualTest" }

                $status = if ($missing.Count -eq 0) { "PASS (100% Traced)" } else { "FAIL (Missing: $($missing -join ', '))" }

                $rtmResults += [PSCustomObject]@{
                    SWRS_ID = $swrsId; SWAD_ID = $swadId; HLD_ID = $hldId; LLD_ID = $lldId
                    Code = $funcStr; UT_ID = $utStr; IT_ID = $itStr; QT_ID = $qtStr; Status = $status
                }
            }
        }
    }
}

# PART B: BACKWARD TRACEABILITY CHECK
$orphanErrors = @()

foreach ($c in $codeItems) {
    if ($c.TraceLLDs.Count -eq 0) {
        $orphanErrors += [PSCustomObject]@{ Layer = "SourceCode"; ItemID = "$($c.File) -> $($c.Function)"; Issue = "Missing @trace tag (Untraced code)" }
    } else {
        foreach ($tid in $c.TraceLLDs) {
            if ($validLldIds -notcontains $tid) {
                $orphanErrors += [PSCustomObject]@{ Layer = "SourceCode"; ItemID = "$($c.File) -> $($c.Function)"; Issue = "Invalid LLD ID reference: $tid" }
            }
        }
    }
}
foreach ($s in $swadList) {
    $refs = Split-Ids $s[3]
    if ($refs.Count -eq 0) { $orphanErrors += [PSCustomObject]@{ Layer = "SWE2_SWAD"; ItemID = $s[0]; Issue = "Empty Satisfies (SWRS ID) column" } }
    foreach ($r in $refs) {
        if ($validSwrsIds -notcontains $r) {
            $orphanErrors += [PSCustomObject]@{ Layer = "SWE2_SWAD"; ItemID = $s[0]; Issue = "Orphan SWAD - Invalid SWRS ID: $r" }
        }
    }
}
foreach ($d in $designList) {
    $refs = Split-Ids $d[3]
    if ($refs.Count -eq 0) { $orphanErrors += [PSCustomObject]@{ Layer = "SWE3_Design"; ItemID = $d[0]; Issue = "Empty Refines (Parent ID) column" } }
    foreach ($r in $refs) {
        if (($validSwadIds -notcontains $r) -and ($validHldIds -notcontains $r)) {
            $orphanErrors += [PSCustomObject]@{ Layer = "SWE3_Design"; ItemID = $d[0]; Issue = "Orphan Design - Invalid Parent ID: $r" }
        }
    }
}
foreach ($u in $utList) {
    $refs = Split-Ids $u[1]
    if ($refs.Count -eq 0) { $orphanErrors += [PSCustomObject]@{ Layer = "SWE4_UnitTest"; ItemID = $u[0]; Issue = "Empty Verifies (LLD ID) column" } }
    foreach ($r in $refs) {
        if ($validLldIds -notcontains $r) {$orphanErrors += [PSCustomObject]@{ Layer = "SWE4_UnitTest"; ItemID = $u[0]; Issue = "Orphan Unit Test - Invalid LLD ID: $r" }
}
}
}
foreach ($i in $itList) {
$refs = Split-Ids $i[1]
if ($refs.Count -eq 0) { $orphanErrors += [PSCustomObject]@{ Layer = "SWE5_IntTest"; ItemID = $i[0]; Issue = "Empty Verifies (SWAD ID) column" } }
foreach ($r in $refs) {
if ($validSwadIds -notcontains $r) {
$orphanErrors += [PSCustomObject]@{ Layer = "SWE5_IntTest"; ItemID = $i[0]; Issue = "Orphan Int Test - Invalid SWAD ID: $r" }
}
}
}
foreach ($q in $qtList) {
$refs = Split-Ids $q[1]
if ($refs.Count -eq 0) { $orphanErrors += [PSCustomObject]@{ Layer = "SWE6_QualTest"; ItemID = $q[0]; Issue = "Empty Verifies (SWRS ID) column" } }
foreach ($r in $refs) {
if ($validSwrsIds -notcontains $r) {
$orphanErrors += [PSCustomObject]@{ Layer = "SWE6_QualTest"; ItemID = $q[0]; Issue = "Orphan Qual Test - Invalid SWRS ID: $r" }
}
}
}

# PART C: TRACEABILITY COVERAGE METRICS

$totalSwrs = $validSwrsIds.Count
$swrsToSwad = 0; $swrsToLld = 0; $swrsToQt = 0
foreach ($id in $validSwrsIds) {
$hasSwad = $false; $hasLld = $false; $hasQt = $false
foreach ($row in $rtmResults) {
if ($row.SWRS_ID -eq $id -and $row.SWAD_ID -ne "") { $hasSwad = $true }
if ($row.SWRS_ID -eq $id -and $row.LLD_ID -ne "")  { $hasLld = $true }
if ($row.SWRS_ID -eq $id -and $row.QT_ID -ne "")   { $hasQt = $true }
}
if ($hasSwad) { $swrsToSwad++ }
if ($hasLld)  { $swrsToLld++ }
if ($hasQt)   { $swrsToQt++ }
}
$totalSwad = $validSwadIds.Count
$swadToIt = 0
foreach ($id in $validSwadIds) {
$hasIt = $false
foreach ($it in $itList) {
if ((Split-Ids $it[1]) -contains $id) { $hasIt = $true }
}
if ($hasIt) { $swadToIt++ }
}
$totalLld = $validLldIds.Count
$lldToCode = 0; $lldToUt = 0
foreach ($id in $validLldIds) {
$hasCode = $false; $hasUt = $false
foreach ($c in $codeItems) {
if ($c.TraceLLDs -contains $id) { $hasCode = $true }
}
foreach ($u in $utList) {
if ((Split-Ids $u[1]) -contains $id) { $hasUt = $true }
}
if ($hasCode) { $lldToCode++ }
if ($hasUt)   { $lldToUt++ }
}
$totalFuncs = $codeItems.Count
$validTracedFuncs = 0
foreach ($c in $codeItems) {
if ($c.TraceLLDs.Count -gt 0) {
$allValid = $true
foreach ($tid in $c.TraceLLDs) {
if ($validLldIds -notcontains $tid) { $allValid = $false }
}
if ($allValid) { $validTracedFuncs++ }
}
}
$totalPaths  = $rtmResults.Count
$passedPaths = 0
foreach ($row in $rtmResults) {
if ($row.Status -like "PASS*") { $passedPaths++ }
}
$coverageMetrics = @(
[PSCustomObject]@{ Metric = "1. SWRS -> SWAD Architecture Coverage";    Coverage = (Get-Pct $swrsToSwad $totalSwrs);       Target = "100%"; Result = if ($swrsToSwad -eq $totalSwrs -and $totalSwrs -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "2. SWRS -> LLD Detailed Design Coverage"; Coverage = (Get-Pct $swrsToLld $totalSwrs);        Target = "100%"; Result = if ($swrsToLld -eq $totalSwrs -and $totalSwrs -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "3. SWRS -> SWE.6 Qualification Test";     Coverage = (Get-Pct $swrsToQt $totalSwrs);         Target = "100%"; Result = if ($swrsToQt -eq $totalSwrs -and $totalSwrs -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "4. SWAD -> SWE.5 Integration Test";       Coverage = (Get-Pct $swadToIt $totalSwad);         Target = "100%"; Result = if ($swadToIt -eq $totalSwad -and $totalSwad -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "5. LLD -> Source Code Implementation";    Coverage = (Get-Pct $lldToCode $totalLld);         Target = "100%"; Result = if ($lldToCode -eq $totalLld -and $totalLld -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "6. LLD -> SWE.4 Unit Test Coverage";      Coverage = (Get-Pct $lldToUt $totalLld);           Target = "100%"; Result = if ($lldToUt -eq $totalLld -and $totalLld -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "7. Source Code Backward Traceability";    Coverage = (Get-Pct $validTracedFuncs $totalFuncs); Target = "100%"; Result = if ($validTracedFuncs -eq $totalFuncs -and $totalFuncs -gt 0) { "PASS" } else { "FAIL" } }
[PSCustomObject]@{ Metric = "8. End-to-End Bi-directional RTM Paths";  Coverage = (Get-Pct $passedPaths $totalPaths);     Target = "100%"; Result = if ($passedPaths -eq $totalPaths -and $totalPaths -gt 0) { "PASS" } else { "FAIL" } }
)
Write-Host "`n=== 1. FORWARD TRACEABILITY MATRIX (N:M EXPANDED) ===" -ForegroundColor Cyan
$rtmResults | Format-Table -AutoSize
$rtmResults | Export-Csv "$outDir\RTM_01_Forward_Matrix.csv" -NoTypeInformation -Encoding UTF8
Write-Host "=== 2. BACKWARD TRACEABILITY CHECK (ORPHAN & UNTRACED CODE) ===" -ForegroundColor Cyan
if ($orphanErrors.Count -eq 0) {
Write-Host "PASS: No untraced code or orphan artifacts found!" -ForegroundColor Green
if (Test-Path "$outDir\RTM_02_Backward_Errors.csv") { Remove-Item "$outDir\RTM_02_Backward_Errors.csv" -Force }
} else {
Write-Host "FAIL: Found $($orphanErrors.Count) backward traceability error(s):" -ForegroundColor Red
$orphanErrors | Format-Table -AutoSize
$orphanErrors | Export-Csv "$outDir\RTM_02_Backward_Errors.csv" -NoTypeInformation -Encoding UTF8
}
Write-Host "`n=== 3. TRACEABILITY COVERAGE METRICS SUMMARY ===" -ForegroundColor Cyan
$coverageMetrics | Format-Table -AutoSize
$coverageMetrics | Export-Csv "$outDir\RTM_03_Coverage_Summary.csv" -NoTypeInformation -Encoding UTF8
Write-Host "Reports saved to: $outDir" -ForegroundColor Yellow