param([Parameter(Mandatory=$true)][string]$PackedInput,[Parameter(Mandatory=$true)][string]$FloatOutput)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=(& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
if(!$installation){throw 'Existing Visual C++ x86 tools required'}
$normalMsvc=@(Get-ChildItem "$installation/VC/Tools/MSVC" -Directory | Sort-Object Name)[-1].FullName
$normalKits=Join-Path ${env:ProgramFiles(x86)} 'Windows Kits/10'
$normalSdk=@(Get-ChildItem "$normalKits/Lib" -Directory | Where-Object {Test-Path "$($_.FullName)/um/x86/kernel32.lib"} | Sort-Object Name)[-1].Name
$output=Join-Path $PSScriptRoot 'build/placement-oracle'
New-Item -ItemType Directory -Force $output | Out-Null
$oldInclude=$env:INCLUDE;$oldLib=$env:LIB;$oldPath=$env:PATH
try{
 $env:INCLUDE="$normalMsvc/include;$normalKits/Include/$normalSdk/ucrt;$normalKits/Include/$normalSdk/shared;$normalKits/Include/$normalSdk/um"
 $env:LIB="$normalMsvc/lib/x86;$normalKits/Lib/$normalSdk/ucrt/x86;$normalKits/Lib/$normalSdk/um/x86"
 $env:PATH="$normalMsvc/bin/Hostx64/x86;$oldPath"
 & "$normalMsvc/bin/Hostx64/x86/cl.exe" /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /D_CRT_SECURE_NO_WARNINGS "$PSScriptRoot/tools/windows-placement-oracle.cpp" "/Fo$output/oracle.obj" "/Fe$output/oracle.exe" /link /MACHINE:X86
 if($LASTEXITCODE -ne 0){throw 'Normal oracle compilation failed'}
 & "$output/oracle.exe" ([IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../Fable.exe'))) ([IO.Path]::GetFullPath($PackedInput)) ([IO.Path]::GetFullPath($FloatOutput))
 if($LASTEXITCODE -ne 0){throw 'Original normal conversion failed'}
 & "$normalMsvc/bin/Hostx64/x86/cl.exe" /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /D_CRT_SECURE_NO_WARNINGS "$PSScriptRoot/tools/windows-placement-reader.cpp" "/Fo$output/reader.obj" "/Fe$output/reader.exe" /link /MACHINE:X86
 if($LASTEXITCODE -ne 0){throw 'Native placement reader compilation failed'}
}finally{$env:INCLUDE=$oldInclude;$env:LIB=$oldLib;$env:PATH=$oldPath}
