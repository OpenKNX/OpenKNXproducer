<#
.SYNOPSIS
  Compares the output of the current OpenKNXproducer with stored reference output of real OAMs.
.DESCRIPTION
  Builds the producer from the working tree, runs "create" on pinned OAM versions (oams.json,
  modules pinned by the dependencies.txt of each OAM) and compares
    - the generated header file
    - the messages of the sanity checks
    - the generated debug.xml (by hash, it is too big for git)
  All sources are downloaded to .cache, no other OpenKNX directory is touched.
.PARAMETER Name
  Run only these OAMs (names from oams.json).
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
Add-Type -AssemblyName System.IO.Compression.FileSystem

function Invoke-Git {
    & git @args
    if ($LASTEXITCODE -ne 0) { throw "git $args failed" }
}

# Extracts one commit of a repository to a directory
function Export-Repo([string] $iUrl, [string] $iCommit, [string] $iTarget) {
    $lRepoName = ($iUrl -split '/')[-1] -replace '\.git$', ''
    $lRepo = Join-Path $lCache "repos/$lRepoName"
    if (-not (Test-Path $lRepo)) {
        Write-Host "  Cloning $lRepoName"
        Invoke-Git clone --quiet --bare --filter=blob:none $iUrl $lRepo
    }
    $lZip = Join-Path $lCache "zips/$lRepoName-$iCommit.zip"
    if (-not (Test-Path $lZip)) {
        $null = New-Item -ItemType Directory -Force (Split-Path $lZip)
        & git -C $lRepo cat-file -e "$iCommit^{commit}"
        if ($LASTEXITCODE -ne 0) { Invoke-Git -C $lRepo fetch --quiet origin '+refs/heads/*:refs/heads/*' --tags }
        # line endings must not depend on the git configuration of the user
        Invoke-Git -C $lRepo -c core.autocrlf=false -c core.eol=lf archive --format=zip -o "$lZip.tmp" $iCommit
        Move-Item "$lZip.tmp" $lZip
    }
    # OAMs may contain lib/<module> as a symlink, which is extracted as a plain file
    if (Test-Path $iTarget -PathType Leaf) { Remove-Item -Force $iTarget }
    [System.IO.Compression.ZipFile]::ExtractToDirectory($lZip, $iTarget)
}

# Creates a fresh workspace, returns the directory of the OAM
function New-Workspace($iOam) {
    $lWork = Join-Path $lCache "work/$($iOam.name)"
    if (Test-Path $lWork) { Remove-Item -Recurse -Force $lWork }
    $lOamDir = Join-Path $lWork $iOam.repo
    Export-Repo "https://github.com/OpenKNX/$($iOam.repo).git" $iOam.commit $lOamDir
    foreach ($lLine in Get-Content (Join-Path $lOamDir "dependencies.txt") -Encoding UTF8) {
        # <commit> <branch> lib/<module> <url>
        if ($lLine -notmatch '^([0-9a-f]{7,40})\s+\S+\s+lib/(\S+)\s+(\S+)') { continue }
        $lCommit, $lModule, $lUrl = $Matches[1], $Matches[2], $Matches[3]
        if ($lModule -eq "knx") { continue } # firmware only
        Export-Repo $lUrl $lCommit (Join-Path $lOamDir "lib/$lModule")
        # some OAMs reference modules as siblings (../../OFM-xxx)
        Export-Repo $lUrl $lCommit (Join-Path $lWork $lModule)
    }
    return $lOamDir
}

function Get-NormalizedText([string] $iText) {
    return $iText.Replace("`r`n", "`n")
}

# Just the check messages, everything else contains paths, timings or depends on ETS
function Get-CheckMessages($iLines) {
    $lMessages = $iLines | ForEach-Object { "$_".TrimEnd() } |
        Where-Object { $_ -match '^\s*-->' -and $_ -notmatch '--> Skipping creation of' }
    return (@($lMessages) -join "`n") + "`n"
}

