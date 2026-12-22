param(
 [string]$Frontend = (Join-Path $PSScriptRoot '../data/graphics/pc/frontend.big'),
 [string]$Adb = 'adb',
 [string]$Serial
)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
$report=Join-Path $PSScriptRoot 'build/native-texture-checks/latest.json'
# Build both APKs first. Device checks retain user data and restore ARM64.
& "$PSScriptRoot/verify-device.ps1" -Adb $Adb -Serial $Serial -ReportPath $report
& python "$PSScriptRoot/tests/verify_native_texture_report.py" $Frontend $report "$PSScriptRoot/build/android/SlopPort.apk" --output "$PSScriptRoot/build/native-texture-checks/oracle.json"
if($LASTEXITCODE -ne 0){throw 'Native texture oracle comparison failed'}
& python "$PSScriptRoot/compare_replay.py" "$PSScriptRoot/build/father-replay/corpus.json" $report --apk "$PSScriptRoot/build/android/SlopPort.apk" --output "$PSScriptRoot/build/father-replay/comparison.json"
if($LASTEXITCODE -ne 0){throw 'Native quest replay comparison failed'}
