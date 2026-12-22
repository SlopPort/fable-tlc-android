param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'ADB quest-test command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';runs=@();apk_sha256=(Get-FileHash "$root/build/android/SlopPort.apk").Hash;tests_sha256=(Get-FileHash "$root/build/android/SlopPort-tests.apk").Hash}
try{
 foreach($abi in @('armeabi-v7a','arm64-v8a')){
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi',$abi,'-r',"$root/build/android/$apk") | Out-Null}
  $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','org.slopport.fable.tests/.QuestSaveChecks')
  $line=@($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: report=*'})
  if($line.Count -ne 1 -or $output -notmatch 'INSTRUMENTATION_CODE: -1'){throw "Quest save test failed: $output"}
  $row=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
  if($row.status -ne 'pass' -or !$row.partial_combat_resumed -or !$row.victim_penalty_once -or !$row.counter_triggers_autosave -or !$row.legacy_defaults -or !$row.gift_is_not_quest_completion -or !$row.gift_progress_restored -or !$row.legacy_gift_completion_corrected -or !$row.outro_request_saved){throw 'Incomplete quest save coverage'}
  $report.runs+=@{abi=$abi;result=$row};Write-Output "PASS quest save $abi"
 }
 $report.status='pass'
}finally{
 foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$root/build/android/$apk") | Out-Null}
 $folder="$root/build/quest-save-counters";New-Item -ItemType Directory -Force $folder | Out-Null
 $report | ConvertTo-Json -Depth 10 | Set-Content "$folder/device.json" -Encoding utf8
}
