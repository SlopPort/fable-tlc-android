param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'ADB process-test command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';scope='SaveSlot recovery from prepared interrupted-commit file state across target process restart';runs=@();apk_sha256=(Get-FileHash "$root/build/android/SlopPort.apk").Hash;tests_sha256=(Get-FileHash "$root/build/android/SlopPort-tests.apk").Hash}
try{
 foreach($abi in @('armeabi-v7a','arm64-v8a')){
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi',$abi,'-r',"$root/build/android/$apk") | Out-Null}
  $phases=@()
  foreach($phase in @('interrupted-seed','interrupted-recover')){
   Run-Adb @('-s',$Serial,'shell','am','force-stop','org.slopport.fable') | Out-Null
   $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','-e','phase',$phase,'org.slopport.fable.tests/.SaveRestartChecks')
   $line=@($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: report=*'})
   if($line.Count -ne 1 -or $output -notmatch 'INSTRUMENTATION_CODE: -1'){throw "Save process phase failed: $phase"}
   $row=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
   if($row.status -ne 'pass' -or $row.phase -ne $phase){throw 'Invalid process phase result'}
   $phases+= $row
  }
  if(@($phases.pid | Sort-Object -Unique).Count -ne 2){throw 'Process IDs did not change'}
  $report.runs+=@{abi=$abi;phases=$phases};Write-Output "PASS process recovery $abi"
 }
 $report.status='pass'
}finally{
 foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$root/build/android/$apk") | Out-Null}
 $folder="$root/build/save-interrupted-commit";New-Item -ItemType Directory -Force $folder | Out-Null
 $report | ConvertTo-Json -Depth 10 | Set-Content "$folder/device.json" -Encoding utf8
}
