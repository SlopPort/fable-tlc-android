param([string]$Executable=(Join-Path $PSScriptRoot '../Fable.exe'))
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
$expected='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
if((Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash -ne $expected){throw 'Unsupported retail executable identity for the bounded Windows oracle.'}
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=(& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
if(!$installation){throw 'Windows oracle requires the existing Visual C++ x86 build tools.'}
$msvc=@(Get-ChildItem "$installation/VC/Tools/MSVC" -Directory | Sort-Object Name)[-1].FullName
$kits=Join-Path ${env:ProgramFiles(x86)} 'Windows Kits/10'
$sdk=@(Get-ChildItem "$kits/Lib" -Directory | Where-Object {Test-Path "$($_.FullName)/um/x86/kernel32.lib"} | Sort-Object Name)[-1].Name
$output=Join-Path $PSScriptRoot 'build/terrain-water-oracle'
New-Item -ItemType Directory -Force $output | Out-Null
$oldInclude=$env:INCLUDE;$oldLib=$env:LIB;$oldPath=$env:PATH
try {
 $env:INCLUDE="$msvc/include;$kits/Include/$sdk/ucrt;$kits/Include/$sdk/shared;$kits/Include/$sdk/um"
 $env:LIB="$msvc/lib/x86;$kits/Lib/$sdk/ucrt/x86;$kits/Lib/$sdk/um/x86"
 $env:PATH="$msvc/bin/Hostx64/x86;$oldPath"
 & "$msvc/bin/Hostx64/x86/cl.exe" /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /D_CRT_SECURE_NO_WARNINGS "$PSScriptRoot/tools/windows-terrain-water-oracle.cpp" "/Fo$output/oracle.obj" "/Fe$output/windows-terrain-water-oracle.exe" /link /MACHINE:X86
 if($LASTEXITCODE -ne 0){throw 'Windows oracle compilation failed'}
 & python "$PSScriptRoot/tools/make_terrain_water_inputs.py" "$output"
 if($LASTEXITCODE -ne 0){throw 'Camera input generation failed'}
 & python -c 'import subprocess,sys; output=open(sys.argv[4],chr(119)+chr(98)); result=subprocess.run(sys.argv[1:4],stdout=output); output.close(); sys.exit(result.returncode)' "$output/windows-terrain-water-oracle.exe" ([IO.Path]::GetFullPath($Executable)) "$output/oracle-inputs.tsv" "$output/windows.tsv"
 if($LASTEXITCODE -ne 0){throw 'Original Windows code boundary execution failed'}
 & python "$PSScriptRoot/tools/make_terrain_water_retail.py" "$output"
 if($LASTEXITCODE -ne 0){throw 'Terrain water retail generation failed'}
 & python -c 'import subprocess,sys; output=open(sys.argv[4],chr(119)+chr(98)); result=subprocess.run(sys.argv[1:4],stdout=output); output.close(); sys.exit(result.returncode)' "$output/windows-terrain-water-oracle.exe" ([IO.Path]::GetFullPath($Executable)) "$output/retail-inputs.tsv" "$output/retail-windows.tsv"
 if($LASTEXITCODE -ne 0){throw 'Original terrain water retail execution failed'}
 & python "$PSScriptRoot/tools/verify_terrain_water_trace.py" "$output"
 if($LASTEXITCODE -ne 0){throw 'Common camera trace verification failed'}
} finally {$env:INCLUDE=$oldInclude;$env:LIB=$oldLib;$env:PATH=$oldPath}
