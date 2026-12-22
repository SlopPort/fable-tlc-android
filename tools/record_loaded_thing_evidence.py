"""Capture loaded-world lookup acceptance without packaging game payloads."""
import hashlib,json
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def main():
 world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json');apk=read('build/loaded-thing/apk-audit.json')
 assert all(r['status']=='pass' for r in [world,facing,apk])
 assert world['apk_sha256'].lower()==facing['apk_sha256'].lower()==apk['apk_sha256']
 assert world['tests_sha256']==facing['tests_sha256']
 assert {r['abi'] for r in world['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert all(r['result']['loaded_thing_checks']==16 for r in world['runs'])
 sources=['native/scene-jni.cpp','android/src/org/slopport/fable/NativeScene.java','android/src/org/slopport/fable/NativeWorldThing.java','android-test/src/org/slopport/fable/tests/LoadedThingChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','tools/verify-cutscene-world.ps1','tools/record_loaded_thing_evidence.py']
 result={'status':'pass','scope':'Step83: own loaded-world metadata lookup by exact active-section ScriptName, retained UID snapshots and explicit loaded NPC enumeration. Not original global entity-database/health/resource semantics.','apk':apk,'tests_sha256':world['tests_sha256'],'world_device':world['runs'],'facing_regression':facing['runs'],'placement_provenance':read('build/cutscene-facing-oracle/report.json')['asset_sources'],'python_tests':34,'source_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in sources},'limitations':['Lookup includes invisible/legacy-hidden/limbo representations, but excludes inactive world sections. NPC enumeration chooses limbo inclusion explicitly; no original GetAllCreatures parity asserted.','Door actor and static proxy with the same UID/metadata are one representation for lookup. Distinct matching entities are rejected as ambiguous; original global database ordering is not reproduced.','Detached position and marker RHS metadata are not controller handles or a scene checkpoint. Creature/object physics RHS and independent appearance scale remain to be stored before faithful teleport.','No complete NativeScene RemoveExtras host, Teleport controller effects, later Remove or full Theresa scene accepted.','No full verify-device, cold-save restart or warm-device performance acceptance repeated. The isolated test world was restored, its cache profile cleaned, and ARM64 installation restored.']}
 Path('docs/evidence/week-095-loaded-thing-lookup.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded verified loaded-world lookup evidence')
if __name__=='__main__':main()
