param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial,[string]$ApkDirectory)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
if(!$ApkDirectory){$ApkDirectory=Join-Path $root 'build/android'}
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'ADB facing command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';runs=@();apk_sha256=(Get-FileHash "$ApkDirectory/SlopPort.apk").Hash;tests_sha256=(Get-FileHash "$ApkDirectory/SlopPort-tests.apk").Hash}
try{
 foreach($abi in @('armeabi-v7a','arm64-v8a')){
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi',$abi,'-r',"$ApkDirectory/$apk") | Out-Null}
  $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','org.slopport.fable.tests/.CutsceneFacingChecks')
  $line=@($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: report=*'})
  if($line.Count -ne 1 -or $output -notmatch 'INSTRUMENTATION_CODE: -1'){throw "Facing test failed: $output"}
  $row=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
  if($row.status -ne 'pass' -or $row.cases -ne 1976 -or $row.angle_observations -ne 3952 -or $row.constructor_observations -ne 2000 -or $row.invalid_rejected -ne 10 -or $row.process_64_bit -ne ($abi -eq 'arm64-v8a')){throw 'Incomplete facing coverage'}
  $report.runs+=@{abi=$abi;result=$row};Write-Output "PASS facing $abi"
 }
 $report.status='pass'
}finally{
 foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$ApkDirectory/$apk") | Out-Null}
 $folder="$root/build/cutscene-facing";New-Item -ItemType Directory -Force $folder | Out-Null
 $report | ConvertTo-Json -Depth 10 | Set-Content "$folder/device.json" -Encoding utf8
}
