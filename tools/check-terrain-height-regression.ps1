param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial,[Parameter(Mandatory=$true)][string]$ApkDirectory)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$old="$root/build/camera-world-apks/SlopPort.apk"
$oldHash=(Get-FileHash $old).Hash.ToLowerInvariant()
if($oldHash -ne '07f5b083c56e13f688b32561eca883da024bdebe8c39427ced97c9debe4a01d0'){throw 'Unexpected previous APK'}
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'Regression ADB command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';old_apk_sha256=$oldHash;tests_sha256=(Get-FileHash "$ApkDirectory/SlopPort-tests.apk").Hash.ToLowerInvariant()}
$started=$false
try{
 Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',$old) | Out-Null
 Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$ApkDirectory/SlopPort-tests.apk") | Out-Null
 $path=(Run-Adb @('-s',$Serial,'shell','pm','path','org.slopport.fable')).Trim()
 if(!$path.StartsWith('package:')){throw 'Previous installed package unavailable'}
 $installed=Run-Adb @('-s',$Serial,'shell','sha256sum',$path.Substring(8))
 if(($installed -split '\s+')[0] -ne $oldHash){throw 'Previous installed package identity mismatch'}
 $report.previous_installed_identity_checked=$true
 Run-Adb @('-s',$Serial,'shell','am','force-stop','org.slopport.fable') | Out-Null
 $started=$true
 $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi','arm64-v8a','-w','-e','phase','run','org.slopport.fable.tests/.CutsceneWorldChecks')
 if($output -notmatch 'failure=java.lang.AssertionError: Terrain height retail/' -or $output -notmatch 'INSTRUMENTATION_CODE: 0'){throw "Expected previous height mismatch was not observed: $output"}
 $report.expected_failure=($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: failure=*'}) -join ''
}finally{
 Run-Adb @('-s',$Serial,'shell','am','force-stop','org.slopport.fable') | Out-Null
 try{
  if($started){$cleanup=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi','arm64-v8a','-w','-e','phase','cleanup','org.slopport.fable.tests/.CutsceneWorldChecks');if($cleanup -notmatch 'INSTRUMENTATION_CODE: -1'){throw 'Regression probe cleanup failed'}}
 }finally{
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$ApkDirectory/$apk") | Out-Null}
 }
}
$report.status='pass';$report.profile_cleaned=$true;$report.new_pair_restored=$true
$report | ConvertTo-Json | Set-Content "$root/build/terrain-height-negative.json" -Encoding utf8
Write-Output 'PASS: previous production APK fails the new retail-height regression; probe cleaned and new pair restored'
