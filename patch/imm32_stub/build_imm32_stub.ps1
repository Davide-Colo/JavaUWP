# build_imm32_stub.ps1 - Build imm32_stub.cpp -> imm32.dll (no-op UWP IMM32 stub)
param([string]$OutputDir)

$ErrorActionPreference = "Stop"

. (Join-Path (Split-Path (Split-Path $PSScriptRoot -Parent) -Parent) "scripts\common.ps1")

$tools = Resolve-VSTools
$sdk = Resolve-WindowsSdk
$sdkRoot = $sdk.Root
$sdkVer = $sdk.Version

if (-not $OutputDir) {
    $OutputDir = Join-Path (Get-ConfigPath "BuildDir") "imm32_stub"
}
$OutputDir = (New-Item -ItemType Directory -Force -Path $OutputDir).FullName
$dllPath = Join-Path $OutputDir "imm32.dll"
$objPath = Join-Path $OutputDir "imm32_stub.obj"

$env:INCLUDE = "$($tools.MsvcRoot)\include;" +
               "${sdkRoot}Include\$sdkVer\ucrt;" +
               "${sdkRoot}Include\$sdkVer\shared;" +
               "${sdkRoot}Include\$sdkVer\um"
$env:LIB = "$($tools.MsvcRoot)\lib\x64;" +
           "${sdkRoot}Lib\$sdkVer\ucrt\x64;" +
           "${sdkRoot}Lib\$sdkVer\um\x64"

$sources = @((Join-Path $PSScriptRoot "imm32_stub.cpp"))
$stampPath = Join-Path $OutputDir "build.stamp"
$stamp = New-BuildStamp `
    -Values @("imm32_stub", $tools.ClExe, $sdkVer) `
    -ContentFiles (@($PSCommandPath) + $sources)

if (Test-BuildStampCurrent -StampPath $stampPath -Stamp $stamp -RequiredOutputs @($dllPath)) {
    Write-Host "imm32.dll up to date -> $dllPath"
    return
}

Push-Location $PSScriptRoot
Write-Host "Building imm32.dll (UWP no-op stub)..."
& $tools.ClExe imm32_stub.cpp /LD /EHsc /std:c++17 $CommonClFlags /O2 /GL /Gw /arch:AVX2 /DNDEBUG /D_UNICODE /DUNICODE /D_WIN32_WINNT=0x0A00 /Fo"$objPath" `
    /DWINAPI_FAMILY=WINAPI_FAMILY_APP `
    /link /LTCG /OUT:"$dllPath" /MACHINE:X64 kernel32.lib
if ($LASTEXITCODE -ne 0) { Pop-Location; throw "imm32_stub build FAILED" }
Pop-Location
Set-BuildStamp -StampPath $stampPath -Stamp $stamp
Write-Host "imm32.dll built OK -> $dllPath"
