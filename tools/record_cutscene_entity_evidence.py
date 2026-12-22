"""Record entity-cache/reference semantics before wiring the full world host."""
import hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def main():
 reference=read('build/cutscene-entity-oracle/report.json');device=read('build/cutscene-entity/device.json');world=read('build/cutscene-world/device.json');apk=read('build/cutscene-entity/apk-audit.json')
 assert all(r['status']=='pass' for r in [reference,device,world,apk])
 assert len(device['runs'])==len(world['runs'])==2
 assert device['apk_sha256'].lower()==world['apk_sha256'].lower()==apk['apk_sha256'] and device['tests_sha256']==world['tests_sha256']
 assert all(r['result']['pose_observations']==6144 and r['result']['enumeration_observations']==16384 for r in device['runs'])
 pe=Pe('../Fable.exe');assert hashlib.sha256(pe.data).hexdigest()==reference['exe_sha256']
 vtable=0x12852cc;assert struct.unpack('<I',pe.read(vtable+0x28,4))[0]==0x8cff10 and struct.unpack('<I',pe.read(vtable+0x12c,4))[0]==0x8d04b0
 assert struct.unpack('<I',pe.read(0x1239abc+0x70,4))[0]==0x4c8e50
 assert pe.read(0x8cff77,6)==bytes.fromhex('c706cc522801')
 spans=[(0x4ab130,0x4ab14c),(0x8cff10,0x8cff14),(0x8cffe0,0x8d0105),(0xa01b50,0xa01b86),(0x4c8cf0,0x4c8d9d),(0x4c8e50,0x4c8fa5),(vtable,vtable+0x130),(0x1239abc,0x1239b30)]
 sources=['android/src/org/slopport/fable/CutsceneEntityState.java','android-test/src/org/slopport/fable/tests/CutsceneEntityChecks.java','android-test/AndroidManifest.xml','build-device-tests.ps1','tools/verify-cutscene-entity.ps1','tools/windows-cutscene-entity-oracle.cpp','tools/verify_cutscene_entity_trace.py','verify-cutscene-entity-oracle.ps1','tools/record_cutscene_entity_evidence.py']
 result={'status':'pass','scope':'Step85: bounded original CGameScriptThing availability/pose refresh and global-list flag/type predicate, with Android model. Full loaded-world RemoveExtras host not yet connected.','apk':apk,'tests_sha256':device['tests_sha256'],'reference':{k:v for k,v in reference.items() if k not in ['cases','enumeration']},'device':device['runs'],'world_regression':world['runs'],'static_anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'python_tests':34,'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in sources},'limitations':['Original entity resolution and metadata update are authored callback boundaries in the executable oracle; reference-control-block cleanup and real controller/database lifecycle are not executed. Handles remain stable within each call.','Global enumeration executes a single-node original linked-list traversal with spare vector capacity for all256 flag bytes and64 type values; global manager traversal at scale, vector allocation and area queries are not verified.','Pose comparisons require all four float32 bit patterns, including signed zero; callback comparisons cover counts, not a separate event-order trace.','Own finite position/yaw, detached-array and reentrancy guards do not assert original behavior for invalid/nonfinite host data.','CGameScriptThing pose is a separate cache. Its original world-lookup wrapper construction/reuse and integration with script/frame lifecycle remain to be decoded before the real RemoveExtras adapter.','No live RemoveExtras mutation, complete Theresa scene, scene-cache checkpoint, new cold-save restart, full verify-device or warm-device performance acceptance claimed. ARM64 restored.']}
 Path('docs/evidence/week-095-script-entity-cache.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded verified script-entity cache evidence')
if __name__=='__main__':main()
