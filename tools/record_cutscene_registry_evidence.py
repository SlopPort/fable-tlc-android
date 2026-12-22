"""Record managed script-wrapper registry ownership and cache lifecycle."""
import hashlib,json,struct
from pathlib import Path
from prologue_code_anchors import Pe
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def main():
 pc=read('build/cutscene-registry-oracle/report.json');device=read('build/cutscene-entity/device.json');world=read('build/cutscene-world/device.json');apk=read('build/cutscene-entity/apk-audit.json')
 assert all(r['status']=='pass' for r in [pc,device,world,apk])
 assert len(device['runs'])==len(world['runs'])==2
 assert device['apk_sha256'].lower()==world['apk_sha256'].lower()==apk['apk_sha256'] and device['tests_sha256']==world['tests_sha256']
 assert all(r['result']['registry_cases']==64 and r['result']['registry_lifecycle'] for r in device['runs'])
 pe=Pe('../Fable.exe');assert hashlib.sha256(pe.data).hexdigest()==pc['exe_sha256']
 assert struct.unpack('<I',pe.read(0x1260f0c+0x120,4))[0]==0x8a7d60
 assert struct.unpack('<I',pe.read(0x12852cc+0x11c,4))[0]==0x8d0200
 assert pe.read(0x704883,2)==bytes.fromhex('3bd9') and pe.read(0x70488a,2)==bytes.fromhex('3bda')
 spans=[(0x8a7d60,0x8a7df7),(0x4c7e50,0x4c7e6a),(0x704860,0x704a73),(0x8d0250,0x8d02bb),(0x8cffe0,0x8d0105),(0x8d0200,0x8d0248),(0x4b4490,0x4b44b9)]
 sources=['android/src/org/slopport/fable/CutsceneEntityRegistry.java','android/src/org/slopport/fable/CutsceneEntityState.java','android-test/src/org/slopport/fable/tests/CutsceneRegistryChecks.java','android-test/src/org/slopport/fable/tests/CutsceneEntityChecks.java','build-device-tests.ps1','tools/verify-cutscene-entity.ps1','tools/windows-cutscene-registry-oracle.cpp','tools/verify_cutscene_registry_trace.py','verify-cutscene-registry-oracle.ps1','tools/record_cutscene_registry_evidence.py']
 result={'status':'pass','scope':'Step86: managed script-wrapper registry with explicit external leases; two-phase prune then pose refresh. Cache lookup/creation/rebind linkage statically audited, not whole original factory execution.','apk':apk,'tests_sha256':device['tests_sha256'],'reference':pc,'device':device['runs'],'world_regression':world['runs'],'static_anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'python_tests':34,'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in sources},'limitations':['Original registry sweep uses three linked nodes with nonnull managed reference blocks and refcounts1-4. Windows destructor/control-block/node frees and pose refresh are authored observers. Android compares D/R lifecycle order and survivor mask; Java does not reproduce allocator/free operations.','Original cache hit, miss, allocation and entity rebind were statically read, not executed end-to-end. Own lifecycle probes cover reused identity, both identity halves, metadata-only hit, held leases, delayed removal, fresh reacquisition, closed/idempotent lease release and explicit binding during metadata repair.','Binding pose is separate from availability-gated frame refresh; original binding also copies identity/names/other state not implemented in the pose model.','Callbacks must satisfy registry stability/reentrancy and finite-host contracts. Resource exhaustion, null/unmanaged reference blocks, original allocator failure and concurrent callback mutation are outside this acceptance.','No NativeScene RemoveExtras adapter, complete global/area population mapping, original script-frame scheduling, full Theresa scene or registry/cutscene checkpoint accepted. No cold-save restart, full verify-device or warm-device performance test repeated; ARM64 restored.']}
 Path('docs/evidence/week-095-script-wrapper-registry.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded verified script-wrapper registry evidence')
if __name__=='__main__':main()
