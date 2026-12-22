# Claude 2026-12-08 (step 147): transcode an original Fable .wmv movie to MP4 (H.264/AAC) that Android MediaPlayer can play.
# Uses the Windows 10 built-in WinRT MediaTranscoder (Media Foundation); no third-party tools. Output is the user's own data
# and is never committed or packed into the APK.
param([Parameter(Mandatory=$true)][string]$InputPath,[Parameter(Mandatory=$true)][string]$OutputPath,[int]$Height=480)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Runtime.WindowsRuntime
$null=[Windows.Storage.StorageFile,Windows.Storage,ContentType=WindowsRuntime]
$null=[Windows.Media.Transcoding.MediaTranscoder,Windows.Media.Transcoding,ContentType=WindowsRuntime]
$null=[Windows.Media.MediaProperties.MediaEncodingProfile,Windows.Media.MediaProperties,ContentType=WindowsRuntime]
$asTaskGeneric=([System.WindowsRuntimeSystemExtensions].GetMethods()|Where-Object{$_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1'})[0]
function Await($op,[Type]$type){$t=$asTaskGeneric.MakeGenericMethod($type).Invoke($null,@($op));$t.Wait(-1)|Out-Null;$t.Result}
$asTaskProgress=([System.WindowsRuntimeSystemExtensions].GetMethods()|Where-Object{$_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncActionWithProgress`1'})[0]
$in=(Resolve-Path $InputPath).Path
$outDir=Split-Path -Parent ([IO.Path]::GetFullPath($OutputPath));New-Item -ItemType Directory -Force $outDir|Out-Null
$src=Await ([Windows.Storage.StorageFile]::GetFileFromPathAsync($in)) ([Windows.Storage.StorageFile])
$folder=Await ([Windows.Storage.StorageFolder]::GetFolderFromPathAsync($outDir)) ([Windows.Storage.StorageFolder])
$dst=Await ($folder.CreateFileAsync([IO.Path]::GetFileName($OutputPath),[Windows.Storage.CreationCollisionOption]::ReplaceExisting)) ([Windows.Storage.StorageFile])
$quality=if($Height -le 480){[Windows.Media.MediaProperties.VideoEncodingQuality]::Wvga}else{[Windows.Media.MediaProperties.VideoEncodingQuality]::HD720p}
$profile=[Windows.Media.MediaProperties.MediaEncodingProfile]::CreateMp4($quality)
$tc=New-Object Windows.Media.Transcoding.MediaTranscoder
$prep=Await ($tc.PrepareFileTranscodeAsync($src,$dst,$profile)) ([Windows.Media.Transcoding.PrepareTranscodeResult])
if(-not $prep.CanTranscode){throw "Cannot transcode: $($prep.FailureReason)"}
$t=$asTaskProgress.MakeGenericMethod([double]).Invoke($null,@($prep.TranscodeAsync()));$t.Wait(-1)|Out-Null
$o=Get-Item $OutputPath;"OK $($o.FullName) $([math]::Round($o.Length/1MB,1)) MB"
