<#
.SYNOPSIS
  Checks whether OpenKNXproducer still reports the errors of small faulty documents.
.DESCRIPTION
  Builds the producer from the working tree and runs it for each document in "cases" (the name of
  the subdirectory is the verb). The complete output of the sanity checks and the exit code are
  compared with the files in "expected". If there is also an expected debug.xml, header file (.h)
  or hardware proposal (.build.proposal.json), it is compared, too. The output names all written
  proposals, all copied baggages and all build JSONs which were changed. Documents for the verb "baggages" are markdown files, here all created help
  texts are compared.
.PARAMETER Name
  Run only these cases (file name without extension).
.PARAMETER NoBuild
  Use the producer of the last run instead of building it.
.PARAMETER Update
  Accept the current output as new reference.
#>
param(
    [string[]] $Name,
    [switch] $NoBuild,
    [switch] $Update
)
$ErrorActionPreference = "Stop"
$lRoot = $PSScriptRoot
$lCache = Join-Path $lRoot ".cache"
$lUtf8 = New-Object System.Text.UTF8Encoding($false)

# Everything from the start of the checks up to the exit code, without values which are allowed to change
function Get-CheckOutput($iLines, [int] $iExitCode) {
    $lResult = @()
    $lIsCheck = $false
    foreach ($lLine in $iLines) {
        $lLine = $lLine.TrimEnd()
        if ($lLine.StartsWith("Sanity checks...")) { $lIsCheck = $true }
        elseif ($lLine.StartsWith("Writing debug file")) { $lIsCheck = $false }
        elseif ($lLine.StartsWith("--> Unexpected error")) {
            # processing was aborted, the following stack trace depends on the build
            $lResult += $lLine
            break
        }
        elseif (-not $lIsCheck -and $lLine.StartsWith("--> ") -and -not $lLine.StartsWith("--> Skipping")) {
            # processing was stopped with a message before the checks
            $lResult += $lLine
        }
        if ($lIsCheck) { $lResult += $lLine }
    }
    $lResult = ($lResult -join "`n").TrimEnd()
    $lResult = $lResult -replace 'but you are using version \d+\.\d+\.\d+\. Please update', 'but you are using version *. Please update'
    return $lResult.Replace("\", "/") + "`nExit code: $iExitCode`n"
}

function Get-DebugXml([string] $iFile) {
    $lText = [System.IO.File]::ReadAllText($iFile).Replace("`r`n", "`n")
    return $lText -replace 'ToolVersion="[^"]*"', 'ToolVersion="*"'
}

$lCases = @(Get-ChildItem (Join-Path $lRoot "cases") -Directory | Sort-Object Name |
    ForEach-Object { Get-ChildItem $_.FullName -File | Where-Object { $_.Extension -in ".xml", ".md" } | Sort-Object Name })
if ($Name) {
    $lUnknown = $Name | Where-Object { $_ -notin $lCases.BaseName }
    if ($lUnknown) { throw "Unknown case: $lUnknown" }
    $lCases = @($lCases | Where-Object { $_.BaseName -in $Name })
}

$lBin = Join-Path $lCache "bin"
if (-not $NoBuild) {
    Write-Host "Building OpenKNXproducer..."
    & dotnet build (Join-Path $lRoot "../../OpenKNXproducer.csproj") -c Release -o $lBin --nologo -v quiet
    if ($LASTEXITCODE -ne 0) { throw "Build failed" }
}

# the producer writes next to the documents, so we work with a copy
$lWork = Join-Path $lCache "work"
if (Test-Path $lWork) { Remove-Item -Recurse -Force $lWork }
Copy-Item (Join-Path $lRoot "cases") $lWork -Recurse

# the original is part of another repository, which might be missing or on another branch, so this is just a hint
$lScript = "Hardware.script.js"
$lOriginal = Join-Path $lRoot "../../../OGM-Common/src/$lScript"
if (Test-Path $lOriginal) {
    $lTexts = $lOriginal, (Join-Path $lRoot "cases/create/$lScript") | ForEach-Object { [System.IO.File]::ReadAllText($_).Replace("`r`n", "`n") }
    if ($lTexts[0] -cne $lTexts[1]) { Write-Host "NOTE: cases/create/$lScript differs from OGM-Common/src/$lScript, please update the copy" -ForegroundColor Yellow }
}

$lFailed = @()
foreach ($lCase in $lCases) {
    $lVerb = $lCase.Directory.Name
    $lCaseName = "$lVerb/$($lCase.BaseName)"
    $lActual = Join-Path $lCache "actual/$lCaseName"
    $lExpected = Join-Path $lRoot "expected/$lCaseName"
    foreach ($lDir in (Split-Path $lActual), (Split-Path $lExpected)) { $null = New-Item -ItemType Directory -Force $lDir }
    Remove-Item "$lActual.*" -Force

    $lWorkDir = Join-Path $lWork $lVerb
    $lArguments = "--Debug --NoXsd $($lCase.Name)"
    if ($lVerb -eq "baggages") {
        $lHelpDir = New-Item -ItemType Directory -Force (Join-Path $lWorkDir $lCase.BaseName)
        $lArguments = "-d $($lCase.Name) -b $($lCase.BaseName) -p TST"
        if ($lCase.BaseName -eq "stop-missing-file") { Remove-Item (Join-Path $lWorkDir $lCase.Name) }
    }
    Get-ChildItem $lWorkDir -Filter "*.build.proposal.json" | Remove-Item
    # the device registry is found in all directories above the document, so we have to hide it
    if ($lCase.BaseName -eq "hardware-no-registry") { Rename-Item (Join-Path $lWorkDir "lib") "lib-hidden" }
    $lProcess = Start-Process dotnet -ArgumentList "`"$lBin/OpenKNXproducer.dll`" $lVerb $lArguments" `
        -WorkingDirectory $lWorkDir -NoNewWindow -PassThru `
        -RedirectStandardOutput "$lActual.console.log" -RedirectStandardError "$lActual.error.log"
    $null = $lProcess.Handle # otherwise the exit code is not available later on
    $lProcess.WaitForExit() # much faster than the parameter -Wait
    if ($lCase.BaseName -eq "hardware-no-registry") { Rename-Item (Join-Path $lWorkDir "lib-hidden") "lib" }
    $lOutput = Get-CheckOutput ([System.IO.File]::ReadAllLines("$lActual.console.log")) $lProcess.ExitCode
    if ($lVerb -eq "baggages") {
        foreach ($lFile in Get-ChildItem $lHelpDir -File | Sort-Object Name) {
            $lOutput += "`n=== $($lFile.Name)`n" + [System.IO.File]::ReadAllText($lFile.FullName).Replace("`r`n", "`n")
        }
    }
    # the proposal is named after the OAM, which may differ from the name of the case
    $lProposals = @(Get-ChildItem $lWorkDir -Filter "*.build.proposal.json" | Sort-Object Name)
    foreach ($lFile in $lProposals) { $lOutput += "Proposal file: $($lFile.Name)`n" }
    # the producer must never change a build JSON
    foreach ($lFile in Get-ChildItem $lCase.Directory -Filter "*.build.json") {
        if ((Get-FileHash $lFile.FullName).Hash -ne (Get-FileHash (Join-Path $lWorkDir $lFile.Name)).Hash) { $lOutput += "Changed: $($lFile.Name)`n" }
    }
    # all copied files, the producer creates the names for the pictures of the hardware page
    $lBaggagesDir = Join-Path $lWorkDir "$($lCase.BaseName).baggages"
    if ($lVerb -eq "create" -and (Test-Path $lBaggagesDir)) {
        foreach ($lFile in Get-ChildItem $lBaggagesDir -File -Recurse | Sort-Object FullName) {
            $lOutput += "Baggage: $($lFile.FullName.Substring($lBaggagesDir.Length + 1).Replace("\", "/")), $($lFile.Length) bytes`n"
        }
    }
    [System.IO.File]::WriteAllText("$lActual.txt", $lOutput, $lUtf8)
    $lFiles = @(".txt")
    if (Test-Path "$lExpected.build.proposal.json") {
        $lFiles += ".build.proposal.json"
        $lText = ""
        if ($lProposals.Count -eq 1) {
            # byte by byte, because line endings and BOM matter
            Copy-Item $lProposals[0].FullName "$lActual.build.proposal.json"
            # without build JSON the line endings are those of the system
            if (-not (Test-Path ($lProposals[0].FullName -replace '\.proposal\.json$', '.json'))) {
                $lText = [System.IO.File]::ReadAllText($lProposals[0].FullName).Replace("`r`n", "`n")
                [System.IO.File]::WriteAllText("$lActual.build.proposal.json", $lText, $lUtf8)
            }
        }
        else { [System.IO.File]::WriteAllText("$lActual.build.proposal.json", "", $lUtf8) }
    }
    if (Test-Path "$lExpected.debug.xml") {
        $lFiles += ".debug.xml"
        $lDebugXml = Join-Path $lWorkDir "$($lCase.BaseName).debug.xml"
        $lText = if (Test-Path $lDebugXml) { Get-DebugXml $lDebugXml } else { "" }
        # write time of the copied files
        if ($lVerb -eq "create") { $lText = $lText -replace 'TimeInfo="[^"]*"', 'TimeInfo="*"' }
        [System.IO.File]::WriteAllText("$lActual.debug.xml", $lText, $lUtf8)
    }
    if (Test-Path "$lExpected.h") {
        $lFiles += ".h"
        $lHeader = Join-Path $lWorkDir "$($lCase.BaseName).h"
        $lText = if (Test-Path $lHeader) { [System.IO.File]::ReadAllText($lHeader).Replace("`r`n", "`n") } else { "" }
        [System.IO.File]::WriteAllText("$lActual.h", $lText, $lUtf8)
    }

    if ($Update) {
        foreach ($lFile in $lFiles) { Copy-Item "$lActual$lFile" "$lExpected$lFile" -Force }
        Write-Host "  Reference updated: $lCaseName" -ForegroundColor Yellow
        continue
    }

    $lOk = $true
    foreach ($lFile in $lFiles) {
        if (-not (Test-Path "$lExpected$lFile")) {
            $lOk = $false
            Write-Host "  NEW: $lCaseName, no reference available, create it with -Update" -ForegroundColor Red
            continue
        }
        if ((Get-FileHash "$lExpected$lFile").Hash -eq (Get-FileHash "$lActual$lFile").Hash) { continue }
        $lOk = $false
        Write-Host "  DIFFERENT: $lCaseName$lFile" -ForegroundColor Red
        & git -c core.autocrlf=false --no-pager diff --no-index --unified=1 -- "$lExpected$lFile" "$lActual$lFile" |
            Select-Object -Skip 4 | Out-Host
    }
    if ($lOk) { Write-Host "  OK: $lCaseName" -ForegroundColor Green }
    else { $lFailed += $lCaseName }
}

if ($lFailed) {
    Write-Host "FAILED: $($lFailed -join ', ')" -ForegroundColor Red
    exit 1
}
Write-Host "Done" -ForegroundColor Green
exit 0
