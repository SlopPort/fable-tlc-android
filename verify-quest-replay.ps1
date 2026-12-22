param(
 [string]$Scenario=(Join-Path $PSScriptRoot 'tests/scenarios/father_intro'),
 [string]$Adb='adb',
 [string]$Serial
)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
# A clean app and test build binds the selected scenarios to the installed APKs.
& "$PSScriptRoot/build-android.ps1"
& "$PSScriptRoot/build-device-tests.ps1" -ReplayScenarios $Scenario
$report=Join-Path $PSScriptRoot 'build/father-replay/device.json'
& "$PSScriptRoot/verify-device.ps1" -Adb $Adb -Serial $Serial -ReportPath $report
& python "$PSScriptRoot/compare_replay.py" "$PSScriptRoot/build/father-replay/corpus.json" $report --apk "$PSScriptRoot/build/android/SlopPort.apk" --output "$PSScriptRoot/build/father-replay/comparison.json"
if($LASTEXITCODE -ne 0){throw 'Original Windows/ARM quest replay differs'}
