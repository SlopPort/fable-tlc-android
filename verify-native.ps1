<#
.SYNOPSIS
Build a minimal C++ executable for both Android ARM ABIs and verify it on a phone.
.DESCRIPTION
Uses the existing NDK and ADB. Does not install an APK or modify game data.
The default device is the connected Huawei VNS-L21. Reports omit its serial.
#>
param(
    [string]$Sdk = "$env:LOCALAPPDATA\Android\Sdk",
    [string]$NdkVersion = '27.2.12479018',
    [string]$Ndk,
    [string]$Adb,
    [string]$Serial,
    [string]$ReportPath = (Join-Path $PSScriptRoot 'build/native-smoke/latest.json')
)
$ErrorActionPreference = 'Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
if (!$Ndk) { $Ndk = Join-Path $Sdk "ndk/$NdkVersion" }
$Ndk = [IO.Path]::GetFullPath($Ndk)
$ReportPath = [IO.Path]::GetFullPath($ReportPath)
$expected = 'slopport-cpp-smoke 468acf02'
$runId = [guid]::NewGuid().ToString('N')
$build = Join-Path $PSScriptRoot "build/native-smoke/$runId"
$remote = "/data/local/tmp/slopport-cpp-$runId"
$remoteCreated = $false
$script:steps = New-Object System.Collections.ArrayList
$script:deviceSerial = $Serial
$report = [ordered]@{
    schema = 1
    recorded_at = (Get-Date).ToUniversalTime().ToString('o')
    status = 'running'
    ndk_version = $NdkVersion
    expected_output = $expected
    native_build_verified = $false
    device_execution_verified = $false
    device = $null
    binaries = @()
    steps = @()
}
function Redact([string]$Text) {
    foreach ($pair in @(@($Ndk,'<ndk>'), @($Sdk,'<sdk>'), @($PSScriptRoot,'<project>'), @($env:USERPROFILE,'<home>'), @($script:deviceSerial,'<device>'))) {
        if ($pair[0]) { $Text = $Text.Replace([string]$pair[0],[string]$pair[1]).Replace(([string]$pair[0]).Replace('\','/'),[string]$pair[1]) }
    }
    return $Text
}
function Checked([string]$Label, [string]$Program, [string[]]$Arguments, [switch]$Sensitive) {
    Write-Host $Label
    $text = @(& $Program @Arguments 2>&1)
    $code = $LASTEXITCODE
    $outputText = ($text | ForEach-Object { $_.ToString() }) -join "`n"
    $storedOutput = if ($Sensitive) { '<omitted>' } else { Redact $outputText }
    [void]$script:steps.Add([ordered]@{name=$Label;exit_code=$code;output=$storedOutput})
    if ($code -ne 0) { throw "$Label failed (exit $code): $(Redact $outputText)" }
    return $outputText.Trim()
}
try {
    $llvm = Join-Path $Ndk 'toolchains/llvm/prebuilt/windows-x86_64/bin'
    $compiler = Join-Path $llvm 'clang++.exe'
    if (!(Test-Path -LiteralPath $compiler)) { throw 'NDK compiler not found. Check -Sdk / -Ndk.' }
    New-Item -ItemType Directory -Force $build | Out-Null
    $version = Checked 'NDK version' $compiler @('--version')
    $report.ndk_compiler = ($version -split "`n")[0]
    $targets = @(
        @{abi='arm64-v8a';driver='aarch64-linux-android23-clang++.cmd';machine=183;elfClass=2},
        @{abi='armeabi-v7a';driver='armv7a-linux-androideabi23-clang++.cmd';machine=40;elfClass=1}
    )
    foreach ($target in $targets) {
        $binary = Join-Path $build ("smoke-" + $target.abi)
        $driver = Join-Path $llvm $target.driver
        Checked "Compile $($target.abi)" $driver @('-std=c++17','-O2','-static-libstdc++','-Wall','-Wextra','-Werror', (Join-Path $PSScriptRoot 'native/toolchain-smoke.cpp'), '-o',$binary) | Out-Null
        $header = [IO.File]::ReadAllBytes($binary)
        if ($header.Length -lt 20 -or $header[0] -ne 127 -or $header[1] -ne 69 -or $header[2] -ne 76 -or $header[3] -ne 70 -or $header[4] -ne $target.elfClass -or $header[5] -ne 1 -or [BitConverter]::ToUInt16($header,18) -ne $target.machine) {
            throw "Invalid ELF for $($target.abi)"
        }
        $report.binaries += [ordered]@{abi=$target.abi;elf_machine=$target.machine;bytes=$header.Length;sha256=(Get-FileHash -LiteralPath $binary -Algorithm SHA256).Hash;executed=$false}
    }
    $report.native_build_verified = $true
    if (!$Adb) {
        $found = Get-Command adb -ErrorAction SilentlyContinue
        if ($found) { $Adb = $found.Source } else { $Adb = Join-Path $Sdk 'platform-tools/adb.exe' }
    }
    if (!$script:deviceSerial) {
        $inventory = Checked 'Connected devices' $Adb @('devices') -Sensitive
        $matching = @()
        foreach ($line in ($inventory -split "`n")) {
            if ($line.Trim() -match '^(\S+)\s+device$') {
                $candidate = $Matches[1]
                $model = @(& $Adb '-s' $candidate 'shell' 'getprop' 'ro.product.model' 2>&1) -join ''
                if ($LASTEXITCODE -eq 0 -and $model -match 'VNS[-_]L21') { $matching += $candidate }
            }
        }
        # The serial-containing inventory output is deliberately omitted from report steps.
        if ($matching.Count -ne 1) { throw 'Connect exactly one authorised Huawei VNS-L21, or select a device explicitly with -Serial.' }
        $script:deviceSerial = $matching[0]
    }
    $model = Checked 'Device model' $Adb @('-s',$script:deviceSerial,'shell','getprop','ro.product.model')
    $api = Checked 'Device API' $Adb @('-s',$script:deviceSerial,'shell','getprop','ro.build.version.sdk')
    $abisText = Checked 'Device ABI list' $Adb @('-s',$script:deviceSerial,'shell','getprop','ro.product.cpu.abilist')
    $abis = $abisText.Split(',')
    $report.device = [ordered]@{model=$model;api=$api;abis=$abis}
    Checked 'Create temporary probe directory' $Adb @('-s',$script:deviceSerial,'shell','mkdir','-p',$remote) | Out-Null
    $remoteCreated = $true
    $executed = 0
    foreach ($binaryInfo in $report.binaries) {
        if ($abis -notcontains $binaryInfo.abi) { continue }
        $name = 'smoke-' + $binaryInfo.abi
        $local = Join-Path $build $name
        Checked "Push $($binaryInfo.abi) probe" $Adb @('-s',$script:deviceSerial,'push',$local,"$remote/$name") | Out-Null
        Checked "Set probe executable $($binaryInfo.abi)" $Adb @('-s',$script:deviceSerial,'shell','chmod','700',"$remote/$name") | Out-Null
        $result = Checked "Run $($binaryInfo.abi) probe" $Adb @('-s',$script:deviceSerial,'shell',"$remote/$name")
        if ($result -cne $expected) { throw "Incorrect result for $($binaryInfo.abi): $(Redact $result)" }
        $binaryInfo.executed = $true
        $executed++
    }
    if (!$executed) { throw 'No built ABI is supported by the selected device.' }
    $report.device_execution_verified = $true
    $report.status = 'pass'
    Write-Host 'PASS: native C++ compiled for both ARM ABIs; supported device ABIs executed with the expected result.'
} catch {
    $report.status = 'fail'
    $report.error = Redact $_.Exception.Message
    Write-Host "FAIL: $($report.error)"
} finally {
    if ($remoteCreated) {
        try {
            Checked 'Remove temporary probes' $Adb @('-s',$script:deviceSerial,'shell','rm','-f',"$remote/smoke-arm64-v8a","$remote/smoke-armeabi-v7a") | Out-Null
            Checked 'Remove empty temporary directory' $Adb @('-s',$script:deviceSerial,'shell','rmdir',$remote) | Out-Null
        } catch {
            $report.cleanup_warning = Redact $_.Exception.Message
            Write-Host "Cleanup warning: $($report.cleanup_warning)"
        }
    }
    $report.steps = @($script:steps)
    New-Item -ItemType Directory -Force (Split-Path $ReportPath -Parent) | Out-Null
    $report | ConvertTo-Json -Depth 8 | Set-Content -Encoding utf8 -LiteralPath $ReportPath
    Write-Host "Report: $ReportPath"
}
if ($report.status -ne 'pass') { exit 1 }
