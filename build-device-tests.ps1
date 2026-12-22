param(
 [string]$Sdk = "$env:LOCALAPPDATA/Android/Sdk",
 [string]$BuildToolsVersion = '35.0.1',
 [string]$Platform = 'android-35',
 [string]$GameData = (Join-Path $PSScriptRoot '../data'),
 [string]$ReplayScenarios = (Join-Path $PSScriptRoot 'tests/scenarios/father_intro')
)
$ErrorActionPreference = 'Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
function Run([string]$Program,[string[]]$Arguments) {
 & $Program @Arguments
 if ($LASTEXITCODE -ne 0) { throw "Device test build failed: $Program ($LASTEXITCODE)" }
}
$output = Join-Path $PSScriptRoot 'build/android'
$key = Join-Path $output 'debug.p12'
if (!(Test-Path -LiteralPath $key)) { throw 'Build the main APK first; tests must use the same signing key.' }
$stage = Join-Path $output ('tests/' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force "$stage/classes","$stage/dex" | Out-Null
$bt = Join-Path $Sdk "build-tools/$BuildToolsVersion"
$jar = Join-Path $Sdk "platforms/$Platform/android.jar"
$appClasses=Join-Path $output 'app-classes.jar'
if (!(Test-Path -LiteralPath $appClasses)) {throw 'Rebuild the main APK to generate app-classes.jar.'}
$jdk8 = @(Get-ChildItem "$env:ProgramFiles/Eclipse Adoptium/jdk-8*/bin/javac.exe" | Sort-Object FullName)
if (!$jdk8.Count) { throw 'Tests currently require JDK 8, matching the verified app toolchain.' }
$sources = @(Get-ChildItem "$PSScriptRoot/android-test/src" -Recurse -Filter '*.java' | ForEach-Object FullName)
$ErrorActionPreference='Continue';$diagnostics=@(& $jdk8[-1].FullName (@('-encoding','UTF-8','-source','8','-target','8','-classpath',"$jar;$appClasses",'-d',"$stage/classes") + $sources) 2>&1)
$compilerCode=$LASTEXITCODE;$ErrorActionPreference='Stop'
$compilerText=($diagnostics | ForEach-Object { $_.ToString() }) -join "`n"
if($compilerCode -ne 0 -or $compilerText -match 'An exception has occurred in the compiler|java\.nio\.file\.AccessDeniedException') {
 throw "Test Java compilation failed: $compilerText"
}
if (!(Test-Path "$stage/classes/org/slopport/fable/tests/NativeChecks.class")) { throw 'Missing test class' }
# A single input archive avoids cmd.exe's8191-character limit in d8.bat.
Run 'jar' @('cf',"$stage/test-classes.jar",'-C',"$stage/classes",'.')
Run "$bt/d8.bat" @('--lib',$jar,'--classpath',$appClasses,'--min-api','23','--output',"$stage/dex","$stage/test-classes.jar")
# Test-only JNI keeps authored callback fixtures out of the production library.
$checkLlvm=Join-Path $Sdk 'ndk/27.2.12479018/toolchains/llvm/prebuilt/windows-x86_64/bin'
foreach($target in @(@('arm64-v8a','aarch64-linux-android23-clang++.cmd'),@('armeabi-v7a','armv7a-linux-androideabi23-clang++.cmd'))){
 New-Item -ItemType Directory -Force "$stage/lib/$($target[0])" | Out-Null
 Run (Join-Path $checkLlvm $target[1]) @('-std=c++17','-O2','-fno-fast-math','-ffp-contract=off','-fvisibility=hidden','-fPIC','-shared','-static-libstdc++','-Wall','-Wextra','-Werror',"$PSScriptRoot/android-test/native/camera-common-jni.cpp",'-o',"$stage/lib/$($target[0])/libslopport_checks.so")
}
$assets=Join-Path $stage 'assets'
New-Item -ItemType Directory -Force $assets | Out-Null
& "$PSScriptRoot/verify-terrain-water-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain water oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-water-oracle/oracle-inputs.tsv" -Destination "$assets/terrain-water-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-water-oracle/windows.tsv" -Destination "$assets/terrain-water-reference.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-water-oracle/retail-expected.json" -Destination "$assets/terrain-water-retail.json"
& "$PSScriptRoot/verify-terrain-surface-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain surface oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-surface-oracle/oracle-inputs.tsv" -Destination "$assets/terrain-surface-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-surface-oracle/windows.tsv" -Destination "$assets/terrain-surface-reference.tsv"
& "$PSScriptRoot/verify-terrain-boundary-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain boundary oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-boundary-oracle/inputs.tsv" -Destination "$assets/terrain-boundary-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-boundary-oracle/windows.tsv" -Destination "$assets/terrain-boundary-reference.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-boundary-oracle/retail-expected.json" -Destination "$assets/terrain-boundary-retail.json"
& "$PSScriptRoot/verify-terrain-flags-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain flags oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-flags-oracle/inputs.tsv" -Destination "$assets/terrain-flags-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-flags-oracle/windows.tsv" -Destination "$assets/terrain-flags-reference.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-flags-oracle/retail-expected.json" -Destination "$assets/terrain-flags-retail.json"
& "$PSScriptRoot/verify-terrain-march-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain march oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-march-oracle/inputs.tsv" -Destination "$assets/terrain-march-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-march-oracle/windows.tsv" -Destination "$assets/terrain-march-reference.tsv"
& "$PSScriptRoot/verify-terrain-normal-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain normal oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-normal-oracle/inputs.tsv" -Destination "$assets/terrain-normal-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-normal-oracle/windows.tsv" -Destination "$assets/terrain-normal-reference.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-normal-oracle/retail-expected.json" -Destination "$assets/terrain-normal-retail.json"
& "$PSScriptRoot/verify-terrain-height-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Terrain height oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-height-oracle/inputs.tsv" -Destination "$assets/terrain-height-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-height-oracle/windows.tsv" -Destination "$assets/terrain-height-reference.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/terrain-height-oracle/retail-expected.json" -Destination "$assets/terrain-height-retail.json"
& "$PSScriptRoot/verify-camera-world-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera world query oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-world-oracle/inputs.tsv" -Destination "$assets/camera-world-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-world-oracle/windows.tsv" -Destination "$assets/camera-world-reference.tsv"
& "$PSScriptRoot/verify-camera-obstacle-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera obstacle oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-obstacle-oracle/inputs.tsv" -Destination "$assets/camera-obstacle-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-obstacle-oracle/windows.tsv" -Destination "$assets/camera-obstacle-reference.tsv"
& "$PSScriptRoot/verify-camera-character-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Character camera correction oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-character-oracle/inputs.tsv" -Destination "$assets/camera-character-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-character-oracle/windows.tsv" -Destination "$assets/camera-character-reference.tsv"
& "$PSScriptRoot/verify-camera-common-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Common camera orchestration oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-common-oracle/inputs.tsv" -Destination "$assets/camera-common-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-common-oracle/windows.tsv" -Destination "$assets/camera-common-reference.tsv"
Run 'python' @("$PSScriptRoot/tools/make_cutscene_manifest.py",$GameData,"$assets/cutscene-expected.json")
Run 'python' @("$PSScriptRoot/tools/make_scripted_camera_manifest.py",$GameData,"$assets/scripted-camera-expected.json")
& "$PSScriptRoot/verify-camera-hero-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera Hero geometry oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-hero-oracle/inputs.tsv" -Destination "$assets/camera-hero-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-hero-oracle/windows.tsv" -Destination "$assets/camera-hero-reference.tsv"
& "$PSScriptRoot/verify-camera-install-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera wrapper value oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-install-oracle/inputs.tsv" -Destination "$assets/camera-install-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-install-oracle/windows.tsv" -Destination "$assets/camera-install-reference.tsv"
& "$PSScriptRoot/verify-camera-roll-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera view roll pipeline oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-roll-oracle/inputs.tsv" -Destination "$assets/camera-roll-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-roll-oracle/windows.tsv" -Destination "$assets/camera-roll-reference.tsv"
& "$PSScriptRoot/verify-camera-view-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera view math oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-view-oracle/inputs.tsv" -Destination "$assets/camera-view-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-view-oracle/windows.tsv" -Destination "$assets/camera-view-reference.tsv"
& "$PSScriptRoot/verify-camera-config-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera configuration oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-config-oracle/inputs.tsv" -Destination "$assets/camera-config-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-config-oracle/windows.tsv" -Destination "$assets/camera-config-reference.tsv"
& "$PSScriptRoot/verify-camera-reset-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera controller oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-reset-oracle/inputs.tsv" -Destination "$assets/camera-controller-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-reset-oracle/windows.tsv" -Destination "$assets/camera-controller-reference.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/camera-reset-oracle/resets.tsv" -Destination "$assets/camera-reset-reference.tsv"
& "$PSScriptRoot/verify-scripted-camera-pose-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera pose oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/scripted-camera-pose-oracle/inputs.tsv" -Destination "$assets/camera-pose-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/scripted-camera-pose-oracle/windows.tsv" -Destination "$assets/camera-pose-reference.tsv"
& "$PSScriptRoot/verify-scripted-camera-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Camera vector oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/scripted-camera-oracle/inputs.tsv" -Destination "$assets/camera-math-inputs.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/scripted-camera-oracle/windows.tsv" -Destination "$assets/camera-math-reference.tsv"
& "$PSScriptRoot/verify-cutscene-remove-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Remove oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-remove-oracle/report.json" -Destination "$assets/cutscene-remove-expected.json"
& "$PSScriptRoot/verify-cutscene-registry-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Wrapper registry oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-registry-oracle/report.json" -Destination "$assets/cutscene-registry-expected.json"
& "$PSScriptRoot/verify-cutscene-entity-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Entity cache oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-entity-oracle/report.json" -Destination "$assets/cutscene-entity-expected.json"
& "$PSScriptRoot/verify-cutscene-facing-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Facing oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-facing-oracle/report.json" -Destination "$assets/cutscene-facing-expected.json"
& "$PSScriptRoot/verify-cutscene-bool-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene Boolean oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-bool-oracle/report.json" -Destination "$assets/cutscene-bool-expected.json"
& "$PSScriptRoot/verify-cutscene-pause-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene pause oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-pause-oracle/report.json" -Destination "$assets/cutscene-pause-expected.json"
& "$PSScriptRoot/verify-cutscene-actor-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene actor oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-actor-oracle/report.json" -Destination "$assets/cutscene-actor-expected.json"
& "$PSScriptRoot/verify-cutscene-lexer-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene lexer oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-lexer-oracle/report.json" -Destination "$assets/cutscene-lexer-expected.json"
& "$PSScriptRoot/verify-cutscene-dispatch-oracle.ps1" -LexicalOracleReady
if($LASTEXITCODE -ne 0){throw 'Cutscene prefix oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-dispatch-oracle/report.json" -Destination "$assets/cutscene-verbs-expected.json"
& "$PSScriptRoot/verify-cutscene-frames-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene frame oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-frames-oracle/report.json" -Destination "$assets/cutscene-frames-expected.json"
& "$PSScriptRoot/verify-cutscene-pump-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene pump oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-pump-oracle/report.json" -Destination "$assets/cutscene-pump-expected.json"
& "$PSScriptRoot/verify-cutscene-float-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene float oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-float-oracle/report.json" -Destination "$assets/cutscene-float-expected.json"
& "$PSScriptRoot/verify-cutscene-clock-oracle.ps1"
if($LASTEXITCODE -ne 0){throw 'Cutscene clock oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-clock-oracle/report.json" -Destination "$assets/cutscene-clock-expected.json"
& "$PSScriptRoot/verify-cutscene-groups-oracle.ps1" -DispatchOracleReady
if($LASTEXITCODE -ne 0){throw 'Cutscene group oracle failed'}
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-groups-oracle/report.json" -Destination "$assets/cutscene-groups-expected.json"
& "$PSScriptRoot/verify-cutscene-door-oracle.ps1"
if ($LASTEXITCODE -ne 0) { throw 'Cutscene door reference failed' }
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-door-oracle/report.json" -Destination "$assets/cutscene-door-expected.json"
& "$PSScriptRoot/verify-cutscene-screen-oracle.ps1"
if ($LASTEXITCODE -ne 0) { throw 'Cutscene screen reference failed' }
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-screen-oracle/report.json" -Destination "$assets/cutscene-screen-expected.json"
& "$PSScriptRoot/verify-cutscene-extras-oracle.ps1"
if ($LASTEXITCODE -ne 0) { throw 'Cutscene extras reference failed' }
Copy-Item -LiteralPath "$PSScriptRoot/build/cutscene-extras-oracle/report.json" -Destination "$assets/cutscene-extras-expected.json"
& "$PSScriptRoot/verify-father-rule.ps1"
Run 'python' @("$PSScriptRoot/replay_quest.py",$ReplayScenarios,'--oracle',"$PSScriptRoot/build/father-oracle/windows-father-oracle.exe",'--executable',"$PSScriptRoot/../Fable.exe",'--output',"$PSScriptRoot/build/father-replay")
Run 'python' @("$PSScriptRoot/tests/make_lzo_vectors.py","$assets/lzo-vectors.bin")
Run 'python' @("$PSScriptRoot/tools/make_world_test_manifest.py",$GameData,"$assets/world-expected.json")
Run 'python' @("$PSScriptRoot/tools/make_placement_manifest.py",$GameData,"$assets/placements-expected.json")
Run 'python' @("$PSScriptRoot/level_inventory.py",$GameData,"$assets/level-expected.json")
Run 'python' @("$PSScriptRoot/tools/make_terrain_manifest.py",$GameData,"$assets/terrain-expected.json")
Run 'python' @("$PSScriptRoot/tools/make_mesh_manifest.py",$GameData,"$assets/mesh-expected.json")
Run 'python' @("$PSScriptRoot/tools/make_material_manifest.py",$GameData,"$assets/material-expected.json")
Run 'python' @("$PSScriptRoot/tools/make_material_manifest.py",$GameData,"$assets/window-expected.json",'window')
Run 'python' @("$PSScriptRoot/tools/make_material_manifest.py",$GameData,"$assets/cutout-expected.json",'cutout')
Run 'python' @("$PSScriptRoot/tools/make_engine_policy_fixtures.py",$assets)
Run 'python' @("$PSScriptRoot/tools/make_named_definition_manifest.py",$GameData,$assets)
& "$PSScriptRoot/verify-shader-oracle.ps1" -AssetPath "$assets/shader-windows-expected.json"
Run 'python' @("$PSScriptRoot/tools/verify_material_modes.py")
Copy-Item -LiteralPath "$PSScriptRoot/build/material-mode-oracle/cases.bin" -Destination "$assets/material-modes.bin"
Run 'python' @("$PSScriptRoot/tools/verify_bump_shader.py")
Copy-Item -LiteralPath "$PSScriptRoot/build/bump-shader-oracle/expected.json" -Destination "$assets/bump-shader-windows.json"
Run 'python' @("$PSScriptRoot/tools/verify_environment_shader.py")
Copy-Item -LiteralPath "$PSScriptRoot/build/environment-shader-oracle/expected.json" -Destination "$assets/environment-shader-windows.json"
Run 'python' @("$PSScriptRoot/tools/make_environment_policy_fixtures.py",$assets)
Run 'python' @("$PSScriptRoot/tools/make_lighting_fixtures.py",$assets)
Run 'python' @("$PSScriptRoot/tools/verify_lighting_lookup.py")
Copy-Item -LiteralPath "$PSScriptRoot/docs/evidence/week-017-lighting-lookup.json" -Destination "$assets/lighting-lookup.json"
Run 'python' @("$PSScriptRoot/tools/make_texture_bank_fixtures.py",$assets)
Run 'python' @("$PSScriptRoot/tools/make_reflection_candidate_manifest.py")
Copy-Item -LiteralPath "$PSScriptRoot/docs/evidence/week-017-reflection-candidate-textures.json" -Destination "$assets/reflection-textures.json"
Run 'python' @("$PSScriptRoot/tools/verify_sphere_mapping.py")
Copy-Item -LiteralPath "$PSScriptRoot/build/sphere-table-oracle/matrices.bin" -Destination "$assets/sphere-matrices.bin"
Copy-Item -LiteralPath "$PSScriptRoot/build/sphere-table-oracle/sphere.bin" -Destination "$assets/sphere-windows.bin"
Copy-Item -LiteralPath "$PSScriptRoot/build/father-oracle/expected.tsv" -Destination "$assets/father-windows.tsv"
Copy-Item -LiteralPath "$PSScriptRoot/build/father-replay/corpus.json" -Destination "$assets/father-replays.json"
Run "$bt/aapt.exe" @('package','-f','-M',"$PSScriptRoot/android-test/AndroidManifest.xml",'-A',$assets,'-I',$jar,'-F',"$stage/unsigned.apk")
Run 'jar' @('uf',"$stage/unsigned.apk",'-C',"$stage/dex",'classes.dex','-C',$stage,'lib')
Run "$bt/zipalign.exe" @('-f','4',"$stage/unsigned.apk","$stage/aligned.apk")
Run "$bt/apksigner.bat" @('sign','--ks',$key,'--ks-pass','pass:android','--out',"$stage/SlopPort-tests.apk","$stage/aligned.apk")
Run "$bt/apksigner.bat" @('verify',"$stage/SlopPort-tests.apk")
Copy-Item -LiteralPath "$stage/SlopPort-tests.apk" -Destination "$output/SlopPort-tests.apk" -Force
Write-Output "Test APK: $output/SlopPort-tests.apk"
