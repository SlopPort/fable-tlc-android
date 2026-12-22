"""Record verified finite facing arithmetic; no original asset/code payloads."""
import hashlib,json
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def main():
 pc=read('build/cutscene-facing-oracle/report.json');device=read('build/cutscene-facing/device.json');world=read('build/cutscene-world/device.json');apk=read('build/cutscene-facing/apk-audit.json')
 assert all(r['status']=='pass' for r in [pc,device,world,apk])
 assert device['apk_sha256'].lower()==world['apk_sha256'].lower()==apk['apk_sha256']
 assert len(device['runs'])==2 and all(r['result']['angle_observations']==3952 and r['result']['constructor_observations']==2000 and r['result']['invalid_rejected']==10 for r in device['runs'])
 sources=list(pc['sources_sha256'])+['native/definition-jni.cpp','android/src/org/slopport/fable/NativeCutscene.java','android-test/src/org/slopport/fable/tests/CutsceneFacingChecks.java','android-test/AndroidManifest.xml','build-device-tests.ps1','tools/verify-cutscene-facing.ps1','tools/record_cutscene_facing_evidence.py']
 result={'status':'pass','scope':'Step82: finite Euler turns / UpXYZ ForwardXYZ construction and yaw-pitch-roll extraction through Android JNI. No loaded-entity teleport implementation.','apk':apk,'tests_sha256':device['tests_sha256'],'reference':{k:v for k,v in pc.items() if k not in ['cases','sources_sha256']},'device':device['runs'],'world_regression':world,'python_tests':34,'source_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in sources},'limitations':['Constructor comparison uses absolute tolerance 1e-12; getter outputs require identical float32 bits for both PC53 and PC64 references. This finite corpus is not universal floating-point equivalence.','Original CRT acos is substituted with host acos under the original x87 register calling convention. Modulo-one helper is bounded to finite atan2 turn range where its remainder is its numerator.','Original constructor uses the verified lookup seed and Newton approximation; no replacement with generic normalized yaw-only vectors.','No actor physics/controller/nav/camera side effects, native RemoveExtras host, full Theresa scene or scene checkpoint are accepted by this step.','No cold-restart save, full verify-device or warm-device performance test repeated for this APK. ARM64 installation restored.']}
 Path('docs/evidence/week-095-facing-math.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
 print('Recorded verified facing evidence')
if __name__=='__main__':main()