# Normalizes values which are allowed to change and calculates the hash. Works on lines due to file size.
function Convert-DebugXml([string] $iSource, [string] $iTarget) {
    $lReader = New-Object System.IO.StreamReader($iSource, $lUtf8)
    $lWriter = New-Object System.IO.StreamWriter($iTarget, $false, $lUtf8)
    $lWriter.NewLine = "`n"
    try {
        while ($null -ne ($lLine = $lReader.ReadLine())) {
            if ($lLine.Contains('ToolVersion="')) { $lLine = $lLine -replace 'ToolVersion="[^"]*"', 'ToolVersion="*"' }
            if ($lLine.Contains('TimeInfo="')) { $lLine = $lLine -replace 'TimeInfo="[^"]*"', 'TimeInfo="*"' }
            $lWriter.WriteLine($lLine)
        }
    }
    finally { $lReader.Dispose(); $lWriter.Dispose() }
    return (Get-FileHash $iTarget -Algorithm SHA256).Hash.ToLower()
}

function Show-Diff([string] $iExpected, [string] $iActual) {
    & git -c core.autocrlf=false --no-pager diff --no-index --stat --ignore-cr-at-eol -- $iExpected $iActual
    & git -c core.autocrlf=false --no-pager diff --no-index --unified=0 --ignore-cr-at-eol -- $iExpected $iActual | Select-Object -First 40 | Out-Host
}

$lOams = Get-Content (Join-Path $lRoot "oams.json") -Raw | ConvertFrom-Json
if ($Name) {
    $lUnknown = $Name | Where-Object { $_ -notin $lOams.name }
    if ($lUnknown) { throw "Unknown OAM: $lUnknown" }
    $lOams = $lOams | Where-Object { $_.name -in $Name }
}

$lBin = Join-Path $lCache "bin"
if (-not $NoBuild) {
    Write-Host "Building OpenKNXproducer..."
    & dotnet build (Join-Path $lRoot "../../OpenKNXproducer.csproj") -c Release -o $lBin --nologo -v quiet
    if ($LASTEXITCODE -ne 0) { throw "Build failed" }
}

