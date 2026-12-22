param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'ADB entity cache command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';runs=@();apk_sha256=(Get-FileHash "$root/build/android/SlopPort.apk").Hash;tests_sha256=(Get-FileHash "$root/build/android/SlopPort-tests.apk").Hash}
try{
 foreach($abi in @('armeabi-v7a','arm64-v8a')){
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi',$abi,'-r',"$root/build/android/$apk") | Out-Null}
  $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','org.slopport.fable.tests/.CutsceneEntityChecks')
  $line=@($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: report=*'})
  if($line.Count -ne 1 -or $output -notmatch 'INSTRUMENTATION_CODE: -1'){throw "Entity cache test failed: $output"}
  $row=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
  if($row.registry_cases -ne 64 -or !$row.registry_lifecycle){throw 'Incomplete managed registry coverage'}
  if($row.status -ne 'pass' -or $row.pose_observations -ne 6144 -or $row.enumeration_observations -ne 16384 -or !$row.detached_pose -or !$row.reentrant_rejected -or $row.process_64_bit -ne ($abi -eq 'arm64-v8a')){throw 'Incomplete entity cache coverage'}
  $report.runs+=@{abi=$abi;result=$row};Write-Output "PASS entity cache $abi"
 }
 $report.status='pass'
}finally{
 foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$root/build/android/$apk") | Out-Null}
 $folder="$root/build/cutscene-entity";New-Item -ItemType Directory -Force $folder | Out-Null
 $report | ConvertTo-Json -Depth 10 | Set-Content "$folder/device.json" -Encoding utf8
}
