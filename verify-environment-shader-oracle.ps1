param([Parameter(Mandatory=$true)][string]$ShaderInput,[Parameter(Mandatory=$true)][string]$ObservationOutput,[switch]$Sampling)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=(& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
if(!$installation){throw 'Existing Visual C++ x86 tools required'}
$normalMsvc=@(Get-ChildItem "$installation/VC/Tools/MSVC" -Directory | Sort-Object Name)[-1].FullName
$normalKits=Join-Path ${env:ProgramFiles(x86)} 'Windows Kits/10'
$normalSdk=@(Get-ChildItem "$normalKits/Lib" -Directory | Where-Object {Test-Path "$($_.FullName)/um/x86/kernel32.lib"} | Sort-Object Name)[-1].Name
$output=Join-Path $PSScriptRoot 'build/environment-shader-oracle'
New-Item -ItemType Directory -Force $output | Out-Null
$oldInclude=$env:INCLUDE;$oldLib=$env:LIB;$oldPath=$env:PATH
try{
 $env:INCLUDE="$normalMsvc/include;$normalKits/Include/$normalSdk/ucrt;$normalKits/Include/$normalSdk/shared;$normalKits/Include/$normalSdk/um"
 $env:LIB="$normalMsvc/lib/x86;$normalKits/Lib/$normalSdk/ucrt/x86;$normalKits/Lib/$normalSdk/um/x86"
 $env:PATH="$normalMsvc/bin/Hostx64/x86;$oldPath"
 & "$normalMsvc/bin/Hostx64/x86/cl.exe" /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /D_CRT_SECURE_NO_WARNINGS "$PSScriptRoot/tools/windows-environment-shader-oracle.cpp" "/Fo$output/oracle.obj" "/Fe$output/oracle.exe" /link /MACHINE:X86 d3d9.lib user32.lib
 if($LASTEXITCODE -ne 0){throw 'Environment shader oracle compilation failed'}
 if($Sampling){ & "$output/oracle.exe" ([IO.Path]::GetFullPath($ShaderInput)) sampling > $ObservationOutput }
 else { & "$output/oracle.exe" ([IO.Path]::GetFullPath($ShaderInput)) > $ObservationOutput }
 if($LASTEXITCODE -ne 0){throw 'Original environment shader execution failed'}
}finally{$env:INCLUDE=$oldInclude;$env:LIB=$oldLib;$env:PATH=$oldPath}

