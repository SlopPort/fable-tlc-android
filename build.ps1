param(
    [Parameter(Mandatory)][string]$WindowsCompiler,
    [Parameter(Mandatory)][string]$Ndk,
    [string]$Adb
)

$ErrorActionPreference = 'Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
$expected = 'checksum=5b97d82c'
$source = Join-Path $PSScriptRoot 'probe.c'
$build = Join-Path $PSScriptRoot 'build'
$llvm = Join-Path $Ndk 'toolchains/llvm/prebuilt/windows-x86_64/bin'
New-Item -ItemType Directory -Force $build | Out-Null

function Invoke-Checked {
    param([string]$Program, [string[]]$Arguments)
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "Polecenie zakończyło się błędem (${LASTEXITCODE}): $Program"
    }
}

function Confirm-Probe {
    param([string]$Target, [string[]]$OutputLines)
    if ($OutputLines -cnotcontains $expected) {
        throw "Nieprawidłowa suma kontrolna dla $Target."
    }
    Write-Output "$Target $($OutputLines -join ' ')"
}

$flags = @('-std=c11', '-O2', '-Wall', '-Wextra', '-Werror')
$windows = Join-Path $build 'probe-windows.exe'
Invoke-Checked $WindowsCompiler ($flags + @($source, '-o', $windows))
Confirm-Probe 'Windows' (Invoke-Checked $windows @())

$targets = @{
    'armeabi-v7a' = 'armv7a-linux-androideabi23-clang.cmd'
    'arm64-v8a' = 'aarch64-linux-android23-clang.cmd'
}
foreach ($abi in ($targets.Keys | Sort-Object)) {
    $binary = Join-Path $build "probe-$abi"
    Invoke-Checked (Join-Path $llvm $targets[$abi]) ($flags + @($source, '-o', $binary))
    Write-Output "Skompilowano Android $abi (API 23)"
}

if ($Adb) {
    $abis = (Invoke-Checked $Adb @('shell', 'getprop', 'ro.product.cpu.abilist')) -join ''
    $abi = $abis.Trim().Split(',') | Where-Object { $targets.ContainsKey($_) } | Select-Object -First 1
    if (-not $abi) {
        throw 'Urządzenie nie zgłosiło obsługiwanej architektury ARM.'
    }
    $remote = "/data/local/tmp/slopport-$([guid]::NewGuid().ToString('N'))"
    try {
        Invoke-Checked $Adb @('push', (Join-Path $build "probe-$abi"), $remote) | Out-Null
        Invoke-Checked $Adb @('shell', 'chmod', '700', $remote)
        Confirm-Probe "Android $abi" (Invoke-Checked $Adb @('shell', $remote))
    } finally {
        Invoke-Checked $Adb @('shell', 'rm', '-f', $remote)
    }
}
