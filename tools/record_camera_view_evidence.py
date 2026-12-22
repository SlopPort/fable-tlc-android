"""Bind retail view math references to both installed ABI checks."""
import hashlib,json,zipfile
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
audit=read('build/camera-view/apk-audit.json');reference=read('build/camera-view-oracle/report.json')
for report in [world,facing]:
 assert report['status']=='pass' and len(report['runs'])==2
 assert report['apk_sha256'].lower()==audit['apk_sha256']
 assert report['tests_sha256'].lower()==sha('build/android/SlopPort-tests.apk')
assert {row['abi'] for row in world['runs']}=={'armeabi-v7a','arm64-v8a'}
assert all(row['result']['camera_view_observations']==4096 and row['result']['camera_reset_observations']==6144 and row['result']['camera_config_observations']==8192 and row['result']['macro5_complete'] for row in world['runs'])
with zipfile.ZipFile('build/android/SlopPort-tests.apk') as archive:
 for name,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-view-'+name+'.tsv')).hexdigest()==reference[key]
sources=['native/camera-view.hpp','native/definition-jni.cpp','android/src/org/slopport/fable/NativeCameraView.java','android-test/src/org/slopport/fable/tests/CameraViewChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','tools/windows-camera-view-oracle.cpp','tools/make_camera_view_inputs.py','tools/verify_camera_view_trace.py','tools/verify-cutscene-world.ps1','verify-camera-view-oracle.ps1','build-device-tests.ps1','tools/record_camera_view_evidence.py']
result={'status':'pass','scope':'Step95: original view pointAt axes and raw FOV/auxiliary setter, without roll or projection.','apk':audit,'tests_sha256':sha('build/android/SlopPort-tests.apk'),'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'python_tests':34,'sources_sha256':{path:sha(path) for path in sources},'limitations':['2048 authored raw14-word view cases at PC53/PC64 give4096 observations. Includes ordinary/XY-only, coincident, vertical, subnormal, infinite and NaN data; not an exhaustive input-space proof.','Original0xA0C2B0, its original exact normalizer and0xA0BED0 execute without a CRT math bridge. Output values are compared; x87 exception/status-register effects and discarded initial-Up normalization effects are not reproduced.','Finite results, infinities, zero signs and retained/copied fields require exact bits. Only computed NaNs may differ in sign/payload, with NaN class required. Retained metadata NaNs still require exact bits. No arithmetic tolerance.','Raw FOV setter preserves supplied bits and selects mode1 or3 from the auxiliary scalar comparison. Source-FOV conversion remains the independently tested configuration step; meaning of auxiliary/projection modes is not claimed.','Native APIs return detached raw values and leave inputs unchanged. They do not create an initialized renderer view or ensure a usable orthonormal basis for degenerate inputs.','Roll/general-axis rotation, wrapper/manager installation and view history, common camera update, projection/aspect, full subject/HERO tracking, CameraPause, scheduler and checkpoint remain open.','No camera activation or projection acceptance. Macro6 UseCamera remains blocked. No full-scene playthrough, cold-save restart, full verify-device or warm-device performance check repeated. Device profile cleaned and ARM64 restored.']}
Path('docs/evidence/week-096-camera-view-axes.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded camera view-axis evidence')
