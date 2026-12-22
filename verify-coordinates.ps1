param([string]$Serial,[string]$Sdk="$env:LOCALAPPDATA/Android/Sdk",[string]$Executable=(Join-Path $PSScriptRoot '../Fable.exe'))
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
function Run([string]$program,[string[]]$arguments) {
 $ErrorActionPreference='Continue';$result=@(& $program @arguments 2>&1);if($LASTEXITCODE -ne 0){throw "Coordinate verification failed: $($result -join [Environment]::NewLine)"};return ($result -join "`n").Trim()
}
$output=Join-Path $PSScriptRoot 'build/coordinates';New-Item -ItemType Directory -Force $output | Out-Null
Run python @("$PSScriptRoot/tools/make_coordinate_vectors.py",'--data',"$PSScriptRoot/../data",'--exe',$Executable,'--output',$output) | Out-Null
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=(& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1)
if(!$installation){throw 'Visual C++ x86 tools required'}
$msvc=@(Get-ChildItem "$installation/VC/Tools/MSVC" -Directory | Sort-Object Name)[-1].FullName
$kits=Join-Path ${env:ProgramFiles(x86)} 'Windows Kits/10'
$sdkVersion=@(Get-ChildItem "$kits/Lib" -Directory | Where-Object {Test-Path "$($_.FullName)/um/x86/kernel32.lib"} | Sort-Object Name)[-1].Name
$oldInclude=$env:INCLUDE;$oldLib=$env:LIB;$oldPath=$env:PATH
try {
 $env:INCLUDE="$msvc/include;$kits/Include/$sdkVersion/ucrt;$kits/Include/$sdkVersion/shared;$kits/Include/$sdkVersion/um"
 $env:LIB="$msvc/lib/x86;$kits/Lib/$sdkVersion/ucrt/x86;$kits/Lib/$sdkVersion/um/x86";$env:PATH="$msvc/bin/Hostx64/x86;$oldPath"
 Run "$msvc/bin/Hostx64/x86/cl.exe" @('/nologo','/std:c++17','/EHsc','/W4','/WX','/O2','/MT','/D_CRT_SECURE_NO_WARNINGS',"$PSScriptRoot/tools/windows-placement-oracle.cpp","/Fo$output/oracle.obj","/Fe$output/oracle.exe",'/link','/MACHINE:X86') | Out-Null
 Run "$output/oracle.exe" @([IO.Path]::GetFullPath($Executable),"$output/inputs.bin","$output/windows.bin") | Out-Null
} finally {$env:INCLUDE=$oldInclude;$env:LIB=$oldLib;$env:PATH=$oldPath}
$adb=Join-Path $Sdk 'platform-tools/adb.exe';$llvm=Join-Path $Sdk 'ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin'
if(!$Serial){
 $matching=@();$inventory=Run $adb @('devices')
 foreach($line in ($inventory -split "`n")){if($line.Trim() -match '^(\S+)\s+device$'){$candidate=$Matches[1];$model=Run $adb @('-s',$candidate,'shell','getprop','ro.product.model');if($model -match '^VNS-L21$'){$matching+=$candidate}}}
 if($matching.Count -ne 1){throw 'Connect exactly one Huawei VNS-L21'};$Serial=$matching[0]
}
$model=Run $adb @('-s',$Serial,'shell','getprop','ro.product.model');if($model -ne 'VNS-L21'){throw 'Coordinate runner requires authorised Huawei VNS-L21'}
$report=[ordered]@{schema=1;status='running';device=$model;inputs_sha256=(Get-FileHash "$output/inputs.bin").Hash;windows_sha256=(Get-FileHash "$output/windows.bin").Hash;results=@()}
$damaged=[IO.File]::ReadAllBytes("$output/windows.bin");$changed=[BitConverter]::GetBytes([float]([BitConverter]::ToSingle($damaged,4)+1));[Array]::Copy($changed,0,$damaged,4,4);[IO.File]::WriteAllBytes("$output/damaged.bin",$damaged)
$remote='/data/local/tmp/slopport-coordinates-'+[guid]::NewGuid().ToString('N');$created=$false
try {
 Run $adb @('-s',$Serial,'shell','mkdir',$remote) | Out-Null;$created=$true
 foreach($file in @('inputs.bin','windows.bin','damaged.bin')){Run $adb @('-s',$Serial,'push',"$output/$file","$remote/$file") | Out-Null}
 foreach($target in @(@('armeabi-v7a','armv7a-linux-androideabi23-clang++.cmd'),@('arm64-v8a','aarch64-linux-android23-clang++.cmd'))){
  $abi=$target[0];$binary="$output/check-$abi"
  Run "$llvm/$($target[1])" @('-std=c++17','-O2','-fno-fast-math','-ffp-contract=off','-static-libstdc++','-Wall','-Wextra','-Werror',"$PSScriptRoot/native/coordinate-checks.cpp",'-o',$binary) | Out-Null
  Run $adb @('-s',$Serial,'push',$binary,"$remote/check-$abi") | Out-Null
  Run $adb @('-s',$Serial,'shell','chmod','700',"$remote/check-$abi") | Out-Null
  $result=(Run $adb @('-s',$Serial,'shell',"$remote/check-$abi","$remote/inputs.bin","$remote/windows.bin")) | ConvertFrom-Json
  if($result.status -ne 'pass' -or $result.windows_cases -ne 1107){throw 'Incomplete coordinate result'}
  $ErrorActionPreference='Continue';$negative=@(& $adb '-s' $Serial 'shell' "$remote/check-$abi" "$remote/inputs.bin" "$remote/damaged.bin" 2>&1)
  $ErrorActionPreference='Stop';if($LASTEXITCODE -eq 0 -or ($negative -join '') -notmatch 'Coordinate assertion failed'){throw 'Damaged Windows reference was not rejected'}
  $report.results += [ordered]@{abi=$abi;binary_sha256=(Get-FileHash $binary).Hash;checks=$result;damaged_reference_rejected=$true}
 }
 $report.status='pass'
} finally {
 if($created){foreach($file in @('inputs.bin','windows.bin','damaged.bin','check-armeabi-v7a','check-arm64-v8a')){Run $adb @('-s',$Serial,'shell','rm','-f',"$remote/$file") | Out-Null};Run $adb @('-s',$Serial,'shell','rmdir',$remote) | Out-Null}
 $report | ConvertTo-Json -Depth 8 | Set-Content -Encoding utf8 "$output/device.json"
}
Write-Host 'PASS: coordinate transforms matched original PC code on both Huawei ARM ABIs.'
