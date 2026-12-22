param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'ADB process-test command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';scope='WalkActivity world save across force-stopped target processes per ABI';runs=@();apk_sha256=(Get-FileHash "$root/build/android/SlopPort.apk").Hash;tests_sha256=(Get-FileHash "$root/build/android/SlopPort-tests.apk").Hash}
try{
 foreach($abi in @('armeabi-v7a','arm64-v8a')){
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi',$abi,'-r',"$root/build/android/$apk") | Out-Null}
  $phases=@()
  foreach($phase in @('seed','recover','cleanup')){
   Run-Adb @('-s',$Serial,'shell','am','force-stop','org.slopport.fable') | Out-Null
   $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','-e','phase',$phase,'org.slopport.fable.tests/.WalkSaveRestartChecks')
   $line=@($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: report=*'})
   if($line.Count -ne 1 -or $output -notmatch 'INSTRUMENTATION_CODE: -1'){throw "Save process phase failed: ${phase}: $output"}
   $row=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
   if($row.status -ne 'pass' -or $row.phase -ne $phase){throw 'Invalid process phase result'}
   if($phase -ne 'cleanup' -and (!$row.drawable_limbo_separated -or $row.invalid_direct_models -ne 4)){throw 'Missing creature state behavior checks'}
   if($phase -eq 'recover' -and ($row.creature_matrix_values -le 32 -or $row.creature_matrix_values % 16 -ne 0 -or $row.invalid_creature_states -ne 15 -or !$row.signed_zero_restored -or !$row.legacy_v6_actor_migration -or $row.physics_values -ne 224)){throw 'Incomplete v8 creature recovery coverage'}
   $phases+= $row
  }
  if(@($phases.pid | Sort-Object -Unique).Count -ne 3){throw 'Process IDs did not change'}
  $report.runs+=@{abi=$abi;phases=$phases};Write-Output "PASS process recovery $abi"
 }
 $report.status='pass'
}finally{
 foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$root/build/android/$apk") | Out-Null}
 $folder="$root/build/walk-save-restart";New-Item -ItemType Directory -Force $folder | Out-Null
 $report | ConvertTo-Json -Depth 10 | Set-Content "$folder/device.json" -Encoding utf8
}