# Each OAM needs up to 1.5 GB of memory
function Test-EnoughMemory([int] $iCount) {
    if (-not (Get-Command Get-CimInstance -ErrorAction SilentlyContinue)) { return $false }
    return (Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory * 1KB -gt $iCount * 1.75GB
}

# Process OAMs in parallel. Not in the first run, because downloads share the same files.
$lCompleteFile = Join-Path $lCache "complete-$((Get-FileHash (Join-Path $lRoot "oams.json")).Hash)"
$lCount = @($lOams).Count
if ($lCount -gt 1 -and (Test-Path $lCompleteFile) -and (Test-EnoughMemory $lCount)) {
    $lShell = (Get-Process -Id $PID).Path
    $lRuns = foreach ($lOam in $lOams) {
        $lLog = Join-Path $lCache "run-$($lOam.name).log"
        $lArguments = "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`" -Name $($lOam.name) -NoBuild"
        if ($Update) { $lArguments += " -Update" }
        $lProcess = Start-Process $lShell -ArgumentList $lArguments -NoNewWindow -PassThru -RedirectStandardOutput $lLog -RedirectStandardError "$lLog.err"
        $null = $lProcess.Handle # otherwise the exit code is not available later on
        @{ Name = $lOam.name; Process = $lProcess; Log = $lLog }
    }
    $lFailed = @()
    foreach ($lRun in $lRuns) {
        $lRun.Process.WaitForExit()
        Get-Content $lRun.Log, "$($lRun.Log).err" | Where-Object { $_ -and $_ -notin "Done", "FAILED: $($lRun.Name)" } | Out-Host
        if ($lRun.Process.ExitCode -ne 0) { $lFailed += $lRun.Name }
    }
    if ($lFailed) {
        Write-Host "FAILED: $($lFailed -join ', ')" -ForegroundColor Red
        exit 1
    }
    Write-Host "Done" -ForegroundColor Green
    exit 0
}

$lFailed = @()
foreach ($lOam in $lOams) {
    Write-Host "=== $($lOam.name) $($lOam.version)"
    $lOamDir = New-Workspace $lOam
    $lActual = Join-Path $lCache "actual/$($lOam.name)"
    $lExpected = Join-Path $lRoot "expected/$($lOam.name)"
    $lReference = Join-Path $lCache "expected/$($lOam.name)"
    foreach ($lDir in $lActual, $lExpected, $lReference) { $null = New-Item -ItemType Directory -Force $lDir }
    Get-ChildItem $lActual | Remove-Item -Force

    # the producer uses a Temp directory next to its executable, so each OAM needs its own copy
    $lProducer = Join-Path $lCache "producer/$($lOam.name)"
    $null = New-Item -ItemType Directory -Force $lProducer
    Get-ChildItem $lBin -Exclude "Temp" | Copy-Item -Destination $lProducer -Recurse -Force

    $lWatch = [System.Diagnostics.Stopwatch]::StartNew()
    Push-Location $lOamDir
    try {
        # stderr goes to a file: PowerShell 5.1 turns redirected stderr of native programs into errors
        $lProcess = Start-Process dotnet -ArgumentList "`"$lProducer/OpenKNXproducer.dll`" create --Debug --NoXsd -h knxprod.h $($lOam.xml)" `
            -WorkingDirectory $lOamDir -NoNewWindow -Wait -PassThru `
            -RedirectStandardOutput "$lActual/console.log" -RedirectStandardError "$lActual/error.log"
    }
    finally { Pop-Location }
    Write-Host ("  Producer: exit code {0}, {1:0} seconds" -f $lProcess.ExitCode, $lWatch.Elapsed.TotalSeconds)

    $lDebugXml = Join-Path $lOamDir ([System.IO.Path]::ChangeExtension($lOam.xml, "debug.xml"))
    $lHeader = Join-Path $lOamDir "knxprod.h"
    if (-not (Test-Path $lDebugXml) -or -not (Test-Path $lHeader)) {
        Write-Host "  FAILED: no output, see $lActual" -ForegroundColor Red
        Get-Content "$lActual/error.log" -TotalCount 5 | Out-Host
        $lFailed += $lOam.name
        continue
    }
    [System.IO.File]::WriteAllText("$lActual/knxprod.h", (Get-NormalizedText ([System.IO.File]::ReadAllText($lHeader))), $lUtf8)
    [System.IO.File]::WriteAllText("$lActual/checks.txt", (Get-CheckMessages ([System.IO.File]::ReadAllLines("$lActual/console.log"))), $lUtf8)
    $lHash = Convert-DebugXml $lDebugXml "$lActual/debug.xml"
    [System.IO.File]::WriteAllText("$lActual/debug.xml.sha256", "$lHash`n", $lUtf8)

    if ($Update) {
        foreach ($lFile in "knxprod.h", "checks.txt", "debug.xml.sha256") { Copy-Item "$lActual/$lFile" "$lExpected/$lFile" -Force }
        Copy-Item "$lActual/debug.xml" "$lReference/debug.xml" -Force
        Write-Host "  Reference updated" -ForegroundColor Yellow
        continue
    }

    $lOk = $true
    foreach ($lFile in "knxprod.h", "checks.txt", "debug.xml.sha256") {
        $lIsSame = (Test-Path "$lExpected/$lFile") -and
            (Get-FileHash "$lExpected/$lFile").Hash -eq (Get-FileHash "$lActual/$lFile").Hash
        if ($lIsSame) { continue }
        $lOk = $false
        Write-Host "  DIFFERENT: $($lFile -replace '\.sha256$', '')" -ForegroundColor Red
        if (-not (Test-Path "$lExpected/$lFile")) { Write-Host "  No reference available, create it with -Update"; continue }
        if ($lFile -ne "debug.xml.sha256") { Show-Diff "$lExpected/$lFile" "$lActual/$lFile"; continue }
        # the full reference document exists only locally and might be outdated
        $lWanted = (Get-Content "$lExpected/$lFile" -Raw).Trim()
        if ((Test-Path "$lReference/debug.xml") -and (Get-FileHash "$lReference/debug.xml" -Algorithm SHA256).Hash.ToLower() -eq $lWanted) {
            Show-Diff "$lReference/debug.xml" "$lActual/debug.xml"
        }
        else { Write-Host "  No local reference document for a diff, see README.md" }
    }
    if ($lOk) {
        # output is identical to the reference, so we can keep it for later diffs
        Copy-Item "$lActual/debug.xml" "$lReference/debug.xml" -Force
        Write-Host "  OK" -ForegroundColor Green
    }
    else { $lFailed += $lOam.name }
}

if ($lFailed) {
    Write-Host "FAILED: $($lFailed -join ', ')" -ForegroundColor Red
    exit 1
}
# all sources are available now, the next run can work in parallel
if (-not $Name) { $null = New-Item -ItemType File -Force $lCompleteFile }
Write-Host "Done" -ForegroundColor Green
exit 0
