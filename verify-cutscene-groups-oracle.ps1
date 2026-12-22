param([string]$Executable=(Join-Path $PSScriptRoot '../Fable.exe'),[switch]$DispatchOracleReady)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
if(!$DispatchOracleReady){& "$PSScriptRoot/verify-cutscene-dispatch-oracle.ps1" -Executable $Executable;if($LASTEXITCODE -ne 0){throw 'Lexical oracle failed'}}
$expected='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
if((Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash -ne $expected){throw 'Unsupported retail executable identity for the bounded Windows oracle.'}
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=(& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
if(!$installation){throw 'Windows oracle requires the existing Visual C++ x86 build tools.'}
$msvc=@(Get-ChildItem "$installation/VC/Tools/MSVC" -Directory | Sort-Object Name)[-1].FullName
$kits=Join-Path ${env:ProgramFiles(x86)} 'Windows Kits/10'
$sdk=@(Get-ChildItem "$kits/Lib" -Directory | Where-Object {Test-Path "$($_.FullName)/um/x86/kernel32.lib"} | Sort-Object Name)[-1].Name
$output=Join-Path $PSScriptRoot 'build/cutscene-groups-oracle'
New-Item -ItemType Directory -Force $output | Out-Null
$oldInclude=$env:INCLUDE;$oldLib=$env:LIB;$oldPath=$env:PATH
try {
 $env:INCLUDE="$msvc/include;$kits/Include/$sdk/ucrt;$kits/Include/$sdk/shared;$kits/Include/$sdk/um"
 $env:LIB="$msvc/lib/x86;$kits/Lib/$sdk/ucrt/x86;$kits/Lib/$sdk/um/x86"
 $env:PATH="$msvc/bin/Hostx64/x86;$oldPath"
 & "$msvc/bin/Hostx64/x86/cl.exe" /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /D_CRT_SECURE_NO_WARNINGS "$PSScriptRoot/tools/windows-cutscene-groups-oracle.cpp" "/Fo$output/oracle.obj" "/Fe$output/windows-cutscene-groups-oracle.exe" /link /MACHINE:X86
 if($LASTEXITCODE -ne 0){throw 'Windows oracle compilation failed'}
 & python "$PSScriptRoot/tools/audit_cutscene_groups.py" $Executable "$PSScriptRoot/build/cutscene-dispatch-oracle" "$output"
 if($LASTEXITCODE -ne 0){throw 'Lexer fixtures failed'}
 & "$output/windows-cutscene-groups-oracle.exe" ([IO.Path]::GetFullPath($Executable)) "$output/blocks.tsv" "$PSScriptRoot/build/cutscene-dispatch-oracle/inputs.txt" > "$output/windows.tsv"
 if($LASTEXITCODE -ne 0){throw 'Original Windows code boundary execution failed'}
 & python "$PSScriptRoot/tools/verify_cutscene_groups_trace.py" "$output/windows.tsv" --exe $Executable --folder "$output" --output "$output/report.json"
 if($LASTEXITCODE -ne 0){throw 'Original cutscene selection verification failed'}
} finally {$env:INCLUDE=$oldInclude;$env:LIB=$oldLib;$env:PATH=$oldPath}
