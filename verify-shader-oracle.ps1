param([string]$AssetPath=(Join-Path $PSScriptRoot 'build/shader-oracle/expected.json'))
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
$output=Join-Path $PSScriptRoot 'build/shader-oracle'
& python "$PSScriptRoot/tools/shader_oracle_manifest.py" --folder $output
if($LASTEXITCODE -ne 0){throw 'Original shader preparation failed'}
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=(& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
if(!$installation){throw 'Existing Visual C++ tools required'}
$shaderMsvc=@(Get-ChildItem "$installation/VC/Tools/MSVC" -Directory | Sort-Object Name)[-1].FullName
$shaderKits=Join-Path ${env:ProgramFiles(x86)} 'Windows Kits/10'
$shaderSdk=@(Get-ChildItem "$shaderKits/Lib" -Directory | Where-Object {Test-Path "$($_.FullName)/um/x86/kernel32.lib"} | Sort-Object Name)[-1].Name
$oldInclude=$env:INCLUDE;$oldLib=$env:LIB;$oldPath=$env:PATH
try{
 $env:INCLUDE="$shaderMsvc/include;$shaderKits/Include/$shaderSdk/ucrt;$shaderKits/Include/$shaderSdk/shared;$shaderKits/Include/$shaderSdk/um"
 $env:LIB="$shaderMsvc/lib/x86;$shaderKits/Lib/$shaderSdk/ucrt/x86;$shaderKits/Lib/$shaderSdk/um/x86"
 $env:PATH="$shaderMsvc/bin/Hostx64/x86;$oldPath"
 & "$shaderMsvc/bin/Hostx64/x86/cl.exe" /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT "$PSScriptRoot/tools/windows-shader-oracle.cpp" "/Fo$output/oracle.obj" "/Fe$output/oracle.exe" /link /MACHINE:X86 d3d9.lib user32.lib
 if($LASTEXITCODE -ne 0){throw 'Shader oracle compilation failed'}
 & "$output/oracle.exe" "$output/diffuse.bin" "$output/windows-grid.rgba" > "$output/windows.tsv"
 if($LASTEXITCODE -ne 0){throw 'Original shader execution failed'}
 & python "$PSScriptRoot/tools/shader_oracle_manifest.py" --folder $output --asset $AssetPath
 if($LASTEXITCODE -ne 0){throw 'Shader observation validation failed'}
}finally{$env:INCLUDE=$oldInclude;$env:LIB=$oldLib;$env:PATH=$oldPath}
