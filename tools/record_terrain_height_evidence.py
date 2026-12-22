"""Bind the production height fix, original reference and actual loaded map probes."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json');assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/terrain-height-oracle/report.json');assert reference['status']=='pass'
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json');full=read('build/device-checks/terrain-height.json')
for report in [world,facing,full]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk'] and report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['terrain_height_observations']==8192 and r['result']['terrain_height_retail_checks']==384 for r in world['runs'])
negative=read('build/terrain-height-negative.json');assert negative['status']=='pass' and negative['previous_installed_identity_checked'] and negative['profile_cleaned'] and negative['new_pair_restored']
assert negative['tests_sha256']==manifest['SlopPort-tests.apk'] and 'Terrain height retail/' in negative['expected_failure']
assert manifest['SlopPort.apk']!=negative['old_apk_sha256']
libraries={};checks={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for name,key in [('inputs.tsv','inputs_sha256'),('reference.tsv','trace_sha256'),('retail.json','retail_expected_sha256')]:assert hashlib.sha256(archive.read('assets/terrain-height-'+name)).hexdigest()==reference[key]
 assert not any('retail-inputs' in p or 'retail_parser' in p for p in archive.namelist())
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);checks[abi]=hashlib.sha256(payload).hexdigest()
with zipfile.ZipFile(apk_dir/'SlopPort.apk') as archive:
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/terrain-height-sources-before.json');assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p not in ['build-device-tests.ps1','build-android.ps1','verify-terrain-height-oracle.ps1']}
identity=read('build/terrain-height-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/terrain-height-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/check-terrain-height-regression.ps1','tools/record_terrain_height_evidence.py']
result={'status':'pass','scope':'Step105: production groundHeight now uses original alternating-triangle height sampler; camera geometry categories remain open.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],'production_libraries_sha256':libraries,'test_libraries_sha256':checks,
 'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'full_device':full,'negative_control':negative,'installed_identity':identity,
 'python_tests':34,'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Whole original0x81EA50 executes on own runtime-grid objects. Own corpus covers grid parity, diagonal regions, integer/tie-neighbor coordinates and clamped cell indices/extrapolation. PC53/PC64 and ARM finite outputs allow1 binary32 ULP; sampled Windows results are bit exact.',
 '384 probes across three loaded prologue maps use independently decoded retail corner heights, matching parity/fractions in private original-code probes. Public test metadata contains world XY and computed scalar results, not raw corner grids or original assets. Original runtime LEV loader/map lookup is not executed; existing Terrain decoding and origin mapping remain separate contracts.',
 'Production groundHeight selection/range behavior is retained; interpolation changes from bilinear to the proven alternating triangles. Existing diagnostic/render terrain mesh/LOD topology and normal calculation are not accepted as original by this fix. Animated Hero points and full camera category intersections remain open.',
 'Previous production APK is a verified negative control: the same new test fails on an actual loaded-map height. New production passes the same probes on both ABIs and fresh full verify-device. The reference report count of differences from bilinear is diagnostic; only the recorded negative-control mismatch is a direct observation of the previous APK. This is not a full quest playthrough or warm gameplay performance acceptance.',
 'No new cold-save restart. Macro6 UseCamera, manager/lifetime/queue/projection/clock, complete camera binding, campaign/TLC/sidequests and complete roadmap goal remain open. Isolated probe profile cleaned and ARM64 restored.'
 ]}
Path('docs/evidence/week-096-terrain-height-sampling.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded production terrain height evidence')
