param([string]$Frontend = (Join-Path $PSScriptRoot '../data/graphics/pc/frontend.big'))
$ErrorActionPreference='Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
function Run([string]$Program,[string[]]$Arguments){& $Program @Arguments;if($LASTEXITCODE -ne 0){throw "Check failed: $Program ($LASTEXITCODE)"}}
$build=Join-Path $PSScriptRoot 'build/jvm-tests'
New-Item -ItemType Directory -Force $build | Out-Null
Run 'javac' @('-encoding','UTF-8','--release','8','-d',$build,"$PSScriptRoot/android/src/org/slopport/fable/TextureBank.java","$PSScriptRoot/tests/TextureBankTest.java")
$checks=Join-Path $PSScriptRoot 'build/texture-checks.tsv'
Run 'java' @('-cp',$build,'TextureBankTest',$Frontend) | Set-Content -Encoding utf8 $checks
Run 'python' @("$PSScriptRoot/tests/verify_texture_oracle.py",$Frontend,$checks)
