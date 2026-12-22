"""Record own independent placement/save acceptance, bounded by device evidence."""
import hashlib,json
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def main():
 world=read('build/cutscene-world/device.json');restart=read('build/walk-save-restart/device.json');facing=read('build/cutscene-facing/device.json');apk=read('build/placement-v8/apk-audit.json')
 assert all(r['status']=='pass' for r in [world,restart,facing,apk])
 assert len(world['runs'])==len(restart['runs'])==len(facing['runs'])==2
 assert all(r['apk_sha256'].lower()==apk['apk_sha256'] for r in [world,restart,facing])
 assert all(r['tests_sha256']==world['tests_sha256'] for r in [restart,facing])
 assert all(r['result']['creature_placement_checks']==28 for r in world['runs'])
 for run in restart['runs']:
  phases=run['phases'];assert [p['phase'] for p in phases]==['seed','recover','cleanup']
  recovered=phases[1];assert recovered['physics_values']==224 and recovered['creature_matrix_values']==512
 sources=['native/creatures.hpp','native/creature-placement.hpp','native/scene-jni.cpp','android/src/org/slopport/fable/NativeScene.java','android/src/org/slopport/fable/NativeCreatureState.java','android/src/org/slopport/fable/WorldState.java','android-test/src/org/slopport/fable/tests/CreaturePlacementChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','android-test/src/org/slopport/fable/tests/WalkSaveRestartChecks.java','tools/verify-cutscene-world.ps1','tools/verify-walk-save-restart.ps1','tools/record_creature_placement_evidence.py']
 result={'status':'pass','scope':'Step84: own independent loaded-creature Up/Forward and render scale, position/yaw placement core, save v8 raw physics bits and transactional coherence validation. Not full original Teleport/physics/controller state.','apk':apk,'tests_sha256':world['tests_sha256'],'world_device':world['runs'],'cold_restart':restart['runs'],'facing_regression':facing['runs'],'python_tests':34,'source_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in sources},'limitations':['Position/yaw relocation preserves this independent render scale and uses the previously bounded original-facing model to extract old pitch/roll and reconstruct a changed yaw. No Windows oracle of the full Teleport/controller bridge was executed.','TNG scale and existing appearance factor1 retain the prior loader policy; full original appearance scaling and physical body shape are not decoded by this step.','Save versions1-7 remain readable. Full restores from versions2-7 lack retained placement inputs and mark the basis unknown; version1 restores barrels only. Explicit placement or the own conversation-facing helper can supply a new basis, with no reconstruction fidelity claim for old saves. Arbitrary affine basis edits also invalidate retained placement. No invented matrix-to-physics inverse or legacy physical fidelity claim.','This is loaded-creature placement, not velocities, navigation, AI/controller/animation state, hero physics or a complete scene checkpoint.','Full native RemoveExtras host, later Remove, camera and the full Theresa scene remain unfinished. Full verify-device and warm-device performance acceptance not repeated. Test profiles cleaned; ARM64 restored.']}
 Path('docs/evidence/week-095-creature-placement-v8.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded verified independent placement/save v8 evidence')
if __name__=='__main__':main()
