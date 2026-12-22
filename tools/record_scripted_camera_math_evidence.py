"""Bind camera-helper reference, current APK and both device runs."""
import hashlib,json,zipfile
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
world=read('build/cutscene-world/device.json')
facing=read('build/cutscene-facing/device.json')
audit=read('build/camera-math/apk-audit.json')
reference=read('build/scripted-camera-oracle/report.json')
for report in [world,facing]:
 assert report['status']=='pass' and len(report['runs'])==2
 assert report['apk_sha256'].lower()==audit['apk_sha256']
 assert report['tests_sha256'].lower()==sha('build/android/SlopPort-tests.apk')
assert {row['abi'] for row in world['runs']}=={'armeabi-v7a','arm64-v8a'}
assert all(row['result']['camera_math_observations']==4096 and row['result']['camera_source_points']==42 and row['result']['macro5_complete'] for row in world['runs'])
with zipfile.ZipFile('build/android/SlopPort-tests.apk') as archive:
 for name,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-math-'+name+'.tsv')).hexdigest()==reference[key]
sources=['native/scripted-camera-math.hpp','native/definition-jni.cpp','android/src/org/slopport/fable/NativeCutscene.java','android-test/src/org/slopport/fable/tests/CameraMathChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','tools/windows-scripted-camera-oracle.cpp','tools/make_scripted_camera_math_inputs.py','tools/verify_scripted_camera_math_trace.py','tools/verify-cutscene-world.ps1','verify-scripted-camera-oracle.ps1','build-device-tests.ps1','tools/record_scripted_camera_math_evidence.py']
result={'status':'pass','scope':'Step90: scripted camera orientation/coordinate helpers; no active camera controller.','apk':audit,'tests_sha256':sha('build/android/SlopPort-tests.apk'),'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'python_tests':34,'sources_sha256':{path:sha(path) for path in sources},'limitations':['1024 authored finite-vector cases, four relative-mode combinations and four optional-base/reference combinations, each observed at PC53 and PC64. Not an exhaustive binary32 proof.','The original normalizer, axis rotation and matrix constructor execute on the host. The acos CRT call uses an authored x87 bridge to the host C++ library; entity/controller/physics calls are outside this helper scope.','On Windows all12288 compared components are bit exact for this corpus. Android checks bypass copies bit exactly and arithmetic branches with absolute tolerance0.00002, without claiming bit equality across libm implementations.','The native input adapter rejects nonfinite inputs, unsupported flags and degenerate used XY axes; this is own validation, not original malformed-input behavior.','No automatic interpretation of parent-relative component initialization, FOV/projection, transition, Hero subject, CameraPause, frame scheduling or camera checkpoint. Macro6 UseCamera remains blocked.','No full-scene playthrough, cold-save restart, full verify-device or warm-device performance check repeated. Device wrapper cleans its isolated profile and restores ARM64.']}
Path('docs/evidence/week-096-scripted-camera-math.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded camera helper evidence')
