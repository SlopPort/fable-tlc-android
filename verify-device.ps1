<# Installs the existing app/test APKs on the selected Huawei and verifies both native ABIs.
   Does not clear app data or change retail files. Restores ARM64 after ARMv7 checks. #>
param(
 [string]$Adb = 'adb',
 [string]$Serial,
 [string]$ReportPath = (Join-Path $PSScriptRoot 'build/device-checks/latest.json'),
 [string]$ApkDirectory
)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
function Run([string[]]$Arguments) {
 $lines=@(& $Adb @Arguments 2>&1)
 if ($LASTEXITCODE -ne 0) { throw 'ADB command failed (output omitted to keep device identifiers private).' }
 return (($lines | ForEach-Object { $_.ToString() }) -join "`n").Trim()
}
if (!$Serial) {
 $inventory=Run @('devices')
 $candidates=@(foreach($line in ($inventory -split "`n")) {
  if($line.Trim() -match '^(\S+)\s+device$') {
   $candidate=$Matches[1]
   if((Run @('-s',$candidate,'shell','getprop','ro.product.model')) -eq 'VNS-L21') { $candidate }
  }
 })
 if($candidates.Count -ne 1) { throw 'Connect exactly one authorised Huawei VNS-L21 or supply -Serial.' }
 $Serial=$candidates[0]
}
if(!$ApkDirectory){$ApkDirectory=Join-Path $PSScriptRoot 'build/android'}
$app=Join-Path $ApkDirectory 'SlopPort.apk'
$tests=Join-Path $ApkDirectory 'SlopPort-tests.apk'
foreach($path in @($app,$tests)) {if(!(Test-Path -LiteralPath $path)){throw 'Build app and device tests first.'}}
$report=[ordered]@{schema=1;recorded_at=(Get-Date).ToUniversalTime().ToString('o');status='running';apk_sha256=(Get-FileHash $app -Algorithm SHA256).Hash;tests_sha256=(Get-FileHash $tests -Algorithm SHA256).Hash;runs=@()}
$installationChanged=$false
try {
 foreach($abi in @('armeabi-v7a','arm64-v8a')) {
  Write-Output "Installing and checking $abi"
  $installationChanged=$true
  foreach($apk in @($app,$tests)) {
   $installed=Run @('-s',$Serial,'install','--abi',$abi,'-r',$apk)
   if($installed -notmatch '(?m)^Success\s*$') {throw "Install failed for $abi"}
  }
  $placementReference=Join-Path $PSScriptRoot 'build/placement-oracle/windows.bin'
  if(!(Test-Path -LiteralPath $placementReference)){throw 'Build placement reference first.'}
  Run @('-s',$Serial,'shell','mkdir','-p','/sdcard/Android/data/org.slopport.fable/files/checks') | Out-Null
  Run @('-s',$Serial,'push',$placementReference,'/sdcard/Android/data/org.slopport.fable/files/checks/placements-windows.bin') | Out-Null
  $worldLayoutSource=Join-Path $PSScriptRoot 'build/placement-oracle/source.wld'
  if(!(Test-Path -LiteralPath $worldLayoutSource)){throw 'Build WLD reference first.'}
  Run @('-s',$Serial,'push',$worldLayoutSource,'/sdcard/Android/data/org.slopport.fable/files/checks/world-layout-source.wld') | Out-Null
  $output=Run @('-s',$Serial,'shell','am','instrument','--abi',$abi,'-w','org.slopport.fable.tests/.NativeChecks')
  if($output -notmatch '(?m)^INSTRUMENTATION_CODE: -1\s*$') {
   $failure=@($output -split "`n" | Where-Object {$_ -match '^INSTRUMENTATION_RESULT: (failure|shortMsg)='}) -join ' '
   $failure=$failure.Replace($Serial,'<device>').Replace($PSScriptRoot,'<project>').Replace($env:USERPROFILE,'<home>')
   if($failure.Length -gt 600){$failure=$failure.Substring(0,600)}
   throw "Native tests failed for ${abi}: $failure"
  }
  $line=@($output -split "`n" | Where-Object { $_.StartsWith('INSTRUMENTATION_RESULT: report=') })
  if($line.Count -ne 1) {throw 'Missing structured native test result'}
  $run=$line[0].Substring('INSTRUMENTATION_RESULT: report='.Length) | ConvertFrom-Json
  if($run.status -ne 'pass' -or $run.process_64_bit -ne ($abi -eq 'arm64-v8a')) {throw "Wrong runtime ABI for $abi"}
  if($run.textures.status -ne 'pass' -or $run.textures.rgba_byte_matches -ne 390 -or !$run.native_preview_draw -or !$run.native_preview_recreation) {throw "Incomplete native texture/GL coverage for $abi"}
  if($run.textures.lzo.status -ne 'pass' -or $run.textures.lzo.decoded_textures -ne 394 -or $run.textures.lzo.independent_vectors -ne 85) {throw "Incomplete LZO coverage for $abi"}
  if($run.lzo_preview_draws -ne 4 -or $run.lzo_preview_recreations -ne 4) {throw "Missing LZO preview validation for $abi"}
  if($run.definitions.status -ne 'pass' -or $run.definitions.retail_records -ne 9 -or $run.definitions.named_matches -ne 6 -or $run.definitions.anonymous_matches -ne 3 -or $run.definitions.invalid_cases -lt 32 -or $run.definitions.object_parameter_records -ne 2 -or $run.definitions.mesh_binding_records -ne 2 -or $run.definitions.geometry_binding_records -ne 2){throw "Missing named/anonymous definition checks for $abi"}
  if($run.placed_batch_scene.status -ne 'pass' -or $run.placed_batch_scene.instances -ne 3 -or $run.placed_batch_scene.unique_assets -ne 2 -or $run.placed_batch_scene.invalid_cases -ne 6){throw "Missing shared batch scene checks for $abi"}
  if($run.placed_population_scene.barrel_persistence.status -ne 'pass' -or !$run.placed_population_scene.barrel_persistence.collision_removed -or $run.placed_population_scene.barrel_persistence.invalid_cases -ne 5){throw "Missing barrel persistence checks for $abi"}
  if($run.placed_population_scene.status -ne 'pass' -or $run.placed_population_scene.instances -le 3 -or ($run.placed_population_scene.instances + $run.placed_population_scene.skipped) -ne $run.placed_population_scene.considered){throw "Missing full-map population checks for $abi"}
  if($run.placed_map_scene.status -ne 'pass' -or !$run.placed_map_scene.terrain_composition -or $run.placed_map_scene.placements.Count -ne 2){throw "Missing composed map checks for $abi"}
  if($run.placed_scene.status -ne 'pass' -or $run.placed_scene.placements.Count -ne 2 -or $run.placed_scene.invalid_cases -ne 2){throw "Missing UID-linked placed GL checks for $abi"}
  if($run.world.status -ne 'pass' -or $run.world.entries -ne 796 -or $run.world.payloads.Count -ne 6) {throw "Incomplete WAD/prologue validation for $abi"}
  if($run.placements.archive_linking.status -ne 'pass' -or $run.placements.archive_linking.retail_maps -ne 3 -or $run.placements.archive_linking.retail_entities -ne 980 -or $run.placements.archive_linking.invalid_cases -ne 8 -or !$run.placements.archive_linking.same_basename_isolated -or !$run.placements.archive_linking.borrowed_fd_preserved -or !$run.placements.archive_linking.prior_snapshot_preserved){throw "Missing WLD/WAD/TNG linking checks for $abi"}
  if($run.placements.world_layout.status -ne 'pass' -or $run.placements.world_layout.maps -ne 398 -or $run.placements.world_layout.regions -ne 141 -or $run.placements.world_layout.references -ne 1325 -or $run.placements.world_layout.invalid_cases -lt 25 -or !$run.placements.world_layout.native_origin_resolution){throw "Missing WLD origin/reference checks for $abi"}
  if($run.placements.status -ne 'pass' -or $run.placements.entities -ne 980 -or $run.placements.oriented -ne 976 -or $run.placements.position_only -ne 4 -or $run.placements.invalid_cases -lt 20 -or !$run.placements.independent_records_match -or !$run.placements.original_windows_builder_match -or $run.placements.maps.Count -ne 3){throw "Missing serialized instance placement checks for $abi"}
  if($run.levels.status -ne 'pass' -or $run.levels.maps.Count -ne 3) {throw "Missing LEV container validation for $abi"}
  if($run.terrain.status -ne 'pass' -or !$run.terrain.independent_height_match -or $run.terrain.maps.Count -ne 3) {throw "Missing terrain height/chunk validation for $abi"}
  if(!$run.meshes.original_tangent_match -or $run.meshes.gold_tangent_vertices -ne 146 -or !$run.meshes.material_features_preserved -or !$run.meshes.original_normal_match -or $run.meshes.status -ne 'pass' -or !$run.meshes.independent_geometry_match -or $run.meshes.meshes.Count -ne 7) {throw "Missing static MBANK mesh checks for $abi"}
  if($run.father_rule.status -ne 'pass' -or $run.father_rule.windows_matches -ne 512) {throw "Incomplete original Windows/ARM quest rule comparison for $abi"}
  if($run.father_replay.status -ne 'pass' -or $run.father_replay.scenario_count -lt 1) {throw "Missing stateful quest replay for $abi"}
  if($run.simulation.status -ne 'pass' -or $run.simulation.fixed_hz -ne 60 -or $run.simulation.schedules.Count -ne 4 -or !$run.simulation.jitter_match -or !$run.simulation.switch_match -or !$run.simulation.pause_checked -or !$run.simulation.overload_checked) {throw "Missing native fixed-step simulation validation for $abi"}
  if($run.simulation_screen.status -ne 'pass' -or !$run.simulation_screen.pause_stopped_callbacks -or !$run.simulation_screen.canvas_drawn) {throw "Missing live simulation screen validation for $abi"}
  if($run.metrics_lifecycle.status -ne 'pass' -or !$run.metrics_lifecycle.same_activity_context_recreated -or !$run.metrics_lifecycle.pixel_patch_match -or !$run.metrics_lifecycle.background_draws_stopped -or $run.simulation_screen.metrics.frames -lt 1) {throw "Missing runtime metrics/context recovery checks for $abi"}
  if($run.native_scene.status -ne 'pass' -or !$run.native_scene.native_geometry -or !$run.native_scene.full_image_context_match -or !$run.native_scene.background_stopped -or $run.native_scene.profiles.Count -ne 2) {throw "Missing native scene/GL budget checks for $abi"}
  if($run.terrain_scene.status -ne 'pass' -or !$run.terrain_scene.full_image_context_match -or !$run.terrain_scene.background_stopped -or $run.terrain_scene.profiles.Count -ne 2) {throw "Missing original terrain GL checks for $abi"}
  if($run.mesh_scene.status -ne 'pass' -or !$run.mesh_scene.full_image_context_match -or !$run.mesh_scene.background_stopped -or $run.mesh_scene.profiles.Count -ne 2) {throw "Missing original static mesh GL checks for $abi"}
  if($run.textured_scene.bump_shader.status -ne 'pass' -or $run.textured_scene.bump_shader.cases -ne 1024 -or $run.textured_scene.bump_shader.maximum_channel_delta -gt 1 -or $run.textured_scene.material_modes.status -ne 'pass' -or $run.textured_scene.material_modes.exact -ne 2560 -or $run.textured_scene.material_modes.invalid_inputs -ne 4 -or $run.textured_scene.environment_shader.sampling.status -ne 'pass' -or $run.textured_scene.environment_shader.sampling.cases -ne 48 -or $run.textured_scene.environment_shader.sampling.maximum_channel_delta -gt 1 -or !$run.textured_scene.environment_shader.sampling.normal_derived_uv -or !$run.textured_scene.sphere_coordinates.column_major_adapter -or $run.textured_scene.environment_shader.cases -ne 224 -or $run.textured_scene.environment_shader.maximum_channel_delta -gt 1 -or $run.textured_scene.environment_shader.outside_tolerance -ne 0 -or $run.textured_scene.environment_shader.status -ne 'pass' -or !$run.textured_scene.sphere_coordinates.retail_matrix_layout -or !$run.textured_scene.lighting_survives_context -or !$run.textured_scene.scene_lighting.transactional_reload -or $run.textured_scene.scene_lighting.invalid_reloads -ne 6 -or $run.textured_scene.scene_lighting.status -ne 'pass' -or $run.textured_scene.environment_policy.status -ne 'pass' -or $run.textured_scene.environment_policy.invalid_cases -ne 7 -or $run.textured_scene.lighting_lookup.exact_reflection_samples -ne 190 -or $run.textured_scene.lighting_lookup.pixels -ne 3990 -or $run.textured_scene.lighting_lookup.status -ne 'pass' -or !$run.textured_scene.world_texture_bank.gui_collision_excluded -or $run.textured_scene.world_texture_bank.status -ne 'pass' -or $run.textured_scene.sphere_coordinates.maximum_absolute_error -gt 0.000001 -or $run.textured_scene.sphere_coordinates.status -ne 'pass' -or $run.textured_scene.sphere_coordinates.original_executions -ne 1074 -or $run.textured_scene.status -ne 'pass' -or !$run.textured_scene.full_image_context_match -or !$run.textured_scene.background_stopped -or $run.textured_scene.windows_grid_cases -ne 65536 -or $run.textured_scene.windows_grid_outside_tolerance -ne 0 -or $run.textured_scene.windows_shader_cases -ne 28 -or $run.textured_scene.windows_shader_max_channel_delta -gt 1 -or !$run.textured_scene.fade_roundtrip -or !$run.textured_scene.gpu_faded_cutout_probe -or !$run.textured_scene.native_engine_policy -or !$run.textured_scene.gpu_retail_alpha_boundary_probe -or !$run.textured_scene.gpu_indexed_groups_probe -or !$run.textured_scene.gpu_interleaved_groups_probe -or !$run.textured_scene.gpu_ordered_layers_probe -or !$run.textured_scene.gpu_depth_blend_probe -or !$run.textured_scene.gpu_fractional_alpha_probe -or !$run.textured_scene.gpu_uv_cutout_probe -or $run.textured_scene.profiles.Count -ne 2) {throw "Missing diffuse material scene checks for $abi"}
  if(!$run.window_scene.camera_roundtrip -or $run.window_scene.status -ne 'pass' -or !$run.window_scene.full_image_context_match -or !$run.window_scene.background_stopped -or $run.window_scene.fractional_pixels -ne 23169 -or $run.window_scene.profiles.Count -ne 2) {throw "Missing DXT3 window checks for $abi"}
  if($run.reflection_scene.status -ne 'pass' -or !$run.reflection_scene.full_image_context_match -or !$run.reflection_scene.background_stopped -or !$run.reflection_scene.camera_roundtrip -or !$run.reflection_scene.reflection_lighting_roundtrip -or !$run.reflection_scene.fade_roundtrip -or $run.reflection_scene.profiles.Count -ne 2) {throw "Missing real reflection coin checks for $abi"}
  if($run.cutout_scene.status -ne 'pass' -or !$run.cutout_scene.full_image_context_match -or !$run.cutout_scene.background_stopped -or !$run.cutout_scene.combined_flags_cutout -or $run.cutout_scene.binary_alpha_pixels -ne 19319 -or $run.cutout_scene.profiles.Count -ne 2) {throw "Missing combined flags cutout checks for $abi"}
  $report.runs+= [ordered]@{abi=$abi;result=$run}
 }
 $report.status='pass'
} catch {
 $report.status='fail'; $report.error=$_.Exception.Message
} finally {
 # Android normally extracts only the primary ABI. Explicitly restore the normal
 # 64-bit installation even when a 32-bit check fails; never uninstall user data.
 if($installationChanged) {
  try {
   foreach($apk in @($app,$tests)) {
    $restored=Run @('-s',$Serial,'install','--abi','arm64-v8a','-r',$apk)
    if($restored -notmatch '(?m)^Success\s*$'){throw 'Restore failed'}
   }
   $report.restored_abi='arm64-v8a'
  } catch { $report.restore_error='Could not restore ARM64 installation';$report.status='fail' }
 }
 New-Item -ItemType Directory -Force (Split-Path $ReportPath -Parent) | Out-Null
 $report | ConvertTo-Json -Depth 16 -WarningAction Stop | Set-Content -Encoding utf8 -LiteralPath $ReportPath
}
if($report.status -ne 'pass'){throw "Device checks failed; see $ReportPath"}
Write-Output 'PASS: production JNI ran on Huawei in both ARM32 and ARM64 processes.'
Write-Output "Report: $ReportPath"
