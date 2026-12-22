"""Bind original owner reset observations to the detached native reset API."""
import hashlib,json,zipfile
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
audit=read('build/camera-reset/apk-audit.json');reference=read('build/camera-reset-oracle/reset-report.json')
for report in [world,facing]:
 assert report['status']=='pass' and len(report['runs'])==2
 assert report['apk_sha256'].lower()==audit['apk_sha256']
 assert report['tests_sha256'].lower()==sha('build/android/SlopPort-tests.apk')
assert {row['abi'] for row in world['runs']}=={'armeabi-v7a','arm64-v8a'}
assert all(row['result']['camera_reset_observations']==6144 and row['result']['camera_config_observations']==8192 and row['result']['camera_controller_observations']==6144 and row['result']['macro5_complete'] for row in world['runs'])
with zipfile.ZipFile('build/android/SlopPort-tests.apk') as archive:
 for name,key in [('camera-controller-inputs','inputs_sha256'),('camera-controller-reference','paired_update_trace_sha256'),('camera-reset-reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/'+name+'.tsv')).hexdigest()==reference[key]
sources=['native/scripted-camera-controller.hpp','native/definition-jni.cpp','android/src/org/slopport/fable/NativeCameraController.java','android-test/src/org/slopport/fable/tests/CameraControllerChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','tools/windows-camera-controller-oracle.cpp','tools/make_camera_controller_inputs.py','tools/verify_camera_controller_trace.py','tools/verify_camera_reset_trace.py','tools/verify-cutscene-world.ps1','verify-camera-reset-oracle.ps1','build-device-tests.ps1','tools/record_camera_reset_evidence.py']
result={'status':'pass','scope':'Step94: original scripted-controller owner reset field values; no full view-wrapper binding or activation.','apk':audit,'tests_sha256':sha('build/android/SlopPort-tests.apk'),'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'python_tests':34,'sources_sha256':{path:sha(path) for path in sources},'limitations':['Original0x852040 executed6144 times after paired original controller updates. Its owner pointer is explicitly redirected to separate sentinel storage. All controller bytes and all unrelated owner bytes are verified unchanged. This bypasses actual wrapper attachment and resource ownership.','Reset writes initial eye, current target and FOV. It does not rewind current target, alter increments/deadline or sample the clock. Finished in the own Frame is separately evaluated using the already-tested predicate and caller time.','Android compares43008 reset float components bit exactly against the finite authored controller corpus, while separately checking own state immutability and detached frame arrays. Not an exhaustive payload-bit proof.','Native resetOwner returns detached owner-field values for a future caller to apply. It neither owns a renderer view nor implements original pointer lifetime, manager queues, transition wrappers or view history.','Static research identified subsequent view pointing/roll/FOV/history and common update/projection stages. These were not executed as a full activation path and remain to port.','No camera activation or projection acceptance. Macro6 UseCamera remains blocked. Full subject/HERO tracking, CameraPause, scheduler and checkpoint remain open. No full-scene playthrough, cold-save restart, full verify-device or warm-device performance check repeated. Device profile cleaned and ARM64 restored.']}
Path('docs/evidence/week-096-camera-owner-reset.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded camera owner-reset evidence')
