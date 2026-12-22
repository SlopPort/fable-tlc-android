param(
 [string]$Executable = (Join-Path $PSScriptRoot '../Fable.exe'),
 [string]$Ghidra = (Join-Path $PSScriptRoot 'build/tools/ghidra_12.2_PUBLIC'),
 [string]$Jdk = (Join-Path $PSScriptRoot 'build/tools/jdk-25.0.5.1+2'),
 [string[]]$Addresses = @('0x00CBFAB8','0x00CDD360','0x00DABAC0'),
 [string]$ReportName = 'ghidra-prologue'
)
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
if($ReportName -notmatch '^[a-zA-Z0-9_-]+$'){throw 'Invalid report name'}
foreach($address in $Addresses){if($address -notmatch '^0x[0-9a-fA-F]{8}$'){throw 'Expected an explicit 32-bit function address'}}
$project=Join-Path $PSScriptRoot 'build/ghidra-prologue'
$identity=Join-Path $project 'source.sha256'
$digest=(Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash
$marker=Join-Path $project 'SlopPortPrologue.gpr'
if(Test-Path -LiteralPath $marker) {
 if(!(Test-Path -LiteralPath $identity) -or (Get-Content -LiteralPath $identity -Raw).Trim() -ne $digest) {throw 'Project source identity missing or changed; select a fresh owned project before analysis.'}
 $selection=@('-process',[IO.Path]::GetFileName($Executable))
} else { $selection=@('-import',[IO.Path]::GetFullPath($Executable)) }
New-Item -ItemType Directory -Force $project | Out-Null
$previousJava=$env:JAVA_HOME;$previousHeap=$env:GHIDRA_HEADLESS_MAXMEM
try {
 $env:JAVA_HOME=$Jdk;$env:GHIDRA_HEADLESS_MAXMEM='2G'
 $output=Join-Path $PSScriptRoot "build/$ReportName-output.txt"
 & "$Ghidra/support/analyzeHeadless.bat" $project SlopPortPrologue @selection -noanalysis -scriptPath "$PSScriptRoot/tools/ghidra" -postScript AnalyzePrologue.java @Addresses -log "$PSScriptRoot/build/$ReportName.log" -scriptlog "$PSScriptRoot/build/$ReportName-script.log" > $output 2>&1
 if($LASTEXITCODE -ne 0){throw 'Bounded Ghidra process failed'}
 $text=Get-Content -LiteralPath $output -Raw
 foreach($address in $Addresses) {if($text -notmatch "SLOPPORT_FUNCTION $address "){throw "Missing successful function result: $address"}}
 $digest | Set-Content -LiteralPath $identity -Encoding ascii
 Write-Output "PASS: $($Addresses.Count) functions analyzed in the project-owned database; target never executed."
 Write-Output "Local output: $output"
} finally {$env:JAVA_HOME=$previousJava;$env:GHIDRA_HEADLESS_MAXMEM=$previousHeap}
