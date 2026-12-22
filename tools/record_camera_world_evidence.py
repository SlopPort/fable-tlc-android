"""Bind category arbitration to the frozen, tested APK pair."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json')
assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/camera-world-oracle/report.json')
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
for report in [world,facing]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk']
 assert report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['camera_world_observations']==16384 and r['result']['camera_common_observations']==2048 for r in world['runs'])
assert reference['status']=='pass' and reference['observations']==16384
libraries={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for kind,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:
  assert hashlib.sha256(archive.read('assets/camera-world-'+kind+'.tsv')).hexdigest()==reference[key]
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls])
  libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/camera-world-sources-before.json')
assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p!='build-device-tests.ps1' and p!='verify-camera-world-oracle.ps1'}
identity=read('build/camera-world-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/camera-world-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_camera_world_evidence.py']
result={'status':'pass','scope':'Step104: whole world-query category arbitration, category intersections remain authored boundaries.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],
 'production_apk_unchanged_from_step100':True,'test_libraries_sha256':libraries,'reference':reference,
 'world_device':world['runs'],'facing_regression':facing['runs'],'installed_identity':identity,'python_tests':34,
 'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Original whole0x877840 executes, including mask gates, short-segment test, closest-candidate decisions, float spill in the previous Z distance, margin selection and stale entity retention. Category0x8771A0/0x8754A0/0x875550 calls are authored non-noop boundaries with checked endpoints, exclusion-list identity, selector/mode and order.',
 '8192 own finite snapshots at PC53/PC64 give16384 observations. All masks0..31,16 hit combinations, both entity bit8 states and four mode values are covered; coincident/near endpoints, same candidate points with different normals and rounding-sensitive Z ties are included. All10 result/protocol words compare bit exactly. This is sampled arbitration parity, not exhaustive FPU parity.',
 'Original authored entity pointer is normalized to an opaque stable token for comparison across processes/architectures. The retained entity is not inferred from the winning normal or point. No engine entity lifetime or pointer representation is reproduced.',
 'Renamed provisional CameraRayValues.flags to entity, following original output usage. Prior obstacle regression is rerun with the rename. The new arbitration is not connected to actual category intersections, excluded-entity resolution or the live camera.',
 'New world-query and prior common/character/obstacle kernels are compiled in a test-only ARM JNI library. The unchanged production APK does not invoke them. Actual geometry/Hero adapters, manager queue/lifetime, clock and projection remain open; Macro6 UseCamera remains blocked.',
 'No new full verify-device, full quest playthrough, cold restart or warmed gameplay performance acceptance. Isolated probe profile cleaned and ARM64 restored.'
 ]}
Path('docs/evidence/week-096-camera-world-query.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('Recorded camera world-query arbitration evidence')
