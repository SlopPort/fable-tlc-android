param([string]$Adb='adb',[Parameter(Mandatory=$true)][string]$Serial,[string]$ApkDirectory)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
if(!$ApkDirectory){$ApkDirectory=Join-Path $root 'build/android'}
function Run-Adb([string[]]$Arguments){$result=@(& $Adb @Arguments 2>&1);if($LASTEXITCODE -ne 0){throw 'ADB cutscene-test command failed'};return ($result -join "`n")}
$report=[ordered]@{status='running';runs=@();apk_sha256=(Get-FileHash "$ApkDirectory/SlopPort.apk").Hash;tests_sha256=(Get-FileHash "$ApkDirectory/SlopPort-tests.apk").Hash}
try{
 foreach($abi in @('armeabi-v7a','arm64-v8a')){
  foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi',$abi,'-r',"$ApkDirectory/$apk") | Out-Null}
  foreach($phase in @('run','cleanup')){
   Run-Adb @('-s',$Serial,'shell','am','force-stop','org.slopport.fable') | Out-Null
   $output=Run-Adb @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','-e','phase',$phase,'org.slopport.fable.tests/.CutsceneWorldChecks')
   $line=@($output -split "`n" | Where-Object {$_ -like 'INSTRUMENTATION_RESULT: report=*'})
   if($line.Count -ne 1 -or $output -notmatch 'INSTRUMENTATION_CODE: -1'){throw "Cutscene world test failed: $output"}
   $row=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
   if($row.status -ne 'pass' -or $row.phase -ne $phase){throw 'Invalid world phase result'}
   if($phase -eq 'run'){
    if($row.loaded_thing_checks -ne 16){throw 'Incomplete loaded thing identity coverage'}
    if($row.creature_placement_checks -ne 28){throw 'Incomplete independent placement coverage'}
    if($row.loaded_extras_count -le 0 -or !$row.loaded_extras_macro5){throw 'Incomplete loaded extras integration coverage'}
    if(!$row.macro5_complete -or !$row.remove_live_blocked){throw 'Incomplete actual Macro5/Remove integration'}
    if($row.camera_character_observations -ne 4096){throw 'Incomplete character camera correction coverage'}
    if($row.camera_obstacle_observations -ne 4096){throw 'Incomplete camera obstacle coverage'}
    if($row.camera_world_observations -ne 16384){throw 'Incomplete camera world query coverage'}
    if($row.terrain_height_observations -ne 8192 -or $row.terrain_height_retail_checks -ne 384){throw 'Incomplete terrain height coverage'}
    if($row.terrain_normal_observations -ne 8192 -or $row.terrain_normal_retail_checks -ne 384 -or $row.terrain_normal_missing_checks -ne 4){throw 'Incomplete terrain normal coverage'}
    if($row.terrain_march_observations -ne 2048){throw 'Incomplete terrain march coverage'}
    if($row.terrain_flags_observations -ne 8192 -or $row.terrain_flags_retail_checks -ne 384 -or $row.terrain_flags_missing_checks -ne 4){throw 'Incomplete terrain cell flags coverage'}
    if($row.terrain_water_observations -ne 8192 -or $row.terrain_water_retail_checks -ne 384 -or $row.terrain_water_retail_nonzero -ne 190 -or $row.terrain_water_missing_checks -ne 5){throw 'Incomplete terrain water coverage'}
    if($row.terrain_surface_observations -ne 8192){throw 'Incomplete terrain surface coverage'}
    if($row.terrain_boundary_observations -ne 2048 -or $row.terrain_boundary_retail_checks -ne 384 -or $row.terrain_boundary_retail_hits -ne 128 -or $row.terrain_boundary_invalid_checks -ne 5){throw 'Incomplete terrain boundary coverage'}
    if($row.camera_common_observations -ne 2048){throw 'Incomplete common camera orchestration coverage'}
    if($row.camera_hero_observations -ne 4096){throw 'Incomplete camera Hero geometry coverage'}
    if($row.camera_install_observations -ne 4096){throw 'Incomplete camera wrapper initialization coverage'}
    if($row.camera_roll_observations -ne 4096){throw 'Incomplete camera pointAt/roll coverage'}
    if($row.camera_view_observations -ne 4096){throw 'Incomplete camera view math coverage'}
    if($row.camera_reset_observations -ne 6144){throw 'Incomplete owner reset coverage'}
    if($row.camera_config_observations -ne 8192){throw 'Incomplete camera configuration coverage'}
    if($row.camera_controller_observations -ne 6144){throw 'Incomplete camera controller coverage'}
    if($row.camera_pose_observations -ne 2132){throw 'Incomplete camera initialization/getter coverage'}
    if($row.camera_math_observations -ne 4096){throw 'Incomplete camera vector coverage'}
    if($row.camera_source_points -ne 42 -or $row.camera_source_values -ne 1596 -or $row.camera_parser_rejections -ne 11){throw 'Incomplete scripted camera source coverage'}
    if($row.reference_state_cases -ne 34 -or $row.collision_paths -ne 243 -or $row.changed_paths -le 0 -or !$row.actual_registration -or !$row.actual_fade_lines -or $row.partial_scene_pumps -ne 9 -or !$row.actual_gate_command -or !$row.gate_pose_changed -or !$row.missing_target_blocked -or $row.process_64_bit -ne ($abi -eq 'arm64-v8a')){throw 'Incomplete world command coverage'}
    $report.runs+=@{abi=$abi;result=$row};Write-Output "PASS cutscene world $abi"
   }
  }
 }
 $report.status='pass'
}finally{
 Run-Adb @('-s',$Serial,'shell','am','force-stop','org.slopport.fable') | Out-Null
 foreach($apk in @('SlopPort.apk','SlopPort-tests.apk')){Run-Adb @('-s',$Serial,'install','--abi','arm64-v8a','-r',"$ApkDirectory/$apk") | Out-Null}
 $folder="$root/build/cutscene-world";New-Item -ItemType Directory -Force $folder | Out-Null
 $report | ConvertTo-Json -Depth 10 | Set-Content "$folder/device.json" -Encoding utf8
}

