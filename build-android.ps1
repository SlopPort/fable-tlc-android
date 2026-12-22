param(
 [string]$Sdk = "$env:LOCALAPPDATA\Android\Sdk",
 [string]$NdkVersion = '27.2.12479018',
 [string]$BuildToolsVersion = '35.0.1',
 [string]$Platform = 'android-35',
 [switch]$HostOnly,
 [string]$Javac
)
$ErrorActionPreference = 'Stop'
$PSDefaultParameterValues['Out-File:Encoding']='utf8' # PS 5.1: '>' would otherwise write UTF-16
function Capture-Native([string]$Program, [string[]]$Arguments) {
 $null = Get-Command -Name $Program -ErrorAction Stop
 $savedPreference = $ErrorActionPreference
 try {
  # Windows PowerShell 5.1 can treat ordinary native stderr as an ErrorRecord.
  # Capture it, then judge the exit code and compiler diagnostics explicitly.
  $ErrorActionPreference = 'Continue'
  $lines = @(& $Program @Arguments 2>&1)
  $code = $LASTEXITCODE
 } finally { $ErrorActionPreference = $savedPreference }
 return [pscustomobject]@{Code=$code;Output=@($lines | ForEach-Object { $_.ToString() })}
}
function Run([string]$Program, [string[]]$Arguments) {
 $result = Capture-Native $Program $Arguments
 $result.Output | ForEach-Object { Write-Output $_ }
 if ($result.Code -ne 0) { throw "Build failed: $Program ($($result.Code))" }
}
# JDK 8 is supported for application classes; D8/apksigner still use JAVA_HOME.
# Do not alter the user's global environment or silently accept a javac crash.
if (!$Javac) {
 $jdk8 = @(Get-ChildItem "$env:ProgramFiles/Eclipse Adoptium/jdk-8*/bin/javac.exe" -ErrorAction SilentlyContinue | Sort-Object FullName)
 if ($jdk8.Count) { $Javac = $jdk8[-1].FullName } else { $Javac = (Get-Command javac -ErrorAction Stop).Source }
}
$versionResult = Capture-Native $Javac @('-version')
$compilerVersion = ($versionResult.Output -join "`n").Trim()
if ($versionResult.Code -ne 0) { throw "Cannot query Java compiler version" }
if ($compilerVersion -match 'javac 1\.8\.') { $languageFlags = @('-source','8','-target','8') }
elseif ($compilerVersion -match 'javac (\d+)' -and [int]$Matches[1] -ge 9) { $languageFlags = @('--release','8') }
else { throw "Unsupported Java compiler: $compilerVersion" }
Write-Output "Application compiler: $compilerVersion"
$output = Join-Path $PSScriptRoot 'build/android'
$build = Join-Path $output ("staging/" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force "$build/classes", "$build/dex", "$build/lib/arm64-v8a", "$build/lib/armeabi-v7a" | Out-Null
$build = (Resolve-Path $build).Path
$bt = Join-Path $Sdk "build-tools/$BuildToolsVersion"
$jar = Join-Path $Sdk "platforms/$Platform/android.jar"
$llvm = Join-Path $Sdk "ndk/$NdkVersion/toolchains/llvm/prebuilt/windows-x86_64/bin"
if (!$HostOnly) {
foreach ($target in @(@('arm64-v8a','aarch64-linux-android23-clang++.cmd'),@('armeabi-v7a','armv7a-linux-androideabi23-clang++.cmd'))) {
 Run (Join-Path $llvm $target[1]) @('-std=c++17','-O2','-fno-fast-math','-ffp-contract=off','-fPIC','-shared','-static-libstdc++','-Wall','-Wextra','-Werror',"$PSScriptRoot/native/bigb.cpp","$PSScriptRoot/native/texture-jni.cpp","$PSScriptRoot/native/world-jni.cpp","$PSScriptRoot/native/definition-jni.cpp","$PSScriptRoot/native/quest-jni.cpp","$PSScriptRoot/native/simulation-jni.cpp","$PSScriptRoot/native/scene-jni.cpp",'-lGLESv2','-lEGL','-llog','-lz','-o',"$build/lib/$($target[0])/libslopport.so")
}
}
$sources = @(Get-ChildItem "$PSScriptRoot/android/src" -Recurse -Filter '*.java' | ForEach-Object FullName)
$compileResult = Capture-Native $Javac ($languageFlags + @('-encoding','UTF-8','-classpath',$jar,'-d',"$build/classes") + $sources)
$compilerOutput = $compileResult.Output
$compilerExit = $compileResult.Code
$compilerOutput | ForEach-Object { Write-Output $_ }
if ($compilerExit -ne 0 -or ($compilerOutput -join "`n") -match 'An exception has occurred in the compiler|java\.nio\.file\.AccessDeniedException') {
 throw "Java compilation failed; packaging stopped before publication"
}
foreach ($className in @('MainActivity','TextureActivity','TextureBank')) {
 if (!(Test-Path -LiteralPath "$build/classes/org/slopport/fable/$className.class")) { throw "Missing compiled class: $className" }
}
# One archive avoids cmd.exe's command-length limit without dropping classes.
Run 'jar' @('cf',"$build/app-classes.jar",'-C',"$build/classes",'.')
Run "$bt/d8.bat" @('--lib',$jar,'--min-api','23','--output',"$build/dex","$build/app-classes.jar")
Run "$bt/aapt.exe" @('package','-f','-M',"$PSScriptRoot/android/AndroidManifest.xml",'-I',$jar,'-A',"$PSScriptRoot/android/assets",'-F',"$build/unsigned.apk")
Push-Location $build
try {
 Run 'jar' @('uf','unsigned.apk','-C','dex','classes.dex')
 if (!$HostOnly) { Run 'jar' @('uf','unsigned.apk','lib') }
} finally { Pop-Location }
Run "$bt/zipalign.exe" @('-f','4',"$build/unsigned.apk","$build/aligned.apk")
$key = "$output/debug.p12"
if (!(Test-Path -LiteralPath $key)) { Run 'keytool' @('-genkeypair','-keystore',$key,'-storetype','PKCS12','-storepass','android','-keypass','android','-alias','slopport','-keyalg','RSA','-keysize','2048','-validity','3650','-dname','CN=SlopPort AI') }
Run "$bt/apksigner.bat" @('sign','--ks',$key,'--ks-pass','pass:android','--out',"$build/SlopPort.apk","$build/aligned.apk")
Run "$bt/apksigner.bat" @('verify',"$build/SlopPort.apk")
if (!$HostOnly) { Run 'python' @("$PSScriptRoot/tools/verify-apk.py","$build/SlopPort.apk",'--output',"$build/apk-audit.json") }
Copy-Item -LiteralPath "$build/SlopPort.apk" -Destination "$output/SlopPort.apk" -Force
Copy-Item -LiteralPath "$build/app-classes.jar" -Destination "$output/app-classes.jar" -Force
if ($HostOnly) { Write-Output "Host-only APK: native module excluded" }
Write-Output "APK: $output/SlopPort.apk"
