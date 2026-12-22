"""Bind Hero geometry helper reference to a frozen app/test pair."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]) if len(sys.argv)>1 else Path('build/android')
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
audit=read('build/camera-hero/apk-audit.json');reference=read('build/camera-hero-oracle/report.json')
for report in [world,facing]:
 assert report['status']=='pass' and len(report['runs'])==2
 assert report['apk_sha256'].lower()==audit['apk_sha256']
 assert report['tests_sha256'].lower()==sha(apk_dir/'SlopPort-tests.apk')
assert {row['abi'] for row in world['runs']}=={'armeabi-v7a','arm64-v8a'}
assert all(row['result']['camera_hero_observations']==4096 and row['result']['camera_install_observations']==4096 and row['result']['macro5_complete'] for row in world['runs'])
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for name,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-hero-'+name+'.tsv')).hexdigest()==reference[key]
before=read('build/camera-hero-sources-before.json');assert all(sha(path)==digest for path,digest in before.items())
current={p.as_posix() for base in ['native','android/src','android-test/src'] for p in Path(base).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']};assert current==set(before),'Compilation source set changed'
sources=['native/camera-hero.hpp','native/definition-jni.cpp','android/src/org/slopport/fable/NativeCameraHero.java','android-test/src/org/slopport/fable/tests/CameraHeroChecks.java','android-test/src/org/slopport/fable/tests/CutsceneWorldChecks.java','tools/windows-camera-hero-oracle.cpp','tools/make_camera_hero_inputs.py','tools/verify_camera_hero_trace.py','tools/verify-cutscene-world.ps1','verify-camera-hero-oracle.ps1','build-device-tests.ps1','tools/record_camera_hero_evidence.py']
result={'status':'pass','scope':'Step100: Hero-dependent common-camera height correction and EYE_SET_L/root distance helpers, not full common update or live Hero lookup.','apk':audit,'tests_sha256':sha(apk_dir/'SlopPort-tests.apk'),'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'python_tests':34,'compilation_sources_unchanged':True,'sources_sha256':{path:sha(path) for path in sources},'limitations':['2048 authored finite world-position samples at PC53/PC64 give4096 observations. Original0x84D7E0 and0x661AA0 execute. Eye property/root/physics-anchor positions and string lifecycle/resource calls are authored boundaries with checked flags/counts. No animated-property resolution or native resource ownership is reproduced.','Original _CItanh import is bridged from x87 to host std::tanh; original inline x87 exp executes. Portable model uses std::exp/tanh and preserves the sampled arithmetic stages. No CRT implementation bit-parity or FPU exception/status-register parity is claimed.','Camera X/Y are copied bit exactly. Corrected Z and eye/root distance allow at most1 binary32 ULP. Windows corpus is entirely bit exact; Android uses the stated1-ULP criterion. Not an exhaustive input-space proof.','API requires finite samples and an already resolved valid Hero. Missing EYE_SET_L may return the proven property fallback1; unresolved/absent Hero must not be represented by that fallback. Source coordinates in these probes are authored, not extracted from a live animated Hero.','Full common0x84DC10 still needs controller dispatch, parameter smoothing, target/eye processing, character/obstacle correction, view commit, projection/aspect and scheduler binding. The new helper is not automatic view activation.','Macro6 UseCamera remains blocked. Full subject/HERO tracking, CameraPause and checkpoint remain open. No fresh full verify-device, full quest playthrough, cold-save restart or warm gameplay performance acceptance in this step. Previous full shared-state verification belongs to APK e489b45f. Device profile cleaned and ARM64 restored.']}
Path('docs/evidence/week-096-camera-hero-geometry.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded Hero-dependent camera helper evidence')
