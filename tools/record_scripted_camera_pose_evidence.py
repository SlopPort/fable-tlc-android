"""Bind camera-helper reference, current APK and both device runs."""
import hashlib,json,zipfile
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
world=read('build/cutscene-world/device.json')
facing=read('build/cutscene-facing/device.json')
audit=read('build/camera-pose/apk-audit.json')
reference=read('build/scripted-camera-pose-oracle/report.json')
for report in [world,facing]:
 assert report['status']=='pass' and len(report['runs'])==2
 assert report['apk_sha256'].lower()==audit['apk_sha256']
 assert report['tests_sha256'].lower()==sha('build/android/SlopPort-tests.apk')
assert {row['abi'] for row in world['runs']}=={'armeabi-v7a','arm64-v8a'}
assert all(row['result']['camera_pose_observations']==2132 and row['result']['camera_math_observations']==4096 and row['result']['camera_source_points']==42 and row['result']['macro5_complete'] for row in world['runs'])
with zipfile.ZipFile('build/android/SlopPort-tests.apk') as archive:
 assert hashlib.sha256(archive.read('assets/scripted-camera-expected.json')).hexdigest()==reference['source_manifest_sha256']
 for name,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-pose-'+name+'.tsv')).hexdigest()==reference[key]
sources=['native/scripted-camera-math.hpp','android/src/org/slopport/fable/NativeScriptedCameraPoint.java','android-test/src/org/slopport/fable/tests/ScriptedCameraPointChecks.java','tools/make_scripted_camera_manifest.py','native/scripted-camera-pose.hpp','native/definition-jni.cpp','android/src/org/slopport/fable/NativeCutscene.java','android-test/src/org/slopport/fable/tests/CameraPoseChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','tools/windows-scripted-camera-pose-oracle.cpp','tools/make_scripted_camera_pose_inputs.py','tools/verify_scripted_camera_pose_trace.py','tools/verify-cutscene-world.ps1','verify-scripted-camera-pose-oracle.ps1','build-device-tests.ps1','tools/record_scripted_camera_pose_evidence.py']
result={'status':'pass','scope':'Step91: complete-field camera base/scripted initialization and four vector getters; no active controller.','apk':audit,'tests_sha256':sha('build/android/SlopPort-tests.apk'),'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'python_tests':34,'sources_sha256':{path:sha(path) for path in sources},'limitations':['1066 cases:1024 authored finite sources plus42 actual prologue-camera metadata records; each evaluated at PC53/PC64. Original parser mode0 only. Not an exhaustive binary32 or all serialization-mode proof.','Original0x75C670 and virtual derived initializer0x75D320 execute, followed by all four original vector getters and their math dependencies. Field providers, physical parent position and acos CRT bridge are authored boundaries. No binary/XML/text parser equivalence claimed here.','ThingUID uses its observed zero default; nonzero subject resolution and controller subject/Hero behavior are not implemented. Source-schema defaults beyond this UID are outside this complete-field test.','All31980 Windows components are bit exact for this corpus. Android checks initialized bases/non-rotation branches bit exactly and rotation branches with absolute tolerance0.00005. No blanket libm bit equality claim.','Source parent position at initialization and current physical parent position are explicit separate values. No lifetime management or automatic camera-parent movement binding yet.','No FOV/projection, transition, subject tracking, CameraPause, frame scheduling or camera checkpoint implemented. Macro6 UseCamera remains blocked.','No full-scene playthrough, cold-save restart, full verify-device or warm-device performance check repeated. Device wrapper cleans its isolated profile and restores ARM64.']}
Path('docs/evidence/week-096-scripted-camera-pose.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded camera initialization/getter evidence')
