"""Bind complete traversal probes to a frozen app/test pair."""
import hashlib,json,sys,zipfile
from pathlib import Path
def read(p):return json.loads(Path(p).read_text(encoding='utf-8-sig'))
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
apk_dir=Path(sys.argv[1]);manifest=read(apk_dir/'manifest.json');assert all(sha(apk_dir/p)==s for p,s in manifest.items())
assert manifest['SlopPort.apk']=='fb1786755c227377bac00f0aa4657bb37b31a41f93ecec4d151b06484e20df5f'
reference=read('build/terrain-march-oracle/report.json');assert reference['status']=='pass' and reference['observations']==2048
world=read('build/cutscene-world/device.json');facing=read('build/cutscene-facing/device.json')
for report in [world,facing]:
 assert report['status']=='pass' and {r['abi'] for r in report['runs']}=={'arm64-v8a','armeabi-v7a'}
 assert report['apk_sha256'].lower()==manifest['SlopPort.apk'] and report['tests_sha256'].lower()==manifest['SlopPort-tests.apk']
assert all(r['result']['terrain_march_observations']==2048 and r['result']['terrain_normal_retail_checks']==384 and r['result']['terrain_height_retail_checks']==384 for r in world['runs'])
checks={}
with zipfile.ZipFile(apk_dir/'SlopPort-tests.apk') as archive:
 for name,key in [('inputs','inputs_sha256'),('reference','trace_sha256')]:assert hashlib.sha256(archive.read('assets/terrain-march-'+name+'.tsv')).hexdigest()==reference[key]
 for abi,cls in [('armeabi-v7a',1),('arm64-v8a',2)]:
  payload=archive.read('lib/'+abi+'/libslopport_checks.so');assert payload[:5]==b'\x7fELF'+bytes([cls]);checks[abi]=hashlib.sha256(payload).hexdigest()
before=read('build/terrain-march-sources-before.json');assert all(sha(p)==s for p,s in before.items())
current={p.as_posix() for b in ['native','android/src','android-test/src','android-test/native'] for p in Path(b).rglob('*') if p.is_file() and p.suffix in ['.hpp','.cpp','.inc','.java']}
assert current=={p for p in before if not p.startswith('tools/') and p not in ['build-device-tests.ps1','verify-terrain-march-oracle.ps1']}
previous=read('build/terrain-normal-sources-before.json');assert all(sha(p)==s for p,s in previous.items() if p.startswith('native/') or p.startswith('android/src/'))
identity=read('build/terrain-march-installed.json');assert identity['status']=='pass' and identity['arm64_restored']
assert all(identity[k]==manifest[n] for k,n in [('apk_sha256','SlopPort.apk'),('tests_sha256','SlopPort-tests.apk')])
log=Path('build/terrain-march-python-tests.log').read_text(encoding='utf-8-sig');assert 'Ran 34 tests' in log and 'OK' in log and 'FAILED' not in log
sources=list(before)+['tools/verify-cutscene-world.ps1','tools/record_terrain_march_evidence.py']
result={'status':'pass','scope':'Step107: complete0x8751D0 stepping and original surface-normal math under explicit predicate/root/map boundaries.',
 'apk_sha256':manifest['SlopPort.apk'],'tests_sha256':manifest['SlopPort-tests.apk'],'production_apk_unchanged_from_step106':True,'test_libraries_sha256':checks,
 'reference':reference,'world_device':world['runs'],'facing_regression':facing['runs'],'installed_identity':identity,'python_tests':34,
 'compilation_sources_unchanged':True,'previous_production_sources_unchanged':True,'sources_sha256':{p:sha(p) for p in sources},
 'limitations':[
 'Whole original contiguous0x8751D0..0x875499 executes, including complete epilogue/ret18. Ghidra body count704 omits alignment gaps and is not a copy length. Root virtual getter, callback owner/context and normal owner are checked. Normal math executes original0x81F6C0, CRT integer conversion and checked original128-entry reciprocal initializer.',
 '1024 own finite cases at PC53/PC64 give2048 observations. Eight authored predicates include constant/no hits, ordinal responses, a plane, own-grid height and tile parity. These are input protocols, not recovered engine cell-classification functions. Every current/candidate point and normal-lookup point is recorded, with bounded100 probes/4 corrections. Derived floats allow1 ULP; root/probe/normal counts, result and untouched false outputs are exact. Not exhaustive arithmetic/FPU parity.',
 'Own analytic129x129 grid is reconstructed in the reference runtime object and evaluated by the portable fixture. No retail grid/commands or original machine-code payload enters APK assets. Original0x63AB10 map lookup/resource fallback is replaced by a checked normal bridge, not reproduced.',
 'New traversal header is compiled by the test-only ARM JNI library. Existing production APKfb178675 and its previous sources remain unchanged; live camera/ground-query adapters do not invoke the new kernel yet. Actual cell flags, category geometry, excluded entities, animated Hero and manager lifetime/queue/projection/clock remain open. Macro6 UseCamera remains blocked.',
 'World/height/normal/camera and facing regressions were rerun with the frozen pair. No fresh full verify-device (latest full is step105/APK79c3a4b1), cold-save restart, full quest playthrough or warm gameplay performance acceptance. Isolated profile cleaned; ARM64 restored.'
 ]}
Path('docs/evidence/week-096-terrain-march.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Recorded complete terrain traversal evidence')
