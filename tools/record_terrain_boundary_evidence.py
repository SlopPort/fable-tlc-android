"""Bind recovered flag predicates/category stepping to loaded snapshot queries."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json');assert all(sha(apk_dir/p)==s for p,s in manifest.items())
reference=read('build/terrain-boundary-oracle/report.json');assert reference['status']=='pass'
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
for report in [world,facing]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk'] and report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['terrain_boundary_observations']==2048 and r['result']['terrain_boundary_retail_checks']==384 and r['result']['terrain_boundary_retail_hits']==128 and r['result']['terrain_boundary_invalid_checks']==5 for r in world['runs'])
libraries={};checks={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for name,key in [('inputs.tsv','inputs_sha256'),('reference.tsv','trace_sha256'),('retail.json','retail_expected_sha256')]:assert hashlib.sha256(archive.read('assets/terrain-boundary-'+name)).hexdigest()==reference[key]
 assert not any('oracle-inputs' in p or 'retail-inputs' in p or 'retail_parser' in p for p in archive.namelist())
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);checks[abi]=hashlib.sha256(payload).hexdigest()
with zipfile.ZipFile(apk_dir/'SlopPort.apk') as archive:
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);libraries[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/terrain-boundary-sources-before.json');assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p not in ['build-device-tests.ps1','build-android.ps1','verify-terrain-boundary-oracle.ps1']}
identity=read('build/terrain-boundary-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/terrain-boundary-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_terrain_boundary_evidence.py']
result={'status':'pass','scope':'Step109: flag predicates and boundary category on loaded terrain snapshots, not full engine lookup/global refresh or camera activation.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],'production_libraries_sha256':libraries,'test_libraries_sha256':checks,
 'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'installed_identity':identity,'python_tests':34,
 'compilation_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Original0x874EE0/0x874F10,0x8754A0,0x8751D0 and0x81F6C0 execute with original CRT conversion/reciprocal initialization. Flag-point reads are authored snapshot bridges. Full4FCC40/4FCD60 map lookup, global refresh in81F460,0x63AB10 map lookup/resource fallback and lifetime are not executed.',
 'Both current and candidate flag reads are retained, though the result uses the candidate only. Own1024 cases at PC53/PC64 give2048 observations, including selector low-byte handling, horizontal/short-segment gates, unchanged false outputs, ordered integer cell-read hash and counters. Derived positions/normals allow1 ULP; protocol words are exact. Not exhaustive arithmetic/FPU parity.',
 '384 private original-code rays use independently decoded source grids/initial flags from three prologue maps. Both selectors occur; reference finds96/32 corrections by selector. Derived rays and output metadata enter the test APK, not source grids or original code/assets. Whole runtime loader and dynamic terrain state are not reproduced.',
 'Production NativeScene.loadedTerrainBoundary returns status1 with point/normal for correction,0 with NaNs for clear, or-1 with NaNs when finite required reads cannot be resolved from loaded snapshots or inputs are nonfinite. It refuses to fabricate geometry or partial output after an unavailable read. This explicit loaded-only API is not the original engine missing-map fallback contract.',
 'Live384 queries per ABI cover128 corrections and256 clear results with source-matching point/normal outputs, plus four unavailable/nonfinite cases and one invalid-shape rejection. Height remains unchanged around each query. Cross-map fallback/streaming, entity geometry, height-theme category, camera manager/projection/clock and animated Hero binding remain open; Macro6 UseCamera remains blocked.',
 'World/height/normal/flags/march/camera/facing regressions and34 Python tests pass for this frozen pair. No fresh full verify-device here: latest full is step108/APKd5e7986a. No new cold-save restart, full quest playthrough or warm gameplay performance acceptance. Isolated profile cleaned; ARM64 restored.'
 ]}
Path('docs/evidence/week-096-terrain-boundary-query.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded loaded terrain boundary evidence')
