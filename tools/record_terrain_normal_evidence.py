"""Bind the original normal sampler to production JNI and loaded-map probes."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json');assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/terrain-normal-oracle/report.json');assert reference['status']=='pass' and reference['reciprocal_table_original_initializer_checked']
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
for report in [world,facing]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk'] and report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['terrain_normal_observations']==8192 and r['result']['terrain_normal_retail_checks']==384 and r['result']['terrain_normal_missing_checks']==4 and r['result']['terrain_height_retail_checks']==384 for r in world['runs'])
libraries={};checks={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for name,key in [('inputs.tsv','inputs_sha256'),('reference.tsv','trace_sha256'),('retail.json','retail_expected_sha256')]:assert hashlib.sha256(archive.read('assets/terrain-normal-'+name)).hexdigest()==reference[key]
 assert not any('retail-inputs' in p or 'retail_parser' in p for p in archive.namelist())
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);checks[abi]=hashlib.sha256(payload).hexdigest()
with zipfile.ZipFile(apk_dir/'SlopPort.apk') as archive:
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/terrain-normal-sources-before.json');assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p not in ['build-device-tests.ps1','build-android.ps1','verify-terrain-height-oracle.ps1','verify-terrain-normal-oracle.ps1']}
identity=read('build/terrain-normal-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/terrain-normal-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_terrain_normal_evidence.py']
result={'status':'pass','scope':'Step106: original valid-cell normal sampler exposed by production NativeScene.groundNormal; full map-normal fallback and camera category queries remain open.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],'production_libraries_sha256':libraries,'test_libraries_sha256':checks,
 'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'installed_identity':identity,
 'python_tests':34,'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Whole original0x81F6C0 executes with original CRT integer conversion and original reciprocal-table initializer. All128 table entries are checked against the portable generator. Normal triangle selection uses strict diagonal comparisons; reciprocal refinement and float stores are retained rather than standard unit-vector normalization.',
 '4096 own interior-coordinate grids at PC53/PC64 give8192 observations. Flat/planar/random grids, integer coordinates, grid parity and diagonal regions are covered. Private384 retail-corner probes give768 observations. Three component results allow1 binary32 ULP; sampled Windows results are bit exact. Not exhaustive FPU-status parity or a proof for nonfinite/extreme heights.',
 '384 production JNI queries per ABI read three actually loaded prologue maps. The scalar height is checked unchanged around every normal query. Four missing/nonfinite world-coordinate probes yield three NaNs, per the explicit loaded-cell API. Upper bounds are exclusive because the raw normal kernel reads the next corner. This is not the0x63AB10 map-lookup fallback contract; no valid unit normal is manufactured for unresolved maps.',
 'Public test assets contain own grids and derived XY/normal metadata and source hashes; original corner grids/parser/retail assets remain outside APKs. Original runtime LEV loader/map lookup and entity/resource lifetime are not executed.',
 'Production exports this read-only primitive, but the live camera and terrain rendering normals do not yet invoke it. Actual terrain march/category queries, excluded entities, animated Hero points, manager queue/lifetime, clock and projection remain open; Macro6 UseCamera remains blocked.',
 'No fresh full verify-device in this step: latest full pass belongs to step105 APK79c3a4b1. World/height/camera/facing regressions were rerun against this frozen pair. No new cold-save restart, full quest playthrough or warm gameplay performance acceptance. Isolated profile cleaned; ARM64 restored.'
 ]}
Path('docs/evidence/week-096-terrain-normal-sampling.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded production terrain normal evidence')
